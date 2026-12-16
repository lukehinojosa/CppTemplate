#include "CrashNotes.h"

#include <algorithm>
#include <atomic>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
// These need that one first
#include <dbghelp.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr DWORD MAX_WAIT = 20000; // In milliseconds, for the report to be written
        constexpr ULONG STACK_KEPT = 64 * 1024; // For after the stack has run out
        constexpr std::size_t MAX_FRAMES = 64;
        constexpr DWORD ABORTED = 0xE0435050; // Ours, for what isn't one of Windows' own exceptions

        // A thread of its own writes the report, as the one that crashed may have no room left
        struct Writer
        {
            CrashPlace place;
            CrashText text;
            std::array<CrashFrame, MAX_FRAMES> frames{};
            HANDLE wanted = nullptr;
            HANDLE written = nullptr;
            DWORD thread = 0;
            std::atomic<bool> isWanted{ false };
            EXCEPTION_POINTERS* pException = nullptr;
            HANDLE crashedThread = nullptr;
            DWORD crashedId = 0;
        };

        Writer& getWriter()
        {
            static Writer writer;
            return writer;
        }

        struct Reason
        {
            DWORD code = 0;
            const char* pText = nullptr;
        };

        const char* getReason(DWORD code)
        {
            constexpr std::array<Reason, 10> REASONS = { { { EXCEPTION_ACCESS_VIOLATION, "it used memory that isn't its own" },
                                                           { EXCEPTION_STACK_OVERFLOW, "the stack ran out, as when functions call each other forever" },
                                                           { EXCEPTION_INT_DIVIDE_BY_ZERO, "it divided by zero" },
                                                           { EXCEPTION_ILLEGAL_INSTRUCTION, "it ran something that isn't an instruction" },
                                                           { EXCEPTION_PRIV_INSTRUCTION, "it ran an instruction it isn't allowed to" },
                                                           { EXCEPTION_IN_PAGE_ERROR, "part of it couldn't be read from the disk" },
                                                           { EXCEPTION_DATATYPE_MISALIGNMENT, "it used memory at a place that doesn't suit it" },
                                                           { EXCEPTION_BREAKPOINT, "it reached a breakpoint with no debugger" },
                                                           { 0xE06D7363, "a C++ exception that nothing caught" },
                                                           { ABORTED, "it gave up by itself, by calling abort()" } } };
            const auto it = std::find_if(REASONS.begin(), REASONS.end(), [code](const Reason& reason)
            {
                return reason.code == code;
            });
            return it != REASONS.end() ? it->pText : "for a reason it doesn't know";
        }

        void describe(HANDLE process, DWORD64 address, CrashFrame& frame)
        {
            union
            {
                SYMBOL_INFO info;
                std::array<char, sizeof(SYMBOL_INFO) + 256> room;
            } symbol{};
            symbol.info.SizeOfStruct = sizeof(SYMBOL_INFO);
            symbol.info.MaxNameLen = 255;
            IMAGEHLP_LINE64 line{};
            line.SizeOfStruct = sizeof(line);
            IMAGEHLP_MODULE64 module{};
            module.SizeOfStruct = sizeof(module);
            DWORD64 past = 0;
            DWORD pastLine = 0;
            const bool isNamed = SymFromAddr(process, address, &past, &symbol.info) != FALSE;
            const bool hasLine = SymGetLineFromAddr64(process, address, &pastLine, &line) != FALSE;
            const bool hasModule = SymGetModuleInfo64(process, address, &module) != FALSE;
            CORE_ASSERT(address != 0);
            const char* pModule = hasModule ? module.ModuleName : "unknown";
            const unsigned long long offset = address - (hasModule ? module.BaseOfImage : 0);
            int length = std::snprintf(frame.text.data(), frame.text.size(), "%s  (%s+0x%llx)", isNamed ? symbol.info.Name : "?", pModule, offset);
            if (hasLine && length > 0 && (std::size_t)length < frame.text.size())
            {
                length = std::snprintf(frame.text.data() + length, frame.text.size() - (std::size_t)length, "  %s:%lu", line.FileName, line.LineNumber);
            }
            CORE_ASSERT(length > 0);
        }

        std::size_t readStack(Writer& writer)
        {
            const HANDLE process = GetCurrentProcess();
            SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_FAIL_CRITICAL_ERRORS);
            const bool hasSymbols = SymInitialize(process, nullptr, TRUE) != FALSE;
            CONTEXT context = *writer.pException->ContextRecord; // Walking changes it
            STACKFRAME64 frame{};
            frame.AddrPC = { context.Rip, 0, AddrModeFlat };
            frame.AddrFrame = { context.Rbp, 0, AddrModeFlat };
            frame.AddrStack = { context.Rsp, 0, AddrModeFlat };
            std::size_t count = 0;
            for (; hasSymbols && count < writer.frames.size(); count++)
            {
                const BOOL isThere = StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, writer.crashedThread, &frame, &context, nullptr,
                                                 SymFunctionTableAccess64, SymGetModuleBase64, nullptr);
                if (isThere == FALSE || frame.AddrPC.Offset == 0)
                {
                    break;
                }
                describe(process, frame.AddrPC.Offset, writer.frames[count]);
            }
            CORE_ASSERT(count <= writer.frames.size());
            CORE_ASSERT(hasSymbols);
            return count;
        }

        // For Visual Studio or WinDbg to open, with every thread's stack
        void writeDump(const Writer& writer)
        {
            const HANDLE file = CreateFileA(writer.place.dump.data(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file == INVALID_HANDLE_VALUE)
            {
                return;
            }
            MINIDUMP_EXCEPTION_INFORMATION exception = { writer.crashedId, writer.pException, FALSE };
            const MINIDUMP_TYPE kind = (MINIDUMP_TYPE)(MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithThreadInfo);
            const BOOL isWritten = MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file, kind, &exception, nullptr, nullptr);
            CORE_ASSERT(isWritten != FALSE);
            CloseHandle(file);
        }

        void writeText(const Writer& writer)
        {
            const HANDLE file = CreateFileA(writer.place.file.data(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file == INVALID_HANDLE_VALUE)
            {
                return;
            }
            DWORD written = 0;
            const BOOL isWritten = WriteFile(file, writer.text.getText(), (DWORD)writer.text.getLength(), &written, nullptr);
            CORE_ASSERT(isWritten != FALSE);
            CORE_ASSERT(written == writer.text.getLength());
            CloseHandle(file);
        }

        DWORD WINAPI waitToWrite(void*)
        {
            Writer& writer = getWriter();
            WaitForSingleObject(writer.wanted, INFINITE);
            CORE_ASSERT(writer.pException != nullptr);
            CreateDirectoryA(writer.place.folder.data(), nullptr); // It may well be there already
            const DWORD code = writer.pException->ExceptionRecord->ExceptionCode;
            // First without the stack, in case finding that fails as well
            getCrashNotes().write(writer.text, getReason(code), {});
            writeText(writer);
            const std::size_t count = readStack(writer);
            getCrashNotes().write(writer.text, getReason(code), std::span<const CrashFrame>(writer.frames).first(count));
            writeText(writer);
            writeDump(writer);
            SetEvent(writer.written);
            return 0;
        }

        LONG WINAPI onCrash(EXCEPTION_POINTERS* pException)
        {
            Writer& writer = getWriter();
            if (GetCurrentThreadId() == writer.thread)
            {
                TerminateProcess(GetCurrentProcess(), pException->ExceptionRecord->ExceptionCode);
            }
            if (writer.isWanted.exchange(true))
            {
                Sleep(INFINITE); // Another thread crashed first, and ends the program once it's written down
            }
            writer.pException = pException;
            writer.crashedId = GetCurrentThreadId();
            writer.crashedThread = OpenThread(THREAD_GET_CONTEXT | THREAD_SUSPEND_RESUME | THREAD_QUERY_INFORMATION, FALSE, writer.crashedId);
            SetEvent(writer.wanted);
            WaitForSingleObject(writer.written, MAX_WAIT);
            writer.pException = nullptr;
            return EXCEPTION_EXECUTE_HANDLER; // Which ends the program without Windows' own message
        }

        // Nothing raises an exception for these, so they get one made up
        void crashHere()
        {
            CONTEXT context{};
            RtlCaptureContext(&context);
            EXCEPTION_RECORD record{};
            record.ExceptionCode = ABORTED;
            EXCEPTION_POINTERS both = { &record, &context };
            const LONG answer = onCrash(&both);
            CORE_ASSERT(answer == EXCEPTION_EXECUTE_HANDLER);
            TerminateProcess(GetCurrentProcess(), ABORTED);
        }

        void onAbort(int)
        {
            crashHere();
        }

        void onBadArgument(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t)
        {
            crashHere();
        }
    }

    void watchForCrashes(const CrashPlace& place)
    {
        Writer& writer = getWriter();
        writer.place = place;
        if (writer.thread != 0)
        {
            return; // Already watching
        }
        writer.wanted = CreateEventA(nullptr, TRUE, FALSE, nullptr);
        writer.written = CreateEventA(nullptr, TRUE, FALSE, nullptr);
        const HANDLE thread = CreateThread(nullptr, 0, waitToWrite, nullptr, 0, &writer.thread);
        if (!CORE_ASSERT(writer.wanted != nullptr && writer.written != nullptr) || !CORE_ASSERT(thread != nullptr))
        {
            return;
        }
        CloseHandle(thread); // It carries on until the program ends
        ULONG kept = STACK_KEPT;
        CORE_ASSERT(SetThreadStackGuarantee(&kept) != FALSE);
        SetUnhandledExceptionFilter(onCrash);
        _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
        std::signal(SIGABRT, onAbort);
        _set_invalid_parameter_handler(onBadArgument);
    }
}
