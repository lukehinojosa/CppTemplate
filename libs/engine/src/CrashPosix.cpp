#include "CrashNotes.h"

#include <algorithm>
#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstring>

#include <dlfcn.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <unwind.h>

#include "core/Assert.h"

// Linux and Android. What runs after a crash only uses what's safe then, so it asks for no memory.
namespace engine
{
    namespace
    {
        constexpr std::size_t MAX_FRAMES = 64;
        constexpr unsigned int MOST_SECONDS = 10; // For writing the report, after which the system ends the game

        struct Signal
        {
            int number = 0;
            const char* pReason = nullptr;
            struct sigaction before{};
        };

        struct Writer
        {
            CrashPlace place;
            CrashText text;
            CrashText line;
            std::array<CrashFrame, MAX_FRAMES> frames{};
            std::size_t frameCount = 0;
            std::array<Signal, 6> signals = { { { SIGSEGV, "it used memory that isn't its own, or the stack ran out", {} },
                                                { SIGBUS, "it used memory at a place that isn't there", {} },
                                                { SIGFPE, "it divided by zero", {} },
                                                { SIGILL, "it ran something that isn't an instruction", {} },
                                                { SIGTRAP, "it reached a breakpoint with no debugger", {} },
                                                { SIGABRT, "it gave up by itself, by calling abort()", {} } } };
            std::array<char, 64 * 1024> stack{}; // For when the game's own has run out
            std::atomic<bool> isWriting{ false };
        };

        Writer& getWriter()
        {
            static Writer writer;
            return writer;
        }

        _Unwind_Reason_Code addFrame(_Unwind_Context* pContext, void* pWriter)
        {
            Writer& writer = *static_cast<Writer*>(pWriter);
            int isExact = 0;
            std::uintptr_t address = _Unwind_GetIPInfo(pContext, &isExact);
            if (writer.frameCount >= writer.frames.size() || address == 0)
            {
                return _URC_END_OF_STACK;
            }
            // It's where a call comes back to, which can be past the end of the function that made it
            address -= isExact != 0 ? 0 : 1;
            Dl_info found{};
            const bool isFound = dladdr(reinterpret_cast<void*>(address), &found) != 0; // NOLINT(performance-no-int-to-ptr): the system gives it as a number
            CrashText& line = writer.line;
            line.clear();
            line.add(isFound && found.dli_sname != nullptr ? found.dli_sname : "?");
            line.add("  (");
            const char* pPath = isFound && found.dli_fname != nullptr ? found.dli_fname : "unknown";
            const char* pSlash = std::strrchr(pPath, '/');
            line.add(pSlash != nullptr ? pSlash + 1 : pPath);
            line.add("+");
            line.addAddress(address - reinterpret_cast<std::uintptr_t>(found.dli_fbase));
            line.add(")");
            CrashFrame& frame = writer.frames[writer.frameCount];
            const std::size_t length = std::min(line.getLength(), frame.text.size() - 1);
            std::memcpy(frame.text.data(), line.getText(), length);
            frame.text[length] = '\0';
            writer.frameCount++;
            return _URC_NO_REASON;
        }

        void writeText(const Writer& writer)
        {
            const int file = open(writer.place.file.data(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (file < 0)
            {
                return;
            }
            std::size_t done = 0;
            // Bounded: each write is at least a byte, or it stops
            while (done < writer.text.getLength())
            {
                const ssize_t written = write(file, writer.text.getText() + done, writer.text.getLength() - done);
                if (written <= 0)
                {
                    break;
                }
                done += (std::size_t)written;
            }
            CORE_ASSERT(done <= writer.text.getLength());
            CORE_ASSERT(close(file) == 0);
        }

        void onCrash(int number, siginfo_t* pInfo, void*)
        {
            Writer& writer = getWriter();
            if (writer.isWriting.exchange(true))
            {
                pause(); // Another thread crashed first
            }
            alarm(MOST_SECONDS);
            const char* pReason = "for a reason it doesn't know";
            for (const Signal& signal : writer.signals)
            {
                pReason = signal.number == number ? signal.pReason : pReason;
            }
            mkdir(writer.place.folder.data(), 0755); // It may well be there already
            // First without the stack, in case finding that fails as well
            getCrashNotes().write(writer.text, pReason, {});
            writeText(writer);
            _Unwind_Backtrace(addFrame, &writer);
            getCrashNotes().write(writer.text, pReason, std::span<const CrashFrame>(writer.frames).first(writer.frameCount));
            writeText(writer);
            // Then whatever would have happened, which on Android is the system writing its own
            for (const Signal& signal : writer.signals)
            {
                sigaction(signal.number, &signal.before, nullptr);
            }
            writer.isWriting.store(false);
            if (pInfo == nullptr || pInfo->si_code <= 0) // Sent by the game itself, so it won't come again by going back
            {
                raise(number);
            }
        }
    }

    void watchForCrashes(const CrashPlace& place)
    {
        Writer& writer = getWriter();
        const bool isWatching = writer.place.file[0] != '\0';
        writer.place = place;
        if (isWatching)
        {
            return;
        }
        // The first time loads what it needs, which can't be done after a crash
        _Unwind_Backtrace(addFrame, &writer);
        CORE_ASSERT(writer.frameCount > 0);
        writer.frameCount = 0;
        stack_t stack{};
        stack.ss_sp = writer.stack.data();
        stack.ss_size = writer.stack.size();
        CORE_ASSERT(sigaltstack(&stack, nullptr) == 0);
        struct sigaction action{};
        action.sa_sigaction = onCrash;
        action.sa_flags = SA_SIGINFO | SA_ONSTACK;
        for (Signal& signal : writer.signals)
        {
            CORE_ASSERT(sigaction(signal.number, &action, &signal.before) == 0);
        }
    }
}
