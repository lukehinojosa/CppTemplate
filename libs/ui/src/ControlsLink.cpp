#include "ui/ControlsLink.h"

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        using engine::ControlKind;

        constexpr float BUTTON_WIDTH = 120.0f;
    }

    Id ControlsLink::add(Id parent, const std::string& action, const std::string& label)
    {
        CORE_ASSERT(!action.empty());
        const Id row = mCanvas.addRow(parent);
        mCanvas.addSpace(row, 0.0f); // So the label lines up with those of sliders and switches
        mCanvas.setShare(mCanvas.addText(row, label), 1.0f);
        for (const ControlKind kind : { ControlKind::KEY, ControlKind::PAD })
        {
            const Id button = mCanvas.addButton(row, "");
            mCanvas.setSize(button, { BUTTON_WIDTH, 0.0f });
            connect(button, action, kind);
        }
        CORE_ASSERT(row != ROOT);
        return row;
    }

    void ControlsLink::connect(Id button, const std::string& action, ControlKind kind, std::size_t place)
    {
        CORE_ASSERT(mCanvas.getKind(button) == Element::Kind::BUTTON);
        mLinks.push_back({ button, action, kind, place });
        mVersion = -1;
    }

    void ControlsLink::setWords(const std::string& waiting, const std::string& none)
    {
        mWaiting = waiting;
        mNone = none;
        mVersion = -1;
    }

    void ControlsLink::show()
    {
        for (const Link& link : mLinks)
        {
            const bool isWaiting = mBindings.isListeningFor(link.action, link.kind, link.place);
            const std::string label = link.kind == ControlKind::KEY ? mBindings.getKeyLabel(link.action, link.place)
                                                                    : mBindings.getPadLabel(link.action, mBrand, link.place);
            mCanvas.setText(link.id, isWaiting ? mWaiting.c_str() : label.empty() ? mNone.c_str() : label.c_str());
            mCanvas.setOn(link.id, isWaiting);
        }
    }

    void ControlsLink::update(const engine::InputSystem& input, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        bool isNew = mBindings.updateListening(input, dt);
        for (const Link& link : mLinks)
        {
            if (mCanvas.isClicked(link.id) && !mBindings.isListening())
            {
                mBindings.listen(link.action, link.kind, link.place);
                isNew = true;
            }
        }
        if (mReset != ROOT && mCanvas.isClicked(mReset))
        {
            mBindings.resetAll();
        }
        mCanvas.setWaiting(mBindings.isListening());
        const engine::PadBrand brand = engine::findPadBrand(input);
        isNew = isNew || mIsWaiting != mBindings.isListening() || brand != mBrand || mVersion != mBindings.getVersion();
        mIsWaiting = mBindings.isListening();
        mBrand = brand;
        mVersion = mBindings.getVersion();
        if (isNew)
        {
            show();
        }
        CORE_ASSERT(mIsWaiting == mBindings.isListening());
    }
}
