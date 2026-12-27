#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <core/Threads.h>
#include <engine/Tools.h>

#include "editor/Editor.h"

// Doing what the engine command asks for, between frames
namespace editor
{
    void Editor::finishRequests()
    {
        const auto finish = [this](const Unfinished& unfinished)
        {
            const Command* pCommand = mCommands.find(unfinished.command);
            const bool canFinish = pCommand != nullptr && pCommand->finish != nullptr;
            const std::optional<core::Result<core::Data>> outcome =
                canFinish ? pCommand->finish(unfinished.started) : core::Result<core::Data>::failure("the game it belongs to was closed");
            if (outcome.has_value() && unfinished.id != 0)
            {
                mListener.answer(unfinished.id, outcome->isOk() ? Listener::OK : Listener::FAILED, outcome->isOk() ? outcome->getValue() : core::Data(outcome->getError()));
            }
            if (outcome.has_value() && unfinished.id == 0 && !outcome->isOk())
            {
                engine::logWarning("EDITOR: %s", outcome->getError().c_str()); // As a button has nobody else to tell
            }
            return outcome.has_value();
        };
        CORE_ASSERT(mListener.isOn());
        std::erase_if(mUnfinished, finish);
        CORE_ASSERT(core::isMainThread());
    }

    void Editor::answerRequests()
    {
        mListener.setStatus(describeStatus());
        finishRequests();
        for (const Listener::Request& request : mListener.take())
        {
            CORE_ASSERT(request.id > 0);
            answer(request);
        }
        CORE_ASSERT(mListener.isOn());
    }

    void Editor::answer(const Listener::Request& request)
    {
        std::string line = "COMMAND:";
        for (const std::string& word : request.words)
        {
            line += " " + word;
        }
        mLog.onLine(engine::LogLevel::DETAIL, line.c_str());
        const core::Result<Order> read = mCommands.read(request.words, request.folder);
        if (!read.isOk())
        {
            mListener.answer(request.id, Listener::MISTYPED, read.getError());
            return;
        }
        const Order& order = read.getValue();
        if (order.command.empty())
        {
            CORE_ASSERT(!order.help.empty());
            mListener.answer(request.id, Listener::OK, request.isForProgram ? order.list : core::Data(order.help));
            return;
        }
        const Command* pCommand = mCommands.find(order.command);
        const std::string lost = pCommand != nullptr ? findLosses(*pCommand, order.given) : std::string();
        if (!lost.empty())
        {
            const std::string commands = std::string(isAllSaved() ? "" : " and \"scene save\"") + (mDrawings.listUnsaved().empty() ? "" : " and \"drawing save --all\"") + (mEffects.listUnsaved().empty() ? "" : " and \"effect save --all\"") + (mSounds.listUnsaved().empty() ? "" : " and \"sound save --all\"") + (mSongs.listUnsaved().empty() ? "" : " and \"music save --all\"");
            constexpr std::size_t FIRST = 5; // Past the first "and"
            mListener.answer(request.id, Listener::FAILED, lost + ". Save them with " + commands.substr(std::min(FIRST, commands.size())) + ", or give them up with --discard");
            return;
        }
        const core::Result<core::Data> result = mCommands.run(order.command, order.given);
        if (result.isOk() && pCommand != nullptr && pCommand->finish != nullptr && request.isWaiting)
        {
            mUnfinished.push_back({ request.id, order.command, result.getValue() });
            return;
        }
        if (result.isOk() && pCommand != nullptr && pCommand->finish != nullptr)
        {
            mUnfinished.push_back({ 0, order.command, result.getValue() }); // Though nobody waits for it
        }
        CORE_ASSERT(result.isOk() || !result.getError().empty());
        mListener.answer(request.id, result.isOk() ? Listener::OK : Listener::FAILED, result.isOk() ? result.getValue() : core::Data(result.getError()));
    }

    void Editor::stopListening()
    {
        for (const Unfinished& unfinished : mUnfinished)
        {
            const bool isQuitting = unfinished.command == "editor quit";
            if (unfinished.id != 0)
            {
                mListener.answer(unfinished.id, isQuitting ? Listener::OK : Listener::FAILED, isQuitting ? core::Data() : core::Data("the editor was closed first"));
            }
        }
        mUnfinished.clear();
        mListener.stop();
        CORE_ASSERT(mIsClosing || mHost.isClosing());
        CORE_ASSERT(!mListener.isOn());
    }
}
