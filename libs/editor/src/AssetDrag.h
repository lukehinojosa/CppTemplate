#pragma once

#include <string>
#include <vector>

#include <imgui.h>

namespace editor
{
    // What files are dragged as, from the Project window to anything that wants them
    constexpr const char* ASSET_PAYLOAD = "ASSET";

    // Between BeginDragDropSource() and its end. Their paths are counted from the project's folder.
    void setDraggedAssets(const std::vector<std::string>& paths);
    std::vector<std::string> readDraggedAssets(const ImGuiPayload& payload);
    // Those being dragged right now, whatever is under the mouse, or none
    std::vector<std::string> getDraggedAssets();
}
