#include "InputMessages.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::size_t MOST_WAITING = 4096;
        constexpr int MOST_PADS = 16;
        constexpr float NOTCH = 120.0f;

        enum Kind : std::uint32_t
        {
            KEY_DOWN = 0x3,
            KEY_UP = 0x4,
            MOUSE_PLACE = 0x5,
            MOUSE_MOVE = 0x7,
            BUTTON_DOWN = 0x8,
            BUTTON_UP = 0x9,
            WHEEL = 0xA,
            PAD = 0xC,
            TEXT = 0x17,
            WHEEL_ACROSS = 0x55000001,
            TOUCH = 0x55000002,
            PEN = 0x55000003,
            PAD_ARRIVAL = 0x55000004,
            PAD_MOTION = 0x55000006
        };

        // Of a finger or pen
        enum Event : std::uint8_t
        {
            HOVER = 0,
            DOWN = 1,
            UP = 2,
            MOVE = 3,
            CANCEL = 4,
            BUTTON_ONLY = 5,
            LEAVE = 6,
            CANCEL_ALL = 7
        };

        // Reads one value after the other. Past the end they're all nought, and it says so.
        class Fields
        {
        public:
            explicit Fields(ByteView bytes) : mBytes(bytes) {}

            std::uint32_t little(std::size_t count) { return take(count, false); }
            std::uint32_t big(std::size_t count) { return take(count, true); }
            float share() { return clampShare(real()); }
            float real()
            {
                const float value = std::bit_cast<float>(little(4));
                mIsRight = mIsRight && std::isfinite(value);
                return std::isfinite(value) ? value : 0.0f;
            }
            float littleSigned() { return (float)(std::int16_t)little(2); }
            float bigSigned() { return (float)(std::int16_t)big(2); }
            void skip(std::size_t count) { (void)take(count, false); }
            std::string rest()
            {
                const std::string text(mBytes.begin(), mBytes.end());
                mBytes = {};
                return text;
            }
            [[nodiscard]] bool isRight() const { return mIsRight; }
            static float clampShare(float value) { return std::clamp(value, 0.0f, 1.0f); }

        private:
            std::uint32_t take(std::size_t count, bool isBig)
            {
                CORE_ASSERT(count <= sizeof(std::uint32_t));
                if (mBytes.size() < count)
                {
                    mIsRight = false;
                    mBytes = {};
                    return 0;
                }
                std::uint32_t value = 0;
                for (std::size_t i = 0; i < count; i++)
                {
                    value |= (std::uint32_t)mBytes[i] << 8 * (isBig ? count - 1 - i : i);
                }
                mBytes = mBytes.subspan(count);
                CORE_ASSERT(count == sizeof(value) || value >> 8 * count == 0);
                return value;
            }

            ByteView mBytes;
            bool mIsRight = true;
        };

        std::optional<Input> readPlace(Fields& fields)
        {
            const float x = fields.bigSigned();
            const float y = fields.bigSigned();
            fields.skip(2);
            const float width = fields.bigSigned();
            const float height = fields.bigSigned();
            if (width <= 0.0f || height <= 0.0f)
            {
                return std::nullopt;
            }
            return MousePlace{ Fields::clampShare(x / width), Fields::clampShare(y / height) };
        }

        std::optional<Input> readKey(Fields& fields, bool isDown)
        {
            KeyChange change;
            fields.skip(1);
            change.key = (int)(fields.little(2) & 0xFF); // Its other half only says that it's pressed
            change.with = (std::uint8_t)fields.little(1);
            change.isDown = isDown;
            CORE_ASSERT(change.key >= 0);
            return change.key != 0 ? std::optional<Input>(change) : std::nullopt;
        }

        std::optional<Input> readTouch(Fields& fields)
        {
            const std::uint32_t event = fields.little(1);
            fields.skip(3);
            FingerChange change;
            change.id = fields.little(4);
            change.x = fields.share();
            change.y = fields.share();
            CORE_ASSERT(change.x >= 0.0f && change.x <= 1.0f);
            CORE_ASSERT(change.y >= 0.0f && change.y <= 1.0f);
            switch (event)
            {
            case DOWN:
            case MOVE:
                return change;
            case UP:
            case CANCEL:
            case LEAVE:
                change.kind = FingerChange::Kind::LIFTED;
                return change;
            case CANCEL_ALL:
                change.kind = FingerChange::Kind::ALL_LIFTED;
                return change;
            default:
                return std::nullopt; // Above the screen it isn't on it
            }
        }

        std::optional<Input> readPen(Fields& fields)
        {
            const std::uint32_t event = fields.little(1);
            fields.skip(1);
            const std::uint32_t buttons = fields.little(1);
            fields.skip(1);
            PenChange change;
            change.x = fields.share();
            change.y = fields.share();
            change.isDown = event == DOWN || event == MOVE;
            CORE_ASSERT(change.x >= 0.0f && change.x <= 1.0f);
            CORE_ASSERT(change.y >= 0.0f && change.y <= 1.0f);
            change.isGone = event == CANCEL || event == LEAVE || event == CANCEL_ALL;
            change.hasButton = !change.isGone && (buttons & 1) != 0;
            return event != BUTTON_ONLY && event <= CANCEL_ALL ? std::optional<Input>(change) : std::nullopt;
        }

        std::optional<Input> readPad(Fields& fields)
        {
            constexpr float MOST_STICK = 32767.0f;
            constexpr float MOST_TRIGGER = 255.0f;
            const auto stick = [&fields]() { return std::max(fields.littleSigned() / MOST_STICK, -1.0f); };
            PadChange change;
            fields.skip(2);
            const std::uint32_t number = fields.little(2);
            const std::uint32_t present = fields.little(2);
            fields.skip(2);
            change.buttons = fields.little(2);
            change.leftTrigger = (float)fields.little(1) / MOST_TRIGGER;
            change.rightTrigger = (float)fields.little(1) / MOST_TRIGGER;
            change.leftX = stick();
            change.leftY = stick();
            change.rightX = stick();
            change.rightY = stick();
            if (number >= (std::uint32_t)MOST_PADS)
            {
                return std::nullopt;
            }
            change.number = (int)number;
            change.isGone = (present >> number & 1) == 0;
            CORE_ASSERT(change.leftTrigger <= 1.0f && change.rightTrigger <= 1.0f);
            return change;
        }

        std::optional<Input> readArrival(Fields& fields)
        {
            constexpr std::uint32_t TURNING = 0x20;
            PadArrival arrival;
            arrival.number = (int)fields.little(1);
            const std::uint32_t maker = fields.little(1);
            arrival.maker = maker <= (std::uint32_t)PadArrival::Maker::NINTENDO ? (PadArrival::Maker)maker : PadArrival::Maker::UNKNOWN;
            CORE_ASSERT(arrival.number >= 0);
            arrival.canFeelMotion = (fields.little(1) & TURNING) != 0;
            return arrival.number < MOST_PADS ? std::optional<Input>(arrival) : std::nullopt;
        }

        std::optional<Input> readMotion(Fields& fields)
        {
            PadMotion motion;
            motion.number = (int)fields.little(1);
            const std::uint32_t kind = fields.little(1);
            fields.skip(2);
            motion.isTurning = kind == 2;
            motion.x = fields.real();
            motion.y = fields.real();
            motion.z = fields.real();
            CORE_ASSERT(motion.number >= 0);
            return motion.number < MOST_PADS && (kind == 1 || kind == 2) ? std::optional<Input>(motion) : std::nullopt;
        }

        std::optional<Input> readKind(std::uint32_t kind, Fields& fields)
        {
            switch (kind)
            {
            case MOUSE_MOVE:
            {
                const float x = fields.bigSigned();
                return MouseMove{ x, fields.bigSigned() };
            }
            case MOUSE_PLACE:
                return readPlace(fields);
            case BUTTON_DOWN:
            case BUTTON_UP:
                return MouseButton{ (int)fields.little(1), kind == BUTTON_DOWN };
            case WHEEL:
                return MouseWheel{ 0.0f, fields.bigSigned() / NOTCH };
            case WHEEL_ACROSS:
                return MouseWheel{ fields.bigSigned() / NOTCH, 0.0f };
            case KEY_DOWN:
            case KEY_UP:
                return readKey(fields, kind == KEY_DOWN);
            case TEXT:
                return Typing{ fields.rest() };
            case TOUCH:
                return readTouch(fields);
            case PEN:
                return readPen(fields);
            case PAD:
                return readPad(fields);
            case PAD_ARRIVAL:
                return readArrival(fields);
            case PAD_MOTION:
                return readMotion(fields);
            default:
                return std::nullopt; // Such as how full a controller's battery is
            }
        }

        void put(Bytes& bytes, std::uint32_t value, std::size_t count)
        {
            CORE_ASSERT(count == sizeof(value) || value >> 8 * count == 0);
            for (std::size_t i = 0; i < count; i++)
            {
                bytes.push_back((std::uint8_t)(value >> 8 * i));
            }
        }

        // Whether the new one makes the last one pointless, once that has what's left of it
        [[nodiscard]] bool takeOver(Input& last, const Input& next)
        {
            if (last.index() != next.index())
            {
                return false;
            }
            if (MouseMove* pMove = std::get_if<MouseMove>(&last))
            {
                const MouseMove& more = std::get<MouseMove>(next);
                *pMove = { pMove->x + more.x, pMove->y + more.y };
                return true;
            }
            if (const FingerChange* pFinger = std::get_if<FingerChange>(&last))
            {
                const FingerChange& more = std::get<FingerChange>(next);
                const bool isSame = pFinger->id == more.id && pFinger->kind == FingerChange::Kind::HELD && more.kind == FingerChange::Kind::HELD;
                last = isSame ? next : last;
                return isSame;
            }
            if (const PadChange* pPad = std::get_if<PadChange>(&last))
            {
                const PadChange& more = std::get<PadChange>(next);
                const bool isSame = pPad->number == more.number && pPad->buttons == more.buttons && pPad->isGone == more.isGone;
                last = isSame ? next : last;
                return isSame;
            }
            CORE_ASSERT(last.index() == next.index());
            const bool isPlace = std::holds_alternative<MousePlace>(last) || std::holds_alternative<AllLetGo>(last);
            last = isPlace ? next : last;
            return isPlace;
        }
    }

    std::optional<Input> readInput(ByteView body)
    {
        Fields head(body);
        const std::uint32_t size = head.big(4);
        const std::uint32_t kind = head.little(4);
        constexpr std::size_t HEAD = 8; // The size counts what comes after itself, so half of this too
        if (!head.isRight() || size < HEAD / 2 || size > body.size() - HEAD / 2)
        {
            return std::nullopt;
        }
        Fields fields(body.subspan(HEAD, size - HEAD / 2));
        std::optional<Input> input = readKind(kind, fields);
        CORE_ASSERT(body.size() >= HEAD);
        return fields.isRight() ? input : std::nullopt;
    }

    void addInput(std::vector<Input>& waiting, Input next)
    {
        CORE_ASSERT(waiting.size() <= MOST_WAITING);
        if (!waiting.empty() && takeOver(waiting.back(), next))
        {
            return;
        }
        if (waiting.size() >= MOST_WAITING) // Nobody has taken any for a long time
        {
            waiting.clear();
            waiting.emplace_back(AllLetGo{});
        }
        waiting.push_back(std::move(next));
        CORE_ASSERT(!waiting.empty());
    }

    Bytes writeShake(int pad, float heavy, float light)
    {
        CORE_ASSERT(pad >= 0 && pad < MOST_PADS);
        CORE_ASSERT(std::isfinite(heavy) && std::isfinite(light));
        const auto scale = [](float strength) { return (std::uint32_t)std::lround(Fields::clampShare(strength) * 65535.0f); };
        Bytes bytes;
        put(bytes, 0, 4);
        put(bytes, (std::uint32_t)pad, 2);
        put(bytes, scale(heavy), 2);
        put(bytes, scale(light), 2);
        return bytes;
    }

    Bytes writeMotionWish(int pad, bool isTurning, int timesPerSecond)
    {
        CORE_ASSERT(pad >= 0 && pad < MOST_PADS);
        CORE_ASSERT(timesPerSecond >= 0 && timesPerSecond <= 1000);
        Bytes bytes;
        put(bytes, (std::uint32_t)pad, 2);
        put(bytes, (std::uint32_t)timesPerSecond, 2);
        put(bytes, isTurning ? 2 : 1, 1);
        return bytes;
    }
}
