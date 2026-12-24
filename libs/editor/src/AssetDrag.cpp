#include "AssetDrag.h"

#include <core/Assert.h>

namespace editor
{
    void setDraggedAssets(const std::vector<std::string>& paths)
    {
        std::string text;
        for (const std::string& path : paths)
        {
            text += (text.empty() ? "" : "\n") + path;
        }
        CORE_ASSERT(!text.empty());
        ImGui::SetDragDropPayload(ASSET_PAYLOAD, text.data(), text.size());
    }

    std::vector<std::string> readDraggedAssets(const ImGuiPayload& payload)
    {
        std::vector<std::string> paths;
        if (!payload.IsDataType(ASSET_PAYLOAD))
        {
            return paths;
        }
        const std::string text(static_cast<const char*>(payload.Data), (std::size_t)payload.DataSize);
        std::size_t at = 0;
        // Bounded: by how long the text is
        while (at < text.size())
        {
            const std::size_t end = std::min(text.find('\n', at), text.size());
            paths.push_back(text.substr(at, end - at));
            at = end + 1;
        }
        CORE_ASSERT(!paths.empty());
        return paths;
    }

    std::vector<std::string> getDraggedAssets()
    {
        const ImGuiPayload* pPayload = ImGui::GetDragDropPayload();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        return pPayload != nullptr ? readDraggedAssets(*pPayload) : std::vector<std::string>();
    }
}
