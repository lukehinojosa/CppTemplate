#include "ModelMoves.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <string_view>
#include <vector>

#include "core/Assert.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr std::string_view ROUND = " walk run idle walking running stand standing swim fly crawl climb spin loop breathe breathing dance sprint jog trot gallop hover ";
        constexpr std::string_view ONCE = " jump attack hit hurt die death dying dead open close wave land roll dodge shoot throw punch kick slash reload pickup grab use fall start stop turn ";

        // In small letters, wherever a name changes, without what's before a colon: "LeftArm" is left and arm
        std::vector<std::string> split(std::string_view name)
        {
            const std::size_t colon = name.rfind(':');
            const std::string_view own = colon == std::string_view::npos ? name : name.substr(colon + 1);
            std::vector<std::string> words(1);
            bool wasSmall = false;
            for (const char letter : own)
            {
                const bool isLetter = std::isalnum((unsigned char)letter) != 0;
                const bool isLarge = std::isupper((unsigned char)letter) != 0;
                if ((!isLetter || (isLarge && wasSmall)) && !words.back().empty())
                {
                    words.emplace_back();
                }
                if (isLetter)
                {
                    words.back() += (char)std::tolower((unsigned char)letter);
                }
                wasSmall = isLetter && !isLarge;
            }
            std::erase_if(words, [](const std::string& word) { return word.empty(); });
            CORE_ASSERT(words.size() <= name.size());
            return words;
        }

        [[nodiscard]] bool hasWord(const std::vector<std::string>& words, std::string_view wanted)
        {
            CORE_ASSERT(wanted.starts_with(' ') && wanted.ends_with(' '));
            return std::any_of(words.begin(), words.end(), [wanted](const std::string& word) { return wanted.find(" " + word + " ") != std::string_view::npos; });
        }

        // What Mixamo, Blender, Unreal and others call the same bone, with the words of each in order
        struct Synonym
        {
            std::string_view words;
            std::string_view same;
        };

        constexpr std::array<Synonym, 21> SYNONYMS = { {
            { "pelvis ", "hips " },
            { "hip ", "hips " },
            { "clavicle ", "shoulder " },
            { "collar ", "shoulder " },
            { "arm ", "upperarm " },
            { "arm upper ", "upperarm " },
            { "arm up ", "upperarm " },
            { "arm fore ", "forearm " },
            { "arm lower ", "forearm " },
            { "lowerarm ", "forearm " },
            { "leg up ", "thigh " },
            { "leg upper ", "thigh " },
            { "upleg ", "thigh " },
            { "upperleg ", "thigh " },
            { "leg ", "shin " },
            { "leg lower ", "shin " },
            { "lowerleg ", "shin " },
            { "calf ", "shin " },
            { "base toe ", "toe " },
            { "toes ", "toe " },
            { "ball ", "toe " },
        } };

        // The same for bones that people would call the same
        std::string findKey(const std::string& bone)
        {
            std::vector<std::string> words = split(bone);
            std::string side;
            std::string key;
            std::sort(words.begin(), words.end());
            for (const std::string& word : words)
            {
                const bool isLeft = word == "left" || word == "l";
                const bool isSide = isLeft || word == "right" || word == "r";
                side = isSide ? (isLeft ? "l" : "r") : side;
                key.append(isSide ? "" : word + " ");
            }
            const auto it = std::find_if(SYNONYMS.begin(), SYNONYMS.end(), [&key](const Synonym& each) { return each.words == key; });
            key = it != SYNONYMS.end() ? std::string(it->same) : key;
            CORE_ASSERT(key.size() + side.size() > 0 || words.empty());
            return key + side;
        }

        // For each bone of the one, the same bone of the other, or -1
        std::vector<int> matchBones(const Skeleton& from, const Skeleton& to)
        {
            std::vector<std::string> keys;
            keys.reserve((std::size_t)from.getBoneCount());
            for (int i = 0; i < from.getBoneCount(); i++)
            {
                keys.push_back(findKey(from.getBoneName(i)));
            }
            std::vector<int> same;
            for (int i = 0; i < to.getBoneCount(); i++)
            {
                const auto it = std::find(keys.begin(), keys.end(), findKey(to.getBoneName(i)));
                const int exact = from.findBone(to.getBoneName(i));
                same.push_back(exact >= 0 ? exact : it != keys.end() && !it->empty() ? (int)(it - keys.begin()) : -1);
            }
            CORE_ASSERT((int)same.size() == to.getBoneCount());
            return same;
        }

        // Which way a bone goes at rest: to the only one that hangs on it, or on from the one it hangs on
        Vector3 findWay(const Skeleton& skeleton, int bone, int next)
        {
            const Vector3 place = skeleton.getRestInModel(bone).position;
            const int parent = skeleton.getParent(bone);
            CORE_ASSERT(next < 0 || skeleton.getParent(next) == bone);
            return next >= 0 ? skeleton.getRestInModel(next).position - place : parent >= 0 ? place - skeleton.getRestInModel(parent).position : Vector3{};
        }

        // The only one that hangs on a bone, of those that both have, or -1
        int findNext(const Skeleton& to, const std::vector<int>& same, int bone)
        {
            int next = -1;
            CORE_ASSERT(bone >= 0);
            for (int i = bone + 1; i < to.getBoneCount(); i++)
            {
                if (to.getParent(i) == bone && same[(std::size_t)i] >= 0)
                {
                    if (next >= 0)
                    {
                        return -1;
                    }
                    next = i;
                }
            }
            return next;
        }

        // What puts a bone at rest the way the other's is, as one may have been made with its arms out and the other with
        // them down
        Quaternion align(const Skeleton& from, const Skeleton& to, const std::vector<int>& same, int bone)
        {
            constexpr float CLOSE = 0.94f; // About 20 degrees apart, which is only how they're built
            const int other = same[(std::size_t)bone];
            const int next = findNext(to, same, bone);
            const bool hasSameNext = next >= 0 && from.getParent(same[(std::size_t)next]) == other;
            const Vector3 wayTo = findWay(to, bone, hasSameNext ? next : -1);
            const Vector3 wayFrom = findWay(from, other, hasSameNext ? same[(std::size_t)next] : -1);
            CORE_ASSERT(other >= 0);
            const bool areKnown = length(wayTo) > 1.0e-5f && length(wayFrom) > 1.0e-5f;
            return areKnown && dot(normalize(wayTo), normalize(wayFrom)) < CLOSE ? fromTo(wayTo, wayFrom) : identity();
        }

        // How much taller the one is, by how high up both have their first bone, such as the hips
        float findRatio(const Skeleton& from, const Skeleton& to, const std::vector<int>& same)
        {
            for (std::size_t i = 0; i < same.size(); i++)
            {
                const float high = same[i] >= 0 ? from.getRestInModel(same[i]).position.y : 0.0f;
                const float own = to.getRestInModel((int)i).position.y;
                if (high > 1.0e-3f && own > 1.0e-3f)
                {
                    return own / high;
                }
            }
            CORE_ASSERT(!same.empty());
            return 1.0f;
        }

        struct Carrying
        {
            const Skeleton& from;
            const Skeleton& to;
            std::vector<int> same{};
            std::vector<Quaternion> rest{}; // From how the one is turned to how the other is
            float ratio = 1.0f;
        };

        // One moment, as where each bone is in its model
        void carryPose(const Carrying& how, std::span<const BonePlace> from, std::span<BonePlace> to)
        {
            CORE_ASSERT(from.size() == (std::size_t)how.from.getBoneCount());
            CORE_ASSERT(to.size() == how.same.size());
            for (std::size_t i = 0; i < to.size(); i++)
            {
                const int parent = how.to.getParent((int)i);
                const int other = how.same[i];
                const BonePlace& rest = how.to.getRestInModel((int)i);
                const BonePlace above = parent >= 0 ? to[(std::size_t)parent] : BonePlace{};
                const BonePlace restAbove = parent >= 0 ? how.to.getRestInModel(parent) : BonePlace{};
                const Quaternion turned = normalize(above.turn * inverse(restAbove.turn));
                to[i] = { above.position + rotate(rest.position - restAbove.position, turned), normalize(turned * rest.turn), rest.scale };
                if (other < 0)
                {
                    continue;
                }
                const int otherParent = how.from.getParent(other);
                const BonePlace fromAbove = otherParent >= 0 ? from[(std::size_t)otherParent] : BonePlace{};
                const BonePlace fromRestAbove = otherParent >= 0 ? how.from.getRestInModel(otherParent) : BonePlace{};
                const Quaternion fromTurned = normalize(fromAbove.turn * inverse(fromRestAbove.turn));
                const Vector3 usual = fromAbove.position + rotate(how.from.getRestInModel(other).position - fromRestAbove.position, fromTurned);
                to[i].position += (from[(std::size_t)other].position - usual) * how.ratio; // Such as hips that bob
                to[i].turn = normalize(from[(std::size_t)other].turn * how.rest[i]);
            }
        }

        // One that isn't taken
        std::string findFreeName(const Skeleton& skeleton, const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            for (int i = 2; i <= skeleton.getAnimationCount() + 1 && skeleton.findAnimation(name) >= 0; i++)
            {
                const std::string other = name + " " + std::to_string(i);
                if (skeleton.findAnimation(other) < 0)
                {
                    return other;
                }
            }
            return name;
        }

        void carryMove(const Carrying& how, int animation, const std::string& source, Skeleton& to)
        {
            const Skeleton& from = how.from;
            const int frames = from.getFrameCount(animation);
            const float perSecond = from.getFramesPerSecond(animation);
            std::vector<BonePlace> pose((std::size_t)from.getBoneCount());
            std::vector<BonePlace> made((std::size_t)frames * how.same.size());
            CORE_ASSERT(perSecond > 0.0f);
            for (int frame = 0; frame < frames; frame++)
            {
                from.getPose(animation, (float)frame / perSecond, pose);
                from.placeInModel(pose);
                carryPose(how, pose, std::span(made).subspan((std::size_t)frame * how.same.size(), how.same.size()));
            }
            const int added = to.addAnimation(findFreeName(to, from.getAnimationName(animation)), perSecond, made);
            if (!CORE_ASSERT(added >= 0))
            {
                return;
            }
            const std::span<const AnimationEvent> events = from.getEvents(animation);
            to.setEvents(added, { events.begin(), events.end() });
            to.setGoesRound(added, from.goesRound(animation));
            to.setSource(added, source);
        }
    }

    bool seemsToGoRound(const Skeleton& skeleton, int animation)
    {
        constexpr float SAME = 0.996f; // Within about 10 degrees
        const std::vector<std::string> words = split(skeleton.getAnimationName(animation));
        if (hasWord(words, ONCE) || hasWord(words, ROUND))
        {
            return !hasWord(words, ONCE);
        }
        std::vector<BonePlace> first((std::size_t)skeleton.getBoneCount());
        std::vector<BonePlace> last(first.size());
        skeleton.getPose(animation, 0.0f, first);
        skeleton.getPose(animation, skeleton.getSeconds(animation), last);
        CORE_ASSERT(first.size() == last.size());
        for (std::size_t i = 0; i < first.size(); i++)
        {
            const Quaternion& a = first[i].turn;
            const Quaternion& b = last[i].turn;
            const float alike = std::abs(a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w);
            const float far = distance(first[i].position, last[i].position);
            const float size = std::max(length(first[i].position), 0.05f);
            if (alike < SAME || far > size * 0.1f)
            {
                return false;
            }
        }
        CORE_ASSERT(skeleton.getFrameCount(animation) > 0);
        return true;
    }

    bool seemsToGoRound(std::string_view name)
    {
        const std::vector<std::string> words = split(name);
        CORE_ASSERT(words.size() <= name.size());
        return !hasWord(words, ONCE);
    }

    void changeMoves(std::span<const MoveChoices> choices, Skeleton& skeleton)
    {
        for (int i = 0; i < skeleton.getAnimationCount(); i++)
        {
            const std::string from = skeleton.getFirstName(i);
            const auto it = std::find_if(choices.begin(), choices.end(), [&from](const MoveChoices& each) { return each.from == from; });
            CORE_ASSERT(!from.empty());
            if (it == choices.end())
            {
                continue;
            }
            if (it->marks.has_value())
            {
                skeleton.setEvents(i, *it->marks);
            }
            skeleton.speedUp(i, it->speed);
            skeleton.setGoesRound(i, it->goesRound.value_or(skeleton.goesRound(i)));
            if (!it->name.empty())
            {
                skeleton.rename(i, it->name);
            }
            CORE_ASSERT(it->speed > 0.0f);
        }
    }

    bool borrowMoves(const Skeleton& from, const std::string& source, Skeleton& to)
    {
        CORE_ASSERT(&from != &to);
        if (from.getAnimationCount() == 0 || from.getBoneCount() == 0 || to.getBoneCount() == 0)
        {
            return false;
        }
        Carrying how = { .from = from, .to = to, .same = matchBones(from, to) };
        const std::size_t matched = (std::size_t)std::count_if(how.same.begin(), how.same.end(), [](int bone) { return bone >= 0; });
        const std::size_t fewest = (std::size_t)std::min(from.getBoneCount(), to.getBoneCount());
        if (matched * 2 < fewest)
        {
            return false;
        }
        for (std::size_t i = 0; i < how.same.size(); i++)
        {
            const int other = how.same[i];
            how.rest.push_back(other < 0 ? identity() : normalize(inverse(from.getRestInModel(other).turn) * align(from, to, how.same, (int)i) * to.getRestInModel((int)i).turn));
        }
        how.ratio = findRatio(from, to, how.same);
        CORE_ASSERT(how.ratio > 0.0f);
        const int count = from.getAnimationCount();
        for (int i = 0; i < count; i++)
        {
            carryMove(how, i, source, to);
        }
        return true;
    }
}
