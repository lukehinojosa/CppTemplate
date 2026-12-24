#include "editor/PlainText.h"

#include <algorithm>
#include <vector>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr std::size_t GAP = 2; // Between columns

        // One value on one line
        std::string writeValue(const core::Data& data)
        {
            using Kind = core::Data::Kind;
            switch (data.getKind())
            {
                case Kind::NOTHING: return {};
                case Kind::FLAG: return data.getFlag() ? "yes" : "no";
                case Kind::TEXT: return data.getText();
                case Kind::WHOLE:
                case Kind::NUMBER:
                case Kind::LIST:
                case Kind::GROUP: break;
            }
            return data.write(false);
        }

        std::string writeRow(const std::vector<std::string>& cells, const std::vector<std::size_t>& widths)
        {
            CORE_ASSERT(cells.size() == widths.size());
            CORE_ASSERT(!cells.empty());
            std::string line;
            for (std::size_t i = 0; i < cells.size(); i++)
            {
                line += cells[i] + std::string(widths[i] - std::min(widths[i], cells[i].size()) + GAP, ' ');
            }
            line.erase(line.find_last_not_of(' ') + 1);
            return line + "\n";
        }

        std::string writeTable(const core::Data& list)
        {
            const core::Data& first = list.at(0);
            CORE_ASSERT(first.isGroup());
            std::vector<std::vector<std::string>> rows(list.getCount());
            std::vector<std::size_t> widths(first.getCount());
            for (std::size_t row = 0; row < rows.size(); row++)
            {
                for (std::size_t i = 0; i < widths.size(); i++)
                {
                    rows[row].push_back(writeValue(list.at(row).get(first.getName(i))));
                    widths[i] = std::max(widths[i], rows[row][i].size());
                }
            }
            std::string text;
            for (const std::vector<std::string>& cells : rows)
            {
                text += widths.empty() ? "\n" : writeRow(cells, widths);
            }
            CORE_ASSERT(!text.empty());
            return text;
        }
    }

    std::string writePlainly(const core::Data& data)
    {
        std::string text;
        if (data.isGroup())
        {
            for (std::size_t i = 0; i < data.getCount(); i++)
            {
                text += data.getName(i) + ": " + writeValue(data.at(i)) + "\n";
            }
        }
        else if (data.isList() && data.at(0).isGroup())
        {
            text = writeTable(data);
        }
        else if (data.isList())
        {
            for (std::size_t i = 0; i < data.getCount(); i++)
            {
                text += writeValue(data.at(i)) + "\n";
            }
        }
        else
        {
            text = writeValue(data);
        }
        if (!text.empty() && text.back() != '\n')
        {
            text += "\n";
        }
        CORE_ASSERT(text.empty() || text.back() == '\n');
        CORE_ASSERT(!data.isNothing() || text.empty());
        return text;
    }
}
