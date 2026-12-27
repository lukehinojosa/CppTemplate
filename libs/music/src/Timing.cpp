#include "music/Timing.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <limits>
#include <numeric>

#include <core/Assert.h>

#include "Grid.h"

namespace music
{
    namespace
    {
        constexpr double TWICE = 0.035; // Two of the same this close are one press
        constexpr double TOGETHER = 0.03;
        constexpr double SLOPPIEST = 0.045; // Seconds
        constexpr double NEATEST = 0.006;

        // Which presses belong together, and when that was
        struct Group
        {
            std::vector<std::size_t> taps;
            double at = 0.0; // In seconds
        };

        double findMiddle(std::vector<double> values)
        {
            if (values.empty())
            {
                return 0.0;
            }
            const std::ptrdiff_t half = (std::ptrdiff_t)(values.size() / 2);
            std::nth_element(values.begin(), values.begin() + half, values.end());
            const double upper = values[(std::size_t)half];
            const double lower = values.size() % 2 == 0 ? *std::max_element(values.begin(), values.begin() + half) : upper;
            CORE_ASSERT(lower <= upper);
            return (lower + upper) * 0.5;
        }

        std::vector<Tap> removeDoubles(std::span<const Tap> taps)
        {
            std::vector<Tap> sorted(taps.begin(), taps.end());
            std::stable_sort(sorted.begin(), sorted.end(), [](const Tap& a, const Tap& b) { return a.at < b.at; });
            std::vector<Tap> kept;
            for (const Tap& tap : sorted)
            {
                const bool isDouble = std::any_of(kept.rbegin(), kept.rbegin() + (std::ptrdiff_t)std::min<std::size_t>(kept.size(), 8), [&tap](const Tap& other) { return other.key == tap.key && tap.at - other.at < TWICE; });
                isDouble ? void() : kept.push_back(tap);
            }
            CORE_ASSERT(kept.size() <= taps.size());
            return kept;
        }

        std::vector<Group> groupTaps(const std::vector<Tap>& taps)
        {
            std::vector<Group> groups;
            for (std::size_t i = 0; i < taps.size(); i++)
            {
                const bool isWith = !groups.empty() && taps[i].at - taps[groups.back().taps.front()].at < TOGETHER;
                isWith ? void() : groups.push_back({});
                groups.back().taps.push_back(i);
            }
            for (Group& group : groups)
            {
                const double sum = std::accumulate(group.taps.begin(), group.taps.end(), 0.0, [&taps](double all, std::size_t i) { return all + taps[i].at; });
                group.at = sum / (double)group.taps.size();
                CORE_ASSERT(!group.taps.empty());
            }
            return groups;
        }

        // What's being worked out, step by step
        struct Search
        {
            std::vector<double> times; // Of the groups, in seconds
            GridWish wish;
            double perSecond = 0.0; // Ticks
            double lag = 0.0; // In seconds
            double spread = 0.03;
            Fit fit;

            std::vector<Onset> getOnsets() const
            {
                std::vector<Onset> onsets;
                onsets.reserve(times.size());
                for (const double time : times)
                {
                    onsets.push_back({ (time - lag) * perSecond, 1.0f });
                }
                CORE_ASSERT(onsets.size() == times.size());
                return onsets;
            }

            // Of those on the beat, unless they're few. What's between them may well be off on purpose.
            std::vector<double> getOnBeats(const std::vector<double>& offs) const
            {
                constexpr std::size_t FEW = 3;
                std::vector<double> kept;
                CORE_ASSERT(offs.size() == fit.places.size());
                for (std::size_t i = 0; i < offs.size(); i++)
                {
                    fit.places[i] % BEAT == 0 ? kept.push_back(offs[i]) : void();
                }
                return kept.size() >= FEW ? kept : offs;
            }

            // How late each was, in seconds
            std::vector<double> getOffs() const
            {
                std::vector<double> offs;
                offs.reserve(times.size());
                CORE_ASSERT(perSecond > 0.0);
                for (std::size_t i = 0; i < times.size(); i++)
                {
                    offs.push_back(times[i] - wish.swing.move(fit.places[i]) / perSecond);
                }
                return offs;
            }
        };

        // Bars that seem to be the same are taken together, so that one hasty press doesn't count for much
        void poolBars(const Search& search, std::vector<Onset>& onsets)
        {
            const int bar = search.wish.meter.getBar();
            const double near = 0.075 * search.perSecond;
            struct Bar
            {
                std::size_t first = 0;
                std::size_t count = 0;
                int number = 0;
            };
            std::vector<Bar> bars;
            for (std::size_t i = 0; i < onsets.size(); i++)
            {
                const int number = search.fit.places[i] / bar;
                bars.empty() || bars.back().number != number ? bars.push_back({ i, 0, number }) : void();
                bars.back().count++;
            }
            const std::vector<Onset> as = onsets;
            const auto isAlike = [&as, near, bar](const Bar& a, const Bar& b) {
                bool isSame = a.count == b.count;
                for (std::size_t i = 0; isSame && i < a.count; i++)
                {
                    isSame = std::abs((as[a.first + i].at - a.number * bar) - (as[b.first + i].at - b.number * bar)) < near;
                }
                return isSame;
            };
            for (const Bar& each : bars)
            {
                for (std::size_t i = 0; i < each.count; i++)
                {
                    std::vector<double> places;
                    for (const Bar& other : bars)
                    {
                        isAlike(each, other) ? places.push_back(as[other.first + i].at - other.number * bar) : void();
                    }
                    CORE_ASSERT(!places.empty());
                    onsets[each.first + i] = { findMiddle(places) + each.number * bar, (float)std::min<std::size_t>(places.size(), 6) };
                }
            }
            CORE_ASSERT(onsets.size() == as.size());
        }

        // Places first, then what those say about the player, and again
        void refine(Search& search, bool isTempoKnown)
        {
            constexpr int PASSES = 4;
            for (int pass = 0; pass < PASSES; pass++)
            {
                search.wish.spread = (float)(search.spread * search.perSecond);
                std::vector<Onset> onsets = search.getOnsets();
                search.fit = fitToGrid(onsets, search.wish);
                poolBars(search, onsets);
                search.fit = fitToGrid(onsets, search.wish);
                std::vector<double> offs = search.getOffs();
                if (!isTempoKnown && search.times.size() >= 3)
                {
                    // The straight line through them all is the speed that was really kept
                    double x = 0.0;
                    double y = 0.0;
                    double xx = 0.0;
                    double xy = 0.0;
                    const double n = (double)search.times.size();
                    for (std::size_t i = 0; i < search.times.size(); i++)
                    {
                        const double tick = search.wish.swing.move(search.fit.places[i]);
                        x += tick;
                        y += search.times[i];
                        xx += tick * tick;
                        xy += tick * search.times[i];
                    }
                    const double under = n * xx - x * x;
                    const double slope = under > 0.0 ? (n * xy - x * y) / under : 0.0;
                    search.perSecond = slope > 0.0 ? std::clamp(1.0 / slope, search.perSecond * 0.9, search.perSecond * 1.1) : search.perSecond;
                    offs = search.getOffs();
                }
                search.lag = findMiddle(search.getOnBeats(offs));
                std::vector<double> away;
                std::transform(offs.begin(), offs.end(), std::back_inserter(away), [&search](double off) { return std::abs(off - search.lag); });
                // Few presses say little about how neat someone is
                const double seen = findMiddle(away) * 1.48;
                const double weight = (double)away.size() / ((double)away.size() + 6.0);
                search.spread = std::clamp(seen * weight + 0.022 * (1.0 - weight), NEATEST, SLOPPIEST);
                CORE_ASSERT(std::isfinite(search.lag));
            }
        }

        // A click tells the beat, but not how late the speakers and the player are
        double findLag(Search search)
        {
            constexpr int STEPS = 14;
            double best = std::numeric_limits<double>::infinity();
            double lag = 0.0;
            search.wish.spread = (float)(0.028 * search.perSecond);
            search.wish.busy = 0.5f; // However busy it's thought to be, the player is as late
            for (int i = 0; i <= STEPS; i++)
            {
                search.lag = -0.08 + 0.02 * i;
                const double unlikely = (search.lag - 0.02) / 0.09;
                const double cost = fitToGrid(search.getOnsets(), search.wish).cost + unlikely * unlikely * 2.0;
                lag = cost < best ? search.lag : lag;
                best = std::min(best, cost);
            }
            CORE_ASSERT(std::isfinite(best));
            CORE_ASSERT(std::abs(lag) < 0.3);
            return lag;
        }

        double findCost(const Search& search)
        {
            CORE_ASSERT(search.spread > 0.0);
            // Neater is better, but each has its own idea of how neat that is, so those are made comparable
            return search.fit.cost + (double)search.times.size() * std::log(search.spread / NEATEST);
        }

        // Late off-beats that are all as late are meant to be
        Search findSwing(const Search& plain, bool isTempoKnown)
        {
            constexpr double WORTH = 3.0; // How much more likely it has to be than playing straight
            Search best = plain;
            double least = findCost(plain) - WORTH;
            for (const int step : { BEAT / 2, BEAT / 4 })
            {
                for (const float amount : { 0.4f, 0.7f, 1.0f })
                {
                    Search each = plain;
                    each.wish.swing = { amount, step };
                    refine(each, isTempoKnown);
                    std::vector<double> late;
                    for (std::size_t i = 0; i < each.times.size(); i++)
                    {
                        const int place = each.fit.places[i];
                        place % (step * 2) == step ? late.push_back(((each.times[i] - each.lag) * each.perSecond - place) / (step / 3.0)) : void();
                    }
                    // A few that are late by chance don't swing yet
                    const std::ptrdiff_t steady = std::count_if(late.begin(), late.end(), [](double by) { return by > 0.2; });
                    if (late.size() < 4 || steady * 5 < (std::ptrdiff_t)late.size() * 4)
                    {
                        continue;
                    }
                    each.wish.swing.amount = (float)std::clamp(std::round(findMiddle(late) * 20.0) / 20.0, 0.0, 1.0);
                    each.wish.swing.amount > 0.15f ? refine(each, isTempoKnown) : void();
                    const double cost = findCost(each);
                    const bool isBetter = each.wish.swing.amount > 0.15f && cost < least;
                    least = isBetter ? cost : least;
                    best = isBetter ? each : best;
                }
            }
            CORE_ASSERT(best.fit.places.size() == best.times.size());
            return best;
        }

        // Without a click the first press is taken for the first beat, unless another is much likelier
        void findStart(Search& search)
        {
            const int beats = search.wish.meter.beats;
            CORE_ASSERT(!search.times.empty());
            const int first = search.fit.places.front() / BEAT * BEAT;
            std::for_each(search.fit.places.begin(), search.fit.places.end(), [first](int& place) { place -= first; });
            search.lag += first / search.perSecond;
            CORE_ASSERT(beats > 0);
        }

        int chooseLength(double ticks, int room, const Meter& meter)
        {
            const int step = meter.getStep();
            CORE_ASSERT(step > 0);
            CORE_ASSERT(room > 0);
            const int whole = std::max((int)std::lround(ticks / step), 1) * step;
            const bool isNearlyUp = std::abs(whole - room) <= step / 2 || whole > room;
            return isNearlyUp && whole <= room * 5 / 4 ? room : whole;
        }

        std::string describe(const Meant& meant, const Meter& meter)
        {
            int eighths = 0;
            int quick = 0;
            int threes = 0;
            for (const Note& note : meant.notes)
            {
                const int within = note.start % BEAT;
                eighths += within == BEAT / 2 ? 1 : 0;
                threes += within % (BEAT / 3) == 0 && within != 0 ? 1 : 0;
                quick += within != 0 && within != BEAT / 2 && within % (BEAT / 3) != 0 ? 1 : 0;
            }
            std::string says = meter.split == 3 ? (quick > 0 ? "Heard as threes, some of them quick" : "Heard as beats of three") : quick > 0 ? "Heard as sixteenths" : eighths > 0 ? "Heard as eighths" : "Heard as plain beats";
            says += meant.swing.amount > 0.0f ? " that swing" : "";
            says += threes > 0 && meter.split == 2 ? ", with some in threes" : "";
            const int late = (int)std::lround(meant.lag * 1000.0f);
            says += std::abs(late) >= 5 ? ". You're " + std::to_string(std::abs(late)) + (late > 0 ? " ms late" : " ms early") + " as a rule, which is taken off" : "";
            says += meant.doubles > 0 ? ". " + std::to_string(meant.doubles) + (meant.doubles == 1 ? " press that bounced is left out" : " presses that bounced are left out") : "";
            CORE_ASSERT(!says.empty());
            return says + ".";
        }
    }

    std::optional<float> findTempo(std::span<const double> times, const Meter& meter)
    {
        if (times.size() < 3)
        {
            return {};
        }
        constexpr double SLOWEST = 1.2; // Seconds in a beat
        constexpr double STEP = 0.002;
        // How likely each distance between two presses is, in beats
        using Parts = std::array<std::array<double, 2>, 7>;
        constexpr Parts IN_TWOS = { { { 1.0, 1.0 }, { 2.0, 0.7 }, { 3.0, 0.3 }, { 4.0, 0.5 }, { 0.5, 0.45 }, { 0.25, 0.15 }, { 1.5, 0.2 } } };
        constexpr Parts IN_THREES = { { { 1.0, 1.0 }, { 2.0, 0.7 }, { 3.0, 0.3 }, { 4.0, 0.5 }, { 1.0 / 3.0, 0.5 }, { 2.0 / 3.0, 0.4 }, { 4.0 / 3.0, 0.2 } } };
        const Parts& parts = meter.split == 3 ? IN_THREES : IN_TWOS;
        const double common = meter.split == 3 ? 88.0 : 112.0; // Beats a minute that most tunes are near
        double best = 0.5;
        double most = -1.0;
        for (int i = 0; 0.3 + STEP * i < SLOWEST; i++)
        {
            const double beat = 0.3 + STEP * i;
            double fits = 0.0;
            for (std::size_t a = 0; a < times.size(); a++)
            {
                for (std::size_t b = a + 1; b < times.size() && times[b] - times[a] < beat * 4.5; b++)
                {
                    for (const std::array<double, 2>& part : parts)
                    {
                        const double away = (times[b] - times[a] - beat * part[0]) / 0.022;
                        fits += part[1] * std::exp(-away * away * 0.5);
                    }
                }
            }
            const double usual = std::log2(60.0 / beat / common) / 0.75;
            fits *= std::exp(-usual * usual * 0.5);
            best = fits > most ? beat : best;
            most = std::max(most, fits);
        }
        CORE_ASSERT(best > 0.0);
        CORE_ASSERT(most >= 0.0);
        return (float)(60.0 / best);
    }

    Meant findMeant(std::span<const Tap> taps, const TimingWish& wish)
    {
        Meant meant;
        const std::vector<Tap> kept = removeDoubles(taps);
        const std::vector<Group> groups = groupTaps(kept);
        meant.doubles = (int)(taps.size() - kept.size());
        Search search;
        std::transform(groups.begin(), groups.end(), std::back_inserter(search.times), [](const Group& group) { return group.at; });
        meant.tempo = wish.tempo.has_value() ? *wish.tempo : findTempo(search.times, wish.meter).value_or(110.0f) * wish.speed;
        if (groups.empty() || !CORE_ASSERT(meant.tempo > 0.0f))
        {
            return meant;
        }
        const bool isKnown = wish.tempo.has_value();
        search.perSecond = meant.tempo / 60.0 * BEAT;
        search.wish.meter = wish.meter;
        search.wish.busy = wish.busy;
        search.wish.swing = wish.canSwing ? Swing{} : wish.swing;
        search.lag = isKnown ? findLag(search) : search.times.front();
        refine(search, isKnown);
        search = wish.canSwing && wish.meter.split == 2 ? findSwing(search, isKnown) : search;
        isKnown ? void() : findStart(search);
        meant.tempo = (float)(search.perSecond / BEAT * 60.0);
        meant.swing = search.wish.swing;
        meant.lag = isKnown ? (float)search.lag : 0.0f;
        meant.spread = (float)search.spread;
        const int bar = wish.meter.getBar();
        const int last = search.fit.places.back();
        meant.bars = last / bar + 1;
        for (std::size_t i = 0; i < groups.size(); i++)
        {
            const int place = search.fit.places[i];
            const int next = i + 1 < groups.size() ? search.fit.places[i + 1] : meant.bars * bar;
            for (const std::size_t which : groups[i].taps)
            {
                const Tap& tap = kept[which];
                const int late = (int)std::lround((tap.at - search.lag) * search.perSecond - place);
                meant.notes.push_back({ .start = place, .length = chooseLength(tap.length * search.perSecond, std::max(next - place, 1), wish.meter), .key = tap.key, .loud = tap.loud, .late = late });
            }
        }
        meant.says = describe(meant, wish.meter);
        CORE_ASSERT(meant.notes.size() == kept.size());
        return meant;
    }

    void lineUpAgain(Song& song, int pattern, int instrument, float busy)
    {
        if (!CORE_ASSERT(pattern >= 0 && pattern < (int)song.patterns.size()) || !CORE_ASSERT(busy >= 0.0f && busy <= 1.0f))
        {
            return;
        }
        std::vector<Note>& notes = song.patterns[(std::size_t)pattern].notes;
        const double perTick = song.getSecondsPerTick();
        const bool isAll = instrument < 0;
        std::vector<Note*> played;
        for (Note& note : notes)
        {
            (isAll || note.instrument == instrument) && note.late != 0 ? played.push_back(&note) : void();
        }
        std::stable_sort(played.begin(), played.end(), [](const Note* pA, const Note* pB) { return pA->start + pA->late < pB->start + pB->late; });
        std::vector<Onset> onsets;
        std::vector<std::size_t> which;
        for (const Note* pNote : played)
        {
            const double at = pNote->start + pNote->late;
            const bool isWith = !onsets.empty() && (at - onsets.back().at) * perTick < TOGETHER;
            isWith ? void() : onsets.push_back({ at, 1.0f });
            which.push_back(onsets.size() - 1);
        }
        const Fit fit = fitToGrid(onsets, { .meter = song.meter, .swing = song.swing, .busy = busy, .spread = (float)(0.022 / perTick) });
        const int end = song.patterns[(std::size_t)pattern].bars * song.meter.getBar();
        for (std::size_t i = 0; i < played.size(); i++)
        {
            const int at = played[i]->start + played[i]->late;
            const int place = std::min(fit.places[which[i]], end - 1);
            played[i]->start = place;
            played[i]->late = at != place ? at - place : 1; // It stays one that was played in
        }
        song.sortNotes(pattern);
    }
}
