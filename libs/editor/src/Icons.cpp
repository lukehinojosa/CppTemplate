#include "Icons.h"

#include <algorithm>
#include <array>
#include <utility>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <objects/GameObject.h>
#include <objects/InputEvents.h>

#include "Files.h"

namespace editor
{
    namespace
    {
        struct Sort
        {
            const char* pEndings = nullptr;
            FileIcon icon;
        };

        constexpr std::array<Sort, 11> SORTS = { {
            { ".prefab", { ICON_FA_CUBE, IM_COL32(120, 175, 245, 255) } },
            { ".scene", { ICON_FA_MOUNTAIN_SUN, IM_COL32(230, 230, 235, 255) } },
            { ".glb .obj .gltf .fbx .blend", { ICON_FA_CUBES, IM_COL32(200, 205, 212, 255) } },
            { ".png .jpg .jpeg .bmp .gif .qoi .tga .psd .dds .hdr .aseprite .ase", { ICON_FA_IMAGE, IM_COL32(150, 205, 150, 255) } },
            { ".wav .ogg .mp3 .qoa .mid .midi", { ICON_FA_MUSIC, IM_COL32(240, 185, 95, 255) } },
            { ".effect", { ICON_FA_FIRE, IM_COL32(245, 140, 80, 255) } },
            { ".ttf .otf", { ICON_FA_FONT, IM_COL32(210, 170, 225, 255) } },
            { ".frag.hlsl .comp.hlsl .cube", { ICON_FA_WAND_MAGIC_SPARKLES, IM_COL32(215, 160, 240, 255) } },
            { ".cpp .h .hlsl .hlsli .glsl .cmake .py", { ICON_FA_FILE_CODE, IM_COL32(140, 200, 215, 255) } },
            { ".txt .md .json .yaml .yml .csv .project", { ICON_FA_FILE_LINES, IM_COL32(190, 192, 196, 255) } },
            { "", { ICON_FA_FILE, IM_COL32(150, 152, 158, 255) } },
        } };
        constexpr ImU32 FOLDER_COLOR = IM_COL32(205, 180, 120, 255);
    }

    const char* getEventIcon(std::string_view event)
    {
        constexpr std::array<std::pair<std::string_view, const char*>, 4> KINDS = { { { "Control", ICON_FA_HAND_POINTER }, { "Key", ICON_FA_KEYBOARD }, { "Mouse", ICON_FA_COMPUTER_MOUSE }, { "Gamepad", ICON_FA_GAMEPAD } } };
        CORE_ASSERT(!event.empty());
        const auto it = std::find_if(KINDS.begin(), KINDS.end(), [event](const std::pair<std::string_view, const char*>& kind) { return event.starts_with(kind.first); });
        return it != KINDS.end() && objects::isInputEvent(event) ? it->second : ICON_FA_BULLHORN;
    }

    const char* getObjectIcon(const objects::GameObject& object)
    {
        constexpr std::array<std::pair<const char*, const char*>, 28> ICONS = { { { "Canvas", ICON_FA_DISPLAY }, { "Panel", ICON_FA_TABLE_COLUMNS }, { "Text", ICON_FA_FONT }, { "Picture", ICON_FA_IMAGE }, { "Bar", ICON_FA_BATTERY_HALF }, { "Space", ICON_FA_ARROWS_LEFT_RIGHT }, { "Button", ICON_FA_ARROW_POINTER }, { "Slider", ICON_FA_SLIDERS }, { "Switch", ICON_FA_TOGGLE_ON }, { "Picker", ICON_FA_LIST }, { "TextBox", ICON_FA_KEYBOARD }, { "Theme", ICON_FA_PALETTE }, { "Language", ICON_FA_LANGUAGE }, { "Canvases", ICON_FA_DISPLAY }, { "Camera", ICON_FA_VIDEO }, { "Light", ICON_FA_LIGHTBULB }, { "Sky", ICON_FA_CLOUD }, { "Sound", ICON_FA_VOLUME_HIGH }, { "Music", ICON_FA_MUSIC }, { "Effect", ICON_FA_FIRE }, { "ComputeShader", ICON_FA_WAND_MAGIC_SPARKLES }, { "CameraShader", ICON_FA_WAND_MAGIC_SPARKLES }, { "Wind", ICON_FA_WIND }, { "Water", ICON_FA_WATER }, { "Spring", ICON_FA_FAUCET }, { "Model", ICON_FA_CUBES }, { "Shape", ICON_FA_CUBE }, { "Sprite", ICON_FA_IMAGE } } };
        for (const std::pair<const char*, const char*>& icon : ICONS)
        {
            CORE_ASSERT(icon.second != nullptr);
            if (object.find(icon.first) != nullptr)
            {
                return icon.second;
            }
        }
        return object.getComponents().empty() ? ICON_FA_FOLDER : ICON_FA_GEAR;
    }

    FileIcon getFileIcon(const std::string& path, bool isFolder)
    {
        CORE_ASSERT(!path.empty());
        const auto it = std::find_if(SORTS.begin(), SORTS.end() - 1, [&path](const Sort& sort) { return hasEnding(path, sort.pEndings); });
        CORE_ASSERT(it->icon.pIcon != nullptr);
        return isFolder ? FileIcon{ ICON_FA_FOLDER, FOLDER_COLOR } : it->icon;
    }
}
