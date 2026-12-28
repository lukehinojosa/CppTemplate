#include "remote/Messages.h"

#include <utility>

#include <core/Assert.h>

namespace remote
{
    using core::Data;
    using engine::FrameCosts;

    namespace
    {
        engine::Vector3 readVector(const Data& list)
        {
            CORE_ASSERT(list.getCount() == 0 || list.getCount() == 3);
            return { readNumber(list, 0), readNumber(list, 1), readNumber(list, 2) };
        }

        Data writeVector(engine::Vector3 vector)
        {
            return writeNumbers({ vector.x, vector.y, vector.z });
        }

        Data writeHistory(const FrameCosts::History& history)
        {
            Data data = Data::makeList();
            for (const float seconds : history)
            {
                data.add(seconds);
            }
            CORE_ASSERT(data.getCount() == history.size());
            return data;
        }

        FrameCosts::History readHistory(const Data& data)
        {
            FrameCosts::History history;
            for (std::size_t i = 0; i < data.getCount(); i++)
            {
                history.push_back(readNumber(data, i));
            }
            CORE_ASSERT(history.size() == data.getCount());
            return history;
        }
    }

    Data writeNumbers(std::initializer_list<float> numbers)
    {
        Data data = Data::makeList();
        for (const float number : numbers)
        {
            data.add(number);
        }
        CORE_ASSERT(data.getCount() == numbers.size());
        return data;
    }

    float readNumber(const Data& list, std::size_t which)
    {
        return which < list.getCount() ? (float)list.at(which).getNumber() : 0.0f;
    }

    Data writeStatus(const Status& status)
    {
        CORE_ASSERT(status.stepsDue >= 0);
        CORE_ASSERT(status.values.isGroup());
        Data data = Data::makeGroup();
        data.set("title", status.title);
        data.set("scene", status.scene);
        data.set("held", status.isHeld);
        data.set("steps", status.stepsDue);
        data.set("headset", status.isInHeadset);
        data.set("frame", status.frameSeconds);
        data.set("eye", writeVector(status.eye.position));
        data.set("forward", writeVector(status.eye.forward));
        data.set("up", writeVector(status.eye.up));
        data.set("view", status.eye.fieldOfView);
        data.set("values", status.values);
        return data;
    }

    Status readStatus(const Data& data)
    {
        Status status;
        CORE_ASSERT(data.isGroup());
        status.title = data.get("title").getText();
        status.scene = data.get("scene").getText();
        status.isHeld = data.get("held").getFlag();
        status.stepsDue = (int)data.get("steps").getWhole();
        status.isInHeadset = data.get("headset").getFlag();
        status.frameSeconds = data.get("frame").getNumber();
        status.eye = { readVector(data.get("eye")), readVector(data.get("forward")), readVector(data.get("up")), (float)data.get("view").getNumber() };
        if (data.get("values").isGroup())
        {
            status.values = data.get("values");
        }
        CORE_ASSERT(status.values.isGroup());
        return status;
    }

    Data writeCosts(const FrameCosts& costs)
    {
        const FrameCosts::Summary& summary = costs.getSummary();
        CORE_ASSERT(summary.number > 0);
        Data data = Data::makeGroup();
        data.set("number", summary.number);
        data.set("graphics", summary.hasGraphics);
        data.set("parts", summary.hasGraphicsParts);
        Data list = Data::makeList();
        for (const FrameCosts::Cost& cost : summary.costs)
        {
            Data one = Data::makeList();
            one.add(cost.name);
            one.add(cost.depth);
            one.add(cost.processor);
            one.add(cost.graphics);
            list.add(std::move(one));
        }
        data.set("costs", std::move(list));
        Data tallies = Data::makeGroup();
        for (const FrameCosts::Tally& tally : summary.tallies)
        {
            tallies.set(tally.name, tally.count);
        }
        data.set("tallies", std::move(tallies));
        data.set("processor_history", writeHistory(costs.getProcessorHistory()));
        data.set("graphics_history", writeHistory(costs.getGraphicsHistory()));
        CORE_ASSERT(data.get("costs").getCount() == summary.costs.size());
        return data;
    }

    void readCosts(const Data& data, FrameCosts& costs)
    {
        FrameCosts::Summary summary;
        summary.number = (int)data.get("number").getWhole();
        summary.hasGraphics = data.get("graphics").getFlag();
        summary.hasGraphicsParts = data.get("parts").getFlag();
        const Data& list = data.get("costs");
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            const Data& one = list.at(i);
            if (one.getCount() == 4)
            {
                summary.costs.push_back({ one.at(0).getText(), (int)one.at(1).getWhole(), one.at(2).getNumber(), one.at(3).getNumber() });
            }
        }
        CORE_ASSERT(summary.costs.size() <= list.getCount());
        const Data& tallies = data.get("tallies");
        for (std::size_t i = 0; i < tallies.getCount(); i++)
        {
            summary.tallies.push_back({ tallies.getName(i), tallies.at(i).getNumber() });
        }
        if (summary.number > 0 && !summary.costs.empty())
        {
            costs.show(std::move(summary), readHistory(data.get("processor_history")), readHistory(data.get("graphics_history")));
        }
    }
}
