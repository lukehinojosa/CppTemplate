#include "CrashNotes.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <string>

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>

#include "Platform.h"
#include "core/Assert.h"

// The game stops where it is, but what it wrote down is still there, and the page can call one more function in it.
// Only errors from the game itself count, not those of something else on the page.
EM_JS(void, jsWatchForCrashes, (), {
    var isWritten = false;
    var handle = function(error) {
        var stack = String(error && error.stack || "");
        var isOurs = error instanceof WebAssembly.RuntimeError || stack.indexOf("wasm") >= 0;
        if (isWritten || !isOurs) {
            return;
        }
        isWritten = true;
        try {
            _engineWriteCrash(stringToNewUTF8(String(error.message || error)), stringToNewUTF8(stack));
        } catch (e) {
            console.error("Couldn't write a crash report: " + e);
        }
    };
    window.addEventListener("error", function(event) { handle(event.error); });
    window.addEventListener("unhandledrejection", function(event) { handle(event.reason); });
});

EM_JS_DEPS(engineCrash, "$stringToNewUTF8");

namespace engine
{
    namespace
    {
        struct Writer
        {
            CrashPlace place;
            CrashText text;
            std::array<CrashFrame, 64> frames{};
            bool isWatching = false;
        };

        Writer& getWriter()
        {
            static Writer writer;
            return writer;
        }

        // The browser gives the stack as lines
        std::size_t splitStack(const char* pStack, Writer& writer)
        {
            std::size_t count = 0;
            const char* pLine = pStack;
            // Bounded: each time moves on a line, and only so many are kept
            while (*pLine != '\0' && count < writer.frames.size())
            {
                const std::size_t length = std::strcspn(pLine, "\n");
                CrashFrame& frame = writer.frames[count];
                const std::size_t kept = std::min(length, frame.text.size() - 1);
                std::memcpy(frame.text.data(), pLine, kept);
                frame.text[kept] = '\0';
                count++;
                pLine += length + (pLine[length] == '\n' ? 1 : 0);
            }
            CORE_ASSERT(count <= writer.frames.size());
            CORE_ASSERT(pLine >= pStack);
            return count;
        }
    }

    void watchForCrashes(const CrashPlace& place)
    {
        Writer& writer = getWriter();
        writer.place = place;
        CORE_ASSERT(writer.place.file[0] != '\0');
        if (!writer.isWatching)
        {
            jsWatchForCrashes();
            writer.isWatching = true;
        }
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void engineWriteCrash(char* pReason, char* pStack)
{
    engine::Writer& writer = engine::getWriter();
    const std::size_t count = engine::splitStack(pStack, writer);
    engine::getCrashNotes().write(writer.text, pReason, std::span<const engine::CrashFrame>(writer.frames).first(count));
    const bool isSaved = engine::platform::saveText(writer.place.file.data(), writer.text.getText());
    CORE_ASSERT(isSaved);
    CORE_ASSERT(writer.text.getLength() > 0);
    std::free(pReason);
    std::free(pStack);
}
