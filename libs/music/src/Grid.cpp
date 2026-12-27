#include "Grid.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include <core/Assert.h>

namespace music
{
    namespace
    {
        enum class Feel : std::uint8_t
        {
            ANY, // On the beat, which says nothing
            STRAIGHT,
            THREES
        };

        struct Slot
        {
            int within; // Its beat
            float cost; // How unlikely it is, for a player who isn't in a hurry
            Feel feel;
        };

        constexpr std::array<Slot, 10> IN_TWOS = { {
            { 0, 0.15f, Feel::ANY }, { BEAT / 2, 0.75f, Feel::STRAIGHT }, { BEAT / 4, 2.0f, Feel::STRAIGHT }, { BEAT * 3 / 4, 1.8f, Feel::STRAIGHT },
            { BEAT / 3, 2.6f, Feel::THREES }, { BEAT * 2 / 3, 2.4f, Feel::THREES },
            { BEAT / 8, 5.5f, Feel::STRAIGHT }, { BEAT * 3 / 8, 5.5f, Feel::STRAIGHT }, { BEAT * 5 / 8, 5.5f, Feel::STRAIGHT }, { BEAT * 7 / 8, 5.0f, Feel::STRAIGHT },
        } };
        constexpr std::array<Slot, 7> IN_THREES = { {
            { 0, 0.15f, Feel::ANY }, { BEAT / 3, 0.9f, Feel::THREES }, { BEAT * 2 / 3, 0.7f, Feel::THREES }, { BEAT / 6, 2.4f, Feel::THREES },
            { BEAT / 2, 2.2f, Feel::THREES }, { BEAT * 5 / 6, 2.2f, Feel::THREES }, { BEAT / 4, 5.0f, Feel::STRAIGHT },
        } };

        struct Choice
        {
            int place = 0;
            Feel feel = Feel::ANY;
            double cost = 0.0;
            int from = -1; // Of the choices for the one before
        };

        std::span<const Slot> listSlots(const Meter& meter)
        {
            return meter.split == 3 ? std::span<const Slot>(IN_THREES) : std::span<const Slot>(IN_TWOS);
        }

        // Everywhere that a press could have been meant, near where it was
        std::vector<Choice> listChoices(const Onset& onset, const GridWish& wish)
        {
            const float hurry = 2.0f - 1.65f * std::clamp(wish.busy, 0.0f, 1.0f);
            const int bar = wish.meter.getBar();
            const int beat = (int)std::floor(onset.at / BEAT);
            const double spread = std::max((double)wish.spread / std::sqrt((double)onset.sure), 4.0);
            std::vector<Choice> choices;
            CORE_ASSERT(bar > 0);
            for (int each = beat - 1; each <= beat + 1; each++)
            {
                for (const Slot& slot : listSlots(wish.meter))
                {
                    const int place = each * BEAT + slot.within;
                    const double away = (onset.at - wish.swing.move(place)) / spread;
                    // Between beats that swing there's hardly ever more than the one note
                    const bool isCrowded = wish.swing.amount > 0.0f && wish.swing.step == BEAT / 2 && slot.within % (BEAT / 2) != 0;
                    const bool isFirst = ((place % bar) + bar) % bar == 0;
                    // A long way off is unlikely, but not impossible
                    const double off = std::min(away * away * 0.5, 4.0 + std::abs(away));
                    std::abs(onset.at - place) < BEAT * 0.75 && place >= 0 ? choices.push_back({ place, slot.feel, off + (isFirst ? 0.0 : (slot.cost + (isCrowded ? 3.0 : 0.0)) * hurry) }) : void();
                }
            }
            CORE_ASSERT(!choices.empty() || onset.at < 0.0);
            return choices;
        }

        double findStep(const Choice& before, const Choice& next)
        {
            constexpr double SAME_BEAT = 6.0;
            constexpr double OTHER_BEAT = 1.0;
            CORE_ASSERT(before.place >= 0);
            const bool isChange = before.feel != Feel::ANY && next.feel != Feel::ANY && before.feel != next.feel;
            const bool isSameBeat = before.place / BEAT == next.place / BEAT;
            return !isChange ? 0.0 : isSameBeat ? SAME_BEAT : OTHER_BEAT;
        }
    }

    Fit fitToGrid(std::span<const Onset> onsets, const GridWish& wish)
    {
        std::vector<std::vector<Choice>> all;
        for (const Onset& onset : onsets)
        {
            std::vector<Choice> choices = listChoices({ std::max(onset.at, 0.0), onset.sure }, wish);
            for (Choice& choice : choices)
            {
                double best = all.empty() ? 0.0 : std::numeric_limits<double>::infinity();
                for (std::size_t i = 0; !all.empty() && i < all.back().size(); i++)
                {
                    const Choice& before = all.back()[i];
                    const double cost = before.place < choice.place ? before.cost + findStep(before, choice) : std::numeric_limits<double>::infinity();
                    choice.from = cost < best ? (int)i : choice.from;
                    best = std::min(best, cost);
                }
                choice.cost += best;
            }
            std::erase_if(choices, [](const Choice& choice) { return !std::isfinite(choice.cost); });
            if (choices.empty()) // So close to the one before that nothing is left: just after it
            {
                const auto last = std::min_element(all.back().begin(), all.back().end(), [](const Choice& a, const Choice& b) { return a.cost < b.cost; });
                choices.push_back({ last->place + BEAT / 8, Feel::ANY, last->cost + 8.0, (int)(last - all.back().begin()) });
            }
            all.push_back(std::move(choices));
        }
        Fit fit;
        fit.places.resize(onsets.size());
        if (all.empty())
        {
            return fit;
        }
        const auto end = std::min_element(all.back().begin(), all.back().end(), [](const Choice& a, const Choice& b) { return a.cost < b.cost; });
        fit.cost = end->cost;
        int at = (int)(end - all.back().begin());
        for (std::size_t i = all.size(); i-- > 0;)
        {
            CORE_ASSERT(at >= 0 && at < (int)all[i].size());
            fit.places[i] = all[i][(std::size_t)at].place;
            at = all[i][(std::size_t)at].from;
        }
        CORE_ASSERT(std::is_sorted(fit.places.begin(), fit.places.end()));
        return fit;
    }
}
