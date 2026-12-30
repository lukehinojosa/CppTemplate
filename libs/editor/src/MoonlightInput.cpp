#include "MoonlightInput.h"

#include <algorithm>
#include <cmath>
#include <string_view>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        using engine::Key;
        using engine::PadButton;
        using moonlight::KeyChange;
        using moonlight::PadChange;

        constexpr std::size_t TOO_MANY = 200; // More waiting than anyone does in a moment
        constexpr float UNTIL_REPEAT = 0.4f; // Seconds
        constexpr float BETWEEN_REPEATS = 0.033f;
        constexpr float QUIET = 0.2f; // Before a controller counts as still
        constexpr float PRESSED = 0.3f; // Of a trigger, to count as a button
        constexpr float RADIANS = 0.017453293f;
        constexpr int MOST_HOVERS = 2; // Of a finger that comes as a mouse, between presses
        constexpr std::uint32_t TAP = 0xFFFFFFFF; // The number of that finger, which no real one has

        struct KeyPair
        {
            int windows;
            Key key;
        };

        // Those that aren't in a row, or have another number than here
        constexpr std::array<KeyPair, 48> KEYS = { {
            { 0x08, Key::BACKSPACE }, { 0x09, Key::TAB }, { 0x0D, Key::ENTER }, { 0x10, Key::LEFT_SHIFT }, { 0x11, Key::LEFT_CONTROL }, { 0x12, Key::LEFT_ALT },
            { 0x13, Key::PAUSE }, { 0x14, Key::CAPS_LOCK }, { 0x1B, Key::ESCAPE }, { 0x20, Key::SPACE }, { 0x21, Key::PAGE_UP }, { 0x22, Key::PAGE_DOWN },
            { 0x23, Key::END }, { 0x24, Key::HOME }, { 0x25, Key::LEFT }, { 0x26, Key::UP }, { 0x27, Key::RIGHT }, { 0x28, Key::DOWN },
            { 0x2C, Key::PRINT_SCREEN }, { 0x2D, Key::INSERT }, { 0x2E, Key::DEL }, { 0x5B, Key::LEFT_SUPER }, { 0x5C, Key::RIGHT_SUPER }, { 0x5D, Key::KB_MENU },
            { 0x6A, Key::KP_MULTIPLY }, { 0x6B, Key::KP_ADD }, { 0x6D, Key::KP_SUBTRACT }, { 0x6E, Key::KP_DECIMAL }, { 0x6F, Key::KP_DIVIDE }, { 0x90, Key::NUM_LOCK },
            { 0x91, Key::SCROLL_LOCK }, { 0xA0, Key::LEFT_SHIFT }, { 0xA1, Key::RIGHT_SHIFT }, { 0xA2, Key::LEFT_CONTROL }, { 0xA3, Key::RIGHT_CONTROL }, { 0xA4, Key::LEFT_ALT },
            { 0xA5, Key::RIGHT_ALT }, { 0xBA, Key::SEMICOLON }, { 0xBB, Key::EQUAL }, { 0xBC, Key::COMMA }, { 0xBD, Key::MINUS }, { 0xBE, Key::PERIOD },
            { 0xBF, Key::SLASH }, { 0xC0, Key::GRAVE }, { 0xDB, Key::LEFT_BRACKET }, { 0xDC, Key::BACKSLASH }, { 0xDD, Key::RIGHT_BRACKET }, { 0xDE, Key::APOSTROPHE },
        } };

        struct ButtonPair
        {
            std::uint32_t bit;
            PadButton button;
        };

        constexpr std::array<ButtonPair, 15> BUTTONS = { {
            { PadChange::UP, PadButton::DPAD_UP }, { PadChange::DOWN, PadButton::DPAD_DOWN }, { PadChange::LEFT, PadButton::DPAD_LEFT },
            { PadChange::RIGHT, PadButton::DPAD_RIGHT }, { PadChange::START, PadButton::START }, { PadChange::BACK, PadButton::BACK },
            { PadChange::LEFT_STICK, PadButton::LEFT_STICK }, { PadChange::RIGHT_STICK, PadButton::RIGHT_STICK }, { PadChange::LEFT_BUMPER, PadButton::LEFT_BUMPER },
            { PadChange::RIGHT_BUMPER, PadButton::RIGHT_BUMPER }, { PadChange::GUIDE, PadButton::GUIDE }, { PadChange::A, PadButton::FACE_DOWN },
            { PadChange::B, PadButton::FACE_RIGHT }, { PadChange::X, PadButton::FACE_LEFT }, { PadChange::Y, PadButton::FACE_UP },
        } };

        struct Modifier
        {
            std::uint8_t bit;
            Key left;
            Key right;
        };

        constexpr std::array<Modifier, 3> MODIFIERS = { {
            { KeyChange::SHIFT, Key::LEFT_SHIFT, Key::RIGHT_SHIFT },
            { KeyChange::CONTROL, Key::LEFT_CONTROL, Key::RIGHT_CONTROL },
            { KeyChange::ALT, Key::LEFT_ALT, Key::RIGHT_ALT },
        } };

        // The next letter of UTF-8, which it goes past, or nought where that makes no sense
        int takeLetter(std::string_view& text)
        {
            CORE_ASSERT(!text.empty());
            const unsigned int first = (unsigned char)text.front();
            const std::size_t more = first < 0x80 ? 0 : (first & 0xE0) == 0xC0 ? 1 : (first & 0xF0) == 0xE0 ? 2 : (first & 0xF8) == 0xF0 ? 3 : 4;
            text.remove_prefix(1);
            if (more == 4 || text.size() < more)
            {
                return 0;
            }
            unsigned int letter = more == 0 ? first : first & (0x3Fu >> more);
            for (std::size_t i = 0; i < more; i++)
            {
                const unsigned int next = (unsigned char)text[i];
                if ((next & 0xC0) != 0x80)
                {
                    return 0;
                }
                letter = letter << 6 | (next & 0x3F);
            }
            text.remove_prefix(more);
            const bool isLetter = letter >= 0x20 && letter != 0x7F && letter <= 0x10FFFF && (letter < 0xD800 || letter > 0xDFFF);
            return isLetter ? (int)letter : 0;
        }
    }

    Key findKey(int windowsKey)
    {
        const auto isIn = [windowsKey](int first, int last) { return windowsKey >= first && windowsKey <= last; };
        if (isIn('0', '9') || isIn('A', 'Z'))
        {
            return (Key)windowsKey; // Both use the same numbers there
        }
        if (isIn(0x60, 0x69))
        {
            return (Key)((int)Key::KP_0 + windowsKey - 0x60);
        }
        if (isIn(0x70, 0x7B))
        {
            return (Key)((int)Key::F1 + windowsKey - 0x70);
        }
        const auto it = std::find_if(KEYS.begin(), KEYS.end(), [windowsKey](const KeyPair& pair) { return pair.windows == windowsKey; });
        return it != KEYS.end() ? it->key : Key::NONE;
    }

    int findLetter(Key key, bool isShifted, bool isCapital)
    {
        constexpr std::string_view PLAIN = "0123456789`-=[]\\;',./ ";
        constexpr std::string_view SHIFTED = ")!@#$%^&*(~_+{}|:\"<>? ";
        constexpr std::string_view PAD = "0123456789./*-+";
        static_assert(PLAIN.size() == SHIFTED.size());
        const int number = (int)key;
        if (key >= Key::A && key <= Key::Z)
        {
            return isShifted != isCapital ? number : number - 'A' + 'a';
        }
        if (key >= Key::KP_0 && key <= Key::KP_ADD)
        {
            return PAD[(std::size_t)(number - (int)Key::KP_0)];
        }
        const std::size_t place = number > 0 && number < 128 ? PLAIN.find((char)number) : std::string_view::npos;
        CORE_ASSERT(number >= 0);
        return place != std::string_view::npos ? (isShifted ? SHIFTED[place] : PLAIN[place]) : 0;
    }

    void MoonlightInput::setHost(moonlight::Host* pHost)
    {
        mpHost = pHost;
        mWaiting.clear();
        letGo();
        mHeard = 0;
        mKinds.fill(0);
        mIsRealMouse = false;
        mIsForFingers = mPointing == Pointing::FINGER;
        mHasMouse = false;
        mIsCapital = false;
        mPads = {};
        mFingers.clear();
        CORE_ASSERT(mWaiting.empty());
        CORE_ASSERT(countPads() == 0);
    }

    void MoonlightInput::hear(std::vector<moonlight::Input> inputs)
    {
        mHeard += (std::uint32_t)inputs.size();
        for (moonlight::Input& input : inputs)
        {
            mKinds[input.index()]++;
            mWaiting.push_back(std::move(input));
        }
    }

    void MoonlightInput::letGo()
    {
        mKeys.clear();
        mLetters.clear();
        mHeldFingers.clear();
        mFingers.hear({});
        mTap = {};
        mMouse.buttons.fill(false);
        for (HeldPad& pad : mPads)
        {
            const bool isConnected = pad.pad.state.isConnected;
            pad.pad.state = {};
            pad.pad.state.isConnected = isConnected;
        }
        CORE_ASSERT(mKeys.empty());
        CORE_ASSERT(mHeldFingers.empty());
    }

    void MoonlightInput::beginFrame(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mMouse.at.reset();
        mMouse.moved = {};
        mMouse.wheel = {};
        mChangedKeys.clear();
        mChangedButtons.fill(false);
        for (std::array<bool, engine::NUM_PAD_BUTTONS>& changed : mChangedPads)
        {
            changed.fill(false);
        }
        for (HeldPad& pad : mPads)
        {
            pad.turned = {};
            pad.turns = 0;
            pad.quiet += dt;
        }
        for (HeldKey& held : mKeys)
        {
            held.untilRepeat -= dt;
        }
        CORE_ASSERT(mChangedKeys.empty());
    }

    void MoonlightInput::give(Handed& handed, const Moment& moment)
    {
        if (mpHost != nullptr)
        {
            hear(mpHost->takeInput());
        }
        beginFrame(moment.dt);
        mIsHurrying = !moment.isPlaying || mWaiting.size() > TOO_MANY;
        const std::size_t count = mWaiting.size();
        for (std::size_t i = 0; i < count && take(mWaiting.front()); i++)
        {
            mWaiting.pop_front();
        }
        endTap();
        if (!moment.isPlaying)
        {
            mKeys.clear();
            mLetters.clear();
            mMouse.buttons.fill(false);
        }
        const bool isIdle = mMouse.moved.x == 0.0f && mMouse.moved.y == 0.0f && !mMouse.at.has_value() && std::find(mMouse.buttons.begin(), mMouse.buttons.end(), true) == mMouse.buttons.end();
        mHasMouse = mHasMouse && !(moment.isMouseUsedHere && isIdle);
        handed.isForFingers = mIsForFingers;
        handed.fingers = mFingers.take();
        giveKeys(handed);
        giveMouse(handed);
        givePads(handed);
        CORE_ASSERT(mWaiting.size() <= count);
        CORE_ASSERT(!mIsHurrying || mWaiting.empty());
    }

    void MoonlightInput::giveKeys(Handed& handed)
    {
        engine::FarInput& input = handed.input;
        const auto hold = [&input](Key key)
        {
            const bool isThere = std::find(input.keys.begin(), input.keys.end(), key) != input.keys.end();
            return isThere || (!input.keys.isFull() && input.keys.push(key));
        };
        for (HeldKey& held : mKeys)
        {
            if (!hold(held.key))
            {
                break;
            }
            for (const Modifier& modifier : MODIFIERS)
            {
                if ((held.with & modifier.bit) != 0 && !hold(modifier.left))
                {
                    break;
                }
            }
            if (held.untilRepeat <= 0.0f && !input.repeats.isFull() && input.repeats.push(held.key))
            {
                held.untilRepeat = BETWEEN_REPEATS;
                type(held.key, held.with);
            }
        }
        const std::size_t count = std::min(mLetters.size(), engine::FarInput::MOST);
        for (std::size_t i = 0; i < count && input.letters.push(mLetters.front()); i++)
        {
            mLetters.pop_front();
        }
        CORE_ASSERT(input.repeats.size() <= input.keys.size());
        CORE_ASSERT(input.letters.size() == count);
    }

    void MoonlightInput::giveMouse(Handed& handed) const
    {
        CORE_ASSERT(!handed.input.mouse.has_value());
        CORE_ASSERT(!mHasMouse || !mIsForFingers);
        if (mHasMouse)
        {
            handed.input.mouse = mMouse;
        }
    }

    void MoonlightInput::givePads(Handed& handed)
    {
        CORE_ASSERT(mPads.size() == handed.input.pads.size());
        for (std::size_t i = 0; i < mPads.size(); i++)
        {
            HeldPad& held = mPads[i];
            engine::Vector3& turning = held.pad.motion.turning;
            turning = held.turns > 0 ? held.turned * (1.0f / (float)held.turns) : held.quiet > QUIET ? engine::Vector3{} : turning;
            handed.input.pads[i] = held.pad;
        }
        CORE_ASSERT(countPads() <= (int)mPads.size());
    }

    void MoonlightInput::tell(moonlight::Host& host, const engine::FarWishes& wishes)
    {
        CORE_ASSERT(wishes.shakes.size() == mPads.size());
        for (std::size_t i = 0; i < mPads.size(); i++)
        {
            HeldPad& held = mPads[i];
            const engine::FarWishes::Shake& shake = wishes.shakes[i];
            if (!held.pad.state.isConnected)
            {
                continue;
            }
            if (shake.heavy != held.shake.heavy || shake.light != held.shake.light)
            {
                host.shake((int)i, shake.heavy, shake.light);
                held.shake = shake;
            }
            const bool isWanted = wishes.isMotionWanted && held.pad.canFeelMotion;
            if (isWanted != held.isFeeling)
            {
                host.wantMotion((int)i, isWanted);
                held.isFeeling = isWanted;
            }
        }
        CORE_ASSERT(mPads.size() == MOST_PADS);
    }

    int MoonlightInput::countPads() const
    {
        return (int)std::count_if(mPads.begin(), mPads.end(), [](const HeldPad& held) { return held.pad.state.isConnected; });
    }

    bool MoonlightInput::isHeld(Key key) const
    {
        CORE_ASSERT(key != Key::NONE);
        return std::any_of(mKeys.begin(), mKeys.end(), [key](const HeldKey& held) { return held.key == key; });
    }

    bool MoonlightInput::take(const moonlight::Input& input)
    {
        CORE_ASSERT(!input.valueless_by_exception());
        const moonlight::MouseButton* pButton = std::get_if<moonlight::MouseButton>(&input);
        if (pButton == nullptr || !pButton->isDown)
        {
            endTap();
        }
        // Some apps move a mouse along with fingers, which mustn't lift them
        const bool isMouse = std::holds_alternative<moonlight::MouseMove>(input) || std::holds_alternative<moonlight::MousePlace>(input) || pButton != nullptr;
        if (isMouse && isTouched())
        {
            return true;
        }
        return std::visit([this]<typename What>(const What& what) { return take(what); }, input);
    }

    std::string MoonlightInput::describeHeard() const
    {
        constexpr std::array<std::string_view, std::variant_size_v<moonlight::Input>> NAMES = { "mouse_moves", "mouse_places", "buttons", "wheel", "keys", "letters", "fingers", "pens", "controllers", "arrivals", "turning", "let_go" };
        std::string text;
        for (std::size_t i = 0; i < NAMES.size(); i++)
        {
            if (mKinds[i] != 0)
            {
                text.append(text.empty() ? "" : ", ").append(NAMES[i]).append(" ").append(std::to_string(mKinds[i]));
            }
        }
        CORE_ASSERT(mHeard == 0 || !text.empty());
        return text;
    }

    void MoonlightInput::setPointing(Pointing pointing)
    {
        letGo();
        mPointing = pointing;
        mIsRealMouse = false;
        mIsForFingers = pointing == Pointing::FINGER;
        mHasMouse = false;
        CORE_ASSERT(!mTap.at.has_value());
        CORE_ASSERT(mHeldFingers.empty());
    }

    bool MoonlightInput::isLost() const
    {
        const auto count = [this](const moonlight::Input& like) { return mKinds[like.index()]; };
        return count(moonlight::MouseMove()) > 0 && count(moonlight::MousePlace()) == 0 && count(moonlight::FingerChange()) == 0;
    }

    bool MoonlightInput::canTap() const
    {
        return mPointing == Pointing::FINGER || (mPointing == Pointing::AUTOMATIC && !mIsRealMouse);
    }

    bool MoonlightInput::isTouched() const
    {
        return std::any_of(mHeldFingers.begin(), mHeldFingers.end(), [](const HeldFinger& held) { return held.theirs != TAP; });
    }

    void MoonlightInput::touch(moonlight::FingerChange::Kind kind)
    {
        const engine::Vector2 at = mTap.at.value_or(engine::Vector2{});
        const bool isTaken = take(moonlight::FingerChange{ .id = TAP, .kind = kind, .x = at.x, .y = at.y });
        CORE_ASSERT(isTaken);
        CORE_ASSERT(mTap.at.has_value());
    }

    void MoonlightInput::endTap()
    {
        if (mTap.isLifting)
        {
            mTap.isLifting = false;
            touch(moonlight::FingerChange::Kind::LIFTED);
        }
        CORE_ASSERT(!mTap.isLifting);
    }

    void MoonlightInput::useMouse()
    {
        mTap = {};
        mHasMouse = true;
        mIsForFingers = false;
        mHeldFingers.clear();
        mFingers.hear({});
        CORE_ASSERT(mHeldFingers.empty());
    }

    bool MoonlightInput::take(const moonlight::MouseMove& move)
    {
        // Where it's pressed and let go counts, so it only moves on after that
        if (!mIsHurrying && std::find(mChangedButtons.begin(), mChangedButtons.end(), true) != mChangedButtons.end())
        {
            return false;
        }
        useMouse();
        mMouse.moved += { move.x, move.y };
        CORE_ASSERT(std::isfinite(mMouse.moved.x) && std::isfinite(mMouse.moved.y));
        return true;
    }

    bool MoonlightInput::take(const moonlight::MousePlace& place)
    {
        if (canTap())
        {
            const bool isPressed = mTap.hasLeft || mTap.hasRight;
            mTap.at = { place.x, place.y };
            mTap.hovers += isPressed ? 0 : 1;
            if (isPressed)
            {
                touch(moonlight::FingerChange::Kind::HELD);
            }
            if (mPointing == Pointing::FINGER || mTap.hovers <= MOST_HOVERS)
            {
                return true;
            }
            mIsRealMouse = true;
        }
        if (!mIsHurrying && std::find(mChangedButtons.begin(), mChangedButtons.end(), true) != mChangedButtons.end())
        {
            return false;
        }
        useMouse();
        mMouse.at = { place.x, place.y };
        mMouse.moved = {};
        CORE_ASSERT(place.x >= 0.0f && place.x <= 1.0f);
        return true;
    }

    bool MoonlightInput::take(const moonlight::MouseButton& button)
    {
        constexpr std::array<engine::MouseButton, 3> BY_NUMBER = { engine::MouseButton::LEFT, engine::MouseButton::MIDDLE, engine::MouseButton::RIGHT };
        if (button.number < 1 || button.number > (int)BY_NUMBER.size())
        {
            return true;
        }
        if (canTap() && mTap.at.has_value() && BY_NUMBER[(std::size_t)button.number - 1] != engine::MouseButton::MIDDLE)
        {
            (button.number == 1 ? mTap.hasLeft : mTap.hasRight) = button.isDown;
            mTap.hovers = 0;
            const bool isPressed = mTap.hasLeft || mTap.hasRight;
            mTap.isLifting = !isPressed;
            if (isPressed)
            {
                touch(moonlight::FingerChange::Kind::HELD);
            }
            return true;
        }
        const std::size_t place = (std::size_t)BY_NUMBER[(std::size_t)button.number - 1];
        if (mMouse.buttons[place] != button.isDown)
        {
            if (mChangedButtons[place] && !mIsHurrying)
            {
                return false;
            }
            mChangedButtons[place] = true;
        }
        useMouse();
        mMouse.buttons[place] = button.isDown;
        CORE_ASSERT(mHasMouse);
        return true;
    }

    bool MoonlightInput::take(const moonlight::MouseWheel& wheel)
    {
        if (!mTap.at.has_value())
        {
            useMouse();
        }
        mMouse.wheel += { wheel.across, wheel.up };
        CORE_ASSERT(std::isfinite(mMouse.wheel.y));
        return true;
    }

    bool MoonlightInput::take(const moonlight::PenChange& change)
    {
        const std::size_t left = (std::size_t)engine::MouseButton::LEFT;
        const std::size_t right = (std::size_t)engine::MouseButton::RIGHT;
        const bool isDown = change.isDown && !change.isGone;
        if (!mIsHurrying && (mChangedButtons[left] || mChangedButtons[right]))
        {
            return false;
        }
        useMouse();
        mChangedButtons[left] = mMouse.buttons[left] != isDown;
        mChangedButtons[right] = mMouse.buttons[right] != change.hasButton;
        mMouse.buttons[left] = isDown;
        mMouse.buttons[right] = change.hasButton;
        if (!change.isGone) // Where it was last then still counts
        {
            mMouse.at = { change.x, change.y };
            mMouse.moved = {};
        }
        CORE_ASSERT(mHasMouse);
        return true;
    }

    void MoonlightInput::type(Key key, std::uint8_t with)
    {
        const auto isWith = [this, with](const Modifier& modifier) { return (with & modifier.bit) != 0 || isHeld(modifier.left) || isHeld(modifier.right); };
        const bool isShortcut = isWith(MODIFIERS[1]) || isWith(MODIFIERS[2]) || isHeld(Key::LEFT_SUPER) || isHeld(Key::RIGHT_SUPER);
        const int letter = isShortcut ? 0 : findLetter(key, isWith(MODIFIERS[0]), mIsCapital);
        if (letter != 0)
        {
            mLetters.push_back(letter);
        }
        CORE_ASSERT(key != Key::NONE);
    }

    bool MoonlightInput::take(const KeyChange& change)
    {
        const Key key = findKey(change.key);
        if (key == Key::NONE || isHeld(key) == change.isDown)
        {
            return true;
        }
        if (!mIsHurrying && std::find(mChangedKeys.begin(), mChangedKeys.end(), key) != mChangedKeys.end())
        {
            return false;
        }
        mChangedKeys.push_back(key);
        if (!change.isDown)
        {
            std::erase_if(mKeys, [key](const HeldKey& held) { return held.key == key; });
            return true;
        }
        std::uint8_t with = 0;
        for (const Modifier& modifier : MODIFIERS)
        {
            const bool isOwn = key == modifier.left || key == modifier.right;
            const bool isMissing = (change.with & modifier.bit) != 0 && !isHeld(modifier.left) && !isHeld(modifier.right);
            with |= isMissing && !isOwn ? modifier.bit : 0;
        }
        mIsCapital = mIsCapital != (key == Key::CAPS_LOCK);
        mKeys.push_back({ key, with, UNTIL_REPEAT });
        type(key, with);
        CORE_ASSERT(isHeld(key));
        return true;
    }

    bool MoonlightInput::take(const moonlight::Typing& typing)
    {
        std::string_view text = typing.text;
        const std::size_t most = text.size();
        for (std::size_t i = 0; i < most && !text.empty(); i++)
        {
            const int letter = takeLetter(text);
            if (letter != 0)
            {
                mLetters.push_back(letter);
            }
        }
        CORE_ASSERT(text.empty());
        return true;
    }

    bool MoonlightInput::take(const moonlight::FingerChange& change)
    {
        using Kind = moonlight::FingerChange::Kind;
        const auto it = std::find_if(mHeldFingers.begin(), mHeldFingers.end(), [&change](const HeldFinger& held) { return held.theirs == change.id; });
        if (change.kind == Kind::ALL_LIFTED)
        {
            mHeldFingers.clear();
        }
        else if (change.kind == Kind::LIFTED)
        {
            it != mHeldFingers.end() ? (void)mHeldFingers.erase(it) : void();
        }
        else if (it != mHeldFingers.end())
        {
            it->finger.x = change.x;
            it->finger.y = change.y;
        }
        else if (mHeldFingers.size() < FarFingers::capacity())
        {
            mHeldFingers.push_back({ change.id, { mNextFinger++, change.x, change.y } });
        }
        FarFingers now;
        for (const HeldFinger& held : mHeldFingers)
        {
            const bool isKept = now.push(held.finger);
            CORE_ASSERT(isKept);
        }
        mFingers.hear(now);
        mIsForFingers = true;
        mHasMouse = false;
        mMouse.buttons.fill(false);
        CORE_ASSERT(now.size() == mHeldFingers.size());
        return true;
    }

    bool MoonlightInput::take(const PadChange& change)
    {
        if (change.number < 0 || change.number >= (int)mPads.size())
        {
            return true;
        }
        HeldPad& held = mPads[(std::size_t)change.number];
        if (change.isGone)
        {
            held = {};
            return true;
        }
        engine::PadState next;
        next.isConnected = true;
        for (const ButtonPair& pair : BUTTONS)
        {
            next.set(pair.button, (change.buttons & pair.bit) != 0);
        }
        next.set(PadButton::LEFT_TRIGGER, change.leftTrigger > PRESSED);
        next.set(PadButton::RIGHT_TRIGGER, change.rightTrigger > PRESSED);
        next.leftStick = { change.leftX, -change.leftY };
        next.rightStick = { change.rightX, -change.rightY };
        std::array<bool, engine::NUM_PAD_BUTTONS>& changed = mChangedPads[(std::size_t)change.number];
        const std::array<bool, engine::NUM_PAD_BUTTONS>& before = held.pad.state.buttons;
        for (std::size_t i = 0; i < changed.size() && !mIsHurrying; i++)
        {
            if (changed[i] && before[i] != next.buttons[i])
            {
                return false;
            }
        }
        for (std::size_t i = 0; i < changed.size(); i++)
        {
            changed[i] = changed[i] || before[i] != next.buttons[i];
        }
        held.pad.state = next;
        CORE_ASSERT(held.pad.state.isConnected);
        return true;
    }

    bool MoonlightInput::take(const moonlight::PadArrival& arrival)
    {
        constexpr std::array<int, 4> VENDORS = { 0, 0x045E, 0x054C, 0x057E }; // By Maker
        if (arrival.number < 0 || arrival.number >= (int)mPads.size())
        {
            return true;
        }
        HeldPad& held = mPads[(std::size_t)arrival.number];
        held = {};
        held.pad.state.isConnected = true;
        held.pad.canFeelMotion = arrival.canFeelMotion;
        held.pad.vendor = VENDORS[(std::size_t)arrival.maker];
        CORE_ASSERT(countPads() > 0);
        return true;
    }

    bool MoonlightInput::take(const moonlight::PadMotion& motion)
    {
        if (motion.number < 0 || motion.number >= (int)mPads.size())
        {
            return true;
        }
        HeldPad& held = mPads[(std::size_t)motion.number];
        const engine::Vector3 value = { motion.x, motion.y, motion.z };
        if (!motion.isTurning)
        {
            held.pad.motion.pull = value;
            return true;
        }
        held.turned += value * RADIANS;
        held.turns++;
        held.quiet = 0.0f;
        CORE_ASSERT(held.turns > 0);
        return true;
    }

    bool MoonlightInput::take(const moonlight::AllLetGo&)
    {
        letGo();
        return true;
    }
}
