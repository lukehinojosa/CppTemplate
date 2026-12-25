#include "HierarchyWindow.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "AssetDrag.h"
#include "Look.h"
#include "SceneWindow.h"
#include "Text.h"
#include "ValueEditor.h"
#include "editor/Editor.h"

namespace editor
{
    using objects::GameObject;

    namespace
    {
        // What can be added from the menu, and what it's made of
        struct Kind
        {
            const char* pName = nullptr;
            const char* pComponent = nullptr;
            const char* pValue = nullptr; // Of that, to begin with
            const char* pTo = nullptr;
            const char* pStyle = nullptr; // For what's on a canvas, when it isn't the usual
        };

        constexpr std::array<Kind, 26> KINDS = { {
            { "Empty" },
            { "Box", "Shape" },
            { "Ball", "Shape", "form", "ball" },
            { "Cylinder", "Shape", "form", "cylinder" },
            { "Cone", "Shape", "form", "cone" },
            { "Plane", "Shape", "form", "plane" },
            { "Model", "Model" },
            { "Light", "Light" },
            { "Sun", "Light", "kind", "sun" },
            { "Sky", "Sky" },
            { "Camera", "Camera" },
            { "Sound", "Sound" },
            { "Canvas", "Canvas" },
            { "Panel", "Panel" },
            { "Row", "Panel", "flow", "row", "plain" },
            { "Text", "Text" },
            { "Picture", "Picture" },
            { "Bar", "Bar" },
            { "Space", "Space" },
            { "Button", "Button" },
            { "Slider", "Slider" },
            { "Switch", "Switch" },
            { "Picker", "Picker" },
            { "Text box", "TextBox" },
            { "Theme", "Theme" },
            { "Language", "Language" },
        } };
        constexpr std::size_t FIRST_UI = 12; // These have a menu of their own
        constexpr std::size_t FIRST_ELEMENT = 13;
        constexpr std::size_t LAST_ELEMENT = 23;

        const char* getIcon(const GameObject& object)
        {
            constexpr std::array<std::pair<const char*, const char*>, 20> ICONS = { { { "Canvas", ICON_FA_DISPLAY }, { "Panel", ICON_FA_TABLE_COLUMNS }, { "Text", ICON_FA_FONT }, { "Picture", ICON_FA_IMAGE }, { "Bar", ICON_FA_BATTERY_HALF }, { "Space", ICON_FA_ARROWS_LEFT_RIGHT }, { "Button", ICON_FA_ARROW_POINTER }, { "Slider", ICON_FA_SLIDERS }, { "Switch", ICON_FA_TOGGLE_ON }, { "Picker", ICON_FA_LIST }, { "TextBox", ICON_FA_KEYBOARD }, { "Theme", ICON_FA_PALETTE }, { "Language", ICON_FA_LANGUAGE }, { "Canvases", ICON_FA_DISPLAY }, { "Camera", ICON_FA_VIDEO }, { "Light", ICON_FA_LIGHTBULB }, { "Sky", ICON_FA_CLOUD }, { "Sound", ICON_FA_VOLUME_HIGH }, { "Model", ICON_FA_CUBES }, { "Shape", ICON_FA_CUBE } } };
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
    }

    HierarchyWindow::HierarchyWindow() : Window("Hierarchy", "Hierarchy")
    {
    }

    void HierarchyWindow::onCommands(Commands& commands)
    {
        const auto rename = [this](const core::Data& /*given*/) -> core::Result<core::Data>
        {
            const Edits& edits = getEditor().getChosenEdits();
            const GameObject* pObject = !edits.getChosen().empty() ? edits.find(edits.getChosen().back()) : nullptr;
            if (pObject == nullptr)
            {
                return core::Result<core::Data>::failure("nothing is chosen");
            }
            mRenamed = pObject->getId();
            mNewName = pObject->getName();
            mIsRenameNew = true;
            getEditor().show(*this);
            return core::Data();
        };
        commands.add({ .name = "object rename", .help = "Lets a new name be typed in the Hierarchy for what's chosen; \"object set Lamp name Lantern\" gives it one", .run = rename, .menu = "Edit/Rename", .shortcut = ImGuiKey_F2 });
        CORE_ASSERT(commands.find("object rename") != nullptr);
    }

    void HierarchyWindow::onDraw()
    {
        Editor& editor = getEditor();
        const bool isPlaying = editor.getPlayer().isPlaying();
        mHasGlobal = editor.findGlobalEdits() != nullptr || (!isPlaying && editor.getProject() != nullptr && !editor.getScene().isPrefab());
        drawBar();
        if (ImGui::BeginChild("##rows"))
        {
            reveal();
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { ImGui::GetStyle().ItemSpacing.x, 0.0f });
            if (mHasGlobal)
            {
                drawPart(true);
            }
            if (editor.getEdits().getWorld() != nullptr)
            {
                drawPart(false);
                drawRest();
            }
            ImGui::PopStyleVar();
            if (isPlaying && editor.getEdits().getWorld() == nullptr)
            {
                drawNothing();
            }
        }
        ImGui::EndChild();
        grantWish();
        CORE_ASSERT(mWish.command.empty());
    }

    bool HierarchyWindow::isGlobal(const GameObject& object) const
    {
        const Edits* pGlobal = getEditor().findGlobalEdits();
        CORE_ASSERT(!object.getId().isNone());
        return pGlobal != nullptr && pGlobal->getWorld() == &object.getWorld();
    }

    void HierarchyWindow::drawPart(bool isGlobal)
    {
        Edits* pEdits = isGlobal ? getEditor().findGlobalEdits() : &getEditor().getEdits();
        std::vector<Row>& rows = isGlobal ? mGlobalRows : mRows;
        CORE_ASSERT(isGlobal || pEdits->getWorld() != nullptr);
        rows.clear();
        if (mHasGlobal)
        {
            drawHeader(isGlobal);
        }
        if (pEdits == nullptr || (mHasGlobal && (isGlobal ? mIsGlobalClosed : mIsClosed)))
        {
            return;
        }
        findRows(*pEdits, rows);
        drawRows(*pEdits, rows);
        CORE_ASSERT(rows.size() <= pEdits->getWorld()->getCount());
    }

    void HierarchyWindow::drawHeader(bool isGlobal)
    {
        Editor& editor = getEditor();
        const bool isPlaying = editor.getPlayer().isPlaying();
        const OpenScene& scene = isGlobal ? editor.getGlobal() : editor.getScene();
        bool& isClosed = isGlobal ? mIsGlobalClosed : mIsClosed;
        const std::string name = isGlobal ? ICON_FA_GLOBE "  Global" : ICON_FA_MAP "  " + (isPlaying ? editor.getPlayer().getGame().getSceneName() : scene.getName());
        CORE_ASSERT(mHasGlobal);
        ImGui::PushID(isGlobal ? "##global" : "##scene");
        const ImVec2 at = ImGui::GetCursorScreenPos();
        const float width = ImGui::GetContentRegionAvail().x;
        ImGui::GetWindowDrawList()->AddRectFilled(at, { at.x + width, at.y + ImGui::GetFrameHeight() }, ImGui::GetColorU32(ImGuiCol_FrameBg));
        const ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding | ImGuiTreeNodeFlags_AllowOverlap;
        ImGui::SetNextItemOpen(!isClosed);
        ImGui::TreeNodeEx("##header", flags, "%s%s", name.c_str(), !isPlaying && !scene.isSaved() ? "*" : "");
        isClosed = ImGui::IsItemToggledOpen() ? !isClosed : isClosed;
        if (isGlobal)
        {
            ImGui::SetItemTooltip("What's there in every scene and goes on while they change, such as music, the score and menus.\nThings in a scene can point at what's here.");
        }
        if (ImGui::BeginDragDropTarget())
        {
            if (acceptDragged(ImGuiDragDropFlags_None))
            {
                mWish.moveTo = {};
                mWish.moveBefore = objects::World::AT_END;
                mWish.isGlobal = isGlobal;
            }
            ImGui::EndDragDropTarget();
        }
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawMenu(nullptr, isGlobal);
            ImGui::EndPopup();
        }
        if (isGlobal)
        {
            const float button = ImGui::GetFrameHeight();
            ImGui::SameLine(ImGui::GetCursorStartPos().x + width - button);
            if (ImGui::Button(ICON_FA_PLUS, { button, button }))
            {
                ImGui::OpenPopup("##add");
            }
            ImGui::SetItemTooltip("Add an object that's there in every scene");
            if (ImGui::BeginPopup("##add"))
            {
                drawAddMenu(objects::Id(), true);
                ImGui::EndPopup();
            }
        }
        ImGui::PopID();
        CORE_ASSERT(!name.empty());
    }

    void HierarchyWindow::drawNothing()
    {
        const Player& player = getEditor().getPlayer();
        const bool isStarting = player.getState() == Player::State::STARTING;
        CORE_ASSERT(player.isPlaying());
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("%s", isStarting ? "Starting..." : "This scene of the game isn't made of objects, so there's nothing to list.");
        ImGui::PopStyleColor();
    }

    void HierarchyWindow::drawBar()
    {
        OpenScene& scene = getEditor().getScene();
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        CORE_ASSERT(isPlaying || scene.isOpen() == (scene.getEdits().getWorld() != nullptr));
        ImGui::BeginDisabled(getEditor().getEdits().getWorld() == nullptr);
        if (ImGui::Button(ICON_FA_PLUS))
        {
            ImGui::OpenPopup("##add");
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Add an object");
        if (ImGui::BeginPopup("##add"))
        {
            drawAddMenu(objects::Id(), false);
            ImGui::EndPopup();
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search by name or component", &mSearch);
        if (isPlaying)
        {
            ImGui::TextColored(PLAYING_COLOR, "The game's own, until it stops");
        }
        else if (scene.isOpen() && scene.isPrefab())
        {
            drawPrefabBar();
        }
        else if (!scene.isOpen())
        {
            const bool hasProject = getEditor().getProject() != nullptr;
            ImGui::TextDisabled("%s", hasProject ? "There's no scene open" : "There's no project open");
            if (hasProject && ImGui::Button("New Scene..."))
            {
                getEditor().askName("New scene", "scene new");
            }
        }
    }

    void HierarchyWindow::reveal()
    {
        const Edits& edits = getEditor().getChosenEdits();
        if (edits.getChosen() == mShown)
        {
            return;
        }
        mShown = edits.getChosen();
        CORE_ASSERT(mShown.empty() || edits.getWorld() != nullptr);
        if (!mShown.empty())
        {
            (&edits == getEditor().findGlobalEdits() ? mIsGlobalClosed : mIsClosed) = false;
        }
        for (const objects::Id id : mShown)
        {
            const GameObject* pObject = edits.find(id);
            CORE_ASSERT(pObject != nullptr);
            pObject = pObject != nullptr ? pObject->getParent() : nullptr;
            // Bounded: by how many it's inside
            while (pObject != nullptr)
            {
                mClosed.erase(pObject->getId().value);
                pObject = pObject->getParent();
            }
        }
    }

    void HierarchyWindow::findRows(const Edits& edits, std::vector<Row>& rows) const
    {
        const GameObject* pHiding = nullptr; // The closed one that's being passed over
        for (GameObject* pObject : edits.getWorld()->list())
        {
            CORE_ASSERT(pObject != nullptr);
            if (edits.isShownFile(*pObject))
            {
                continue; // Until it's let go
            }
            if (!mSearch.empty())
            {
                const auto matches = [this](const std::unique_ptr<objects::Component>& pComponent) { return hasText(pComponent->getType(), mSearch); };
                if (hasText(pObject->getName(), mSearch) || std::any_of(pObject->getComponents().begin(), pObject->getComponents().end(), matches))
                {
                    rows.push_back({ pObject, 0 });
                }
                continue;
            }
            if (pHiding != nullptr && pHiding->holds(*pObject))
            {
                continue;
            }
            const auto parent = std::find_if(rows.rbegin(), rows.rend(), [pObject](const Row& row) { return row.pObject == pObject->getParent(); });
            rows.push_back({ pObject, pObject->getParent() != nullptr && parent != rows.rend() ? parent->depth + 1 : 0 });
            pHiding = mClosed.contains(pObject->getId().value) ? pObject : nullptr;
        }
        CORE_ASSERT(rows.size() <= edits.getWorld()->getCount());
    }

    void HierarchyWindow::drawRows(Edits& edits, const std::vector<Row>& rows)
    {
        CORE_ASSERT(edits.getWorld() != nullptr);
        ImGuiListClipper clipper;
        clipper.Begin((int)rows.size());
        // Bounded: by how many rows there are
        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            {
                drawRow(edits, rows[(std::size_t)i]);
            }
        }
        CORE_ASSERT(rows.size() <= edits.getWorld()->getCount());
    }

    void HierarchyWindow::drawRest()
    {
        const ImVec2 room = ImGui::GetContentRegionAvail();
        ImGui::InvisibleButton("##rest", { std::max(1.0f, room.x), std::max(ImGui::GetFrameHeight(), room.y) });
        if (ImGui::IsItemClicked())
        {
            getEditor().choose({});
        }
        if (ImGui::BeginDragDropTarget())
        {
            if (acceptDragged(ImGuiDragDropFlags_None))
            {
                mWish.moveTo = {};
                mWish.moveBefore = objects::World::AT_END;
            }
            ImGui::EndDragDropTarget();
        }
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawMenu(nullptr, false);
            ImGui::EndPopup();
        }
        CORE_ASSERT(getEditor().getEdits().getWorld() != nullptr);
    }

    void HierarchyWindow::drawRow(Edits& edits, const Row& row)
    {
        const GameObject& object = *row.pObject;
        CORE_ASSERT(row.depth >= 0);
        ImGui::PushID(objects::writeId(object.getId()).c_str());
        const float indent = (float)(row.depth + (mHasGlobal ? 1 : 0)) * ImGui::GetStyle().IndentSpacing * 0.7f;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
        if (mRenamed == object.getId())
        {
            drawName(edits, row);
            ImGui::PopID();
            return;
        }
        const bool isLeaf = object.getChildren().empty() || !mSearch.empty();
        const ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding |
                                         (isLeaf ? ImGuiTreeNodeFlags_Leaf : 0) | (edits.isChosen(object.getId()) ? ImGuiTreeNodeFlags_Selected : 0);
        const bool isClosed = mClosed.contains(object.getId().value);
        ImGui::SetNextItemOpen(!isClosed);
        const GameObject* pInstance = object.getWorld().findInstance(object);
        const ImVec4 usual = pInstance == nullptr ? ImGui::GetStyleColorVec4(ImGuiCol_Text) : pInstance->isPrefabMissing() ? WARNING_COLOR : PREFAB_COLOR;
        const float strength = object.isInUse() ? 1.0f : 0.5f;
        ImGui::PushStyleColor(ImGuiCol_Text, { usual.x * strength, usual.y * strength, usual.z * strength, usual.w });
        ImGui::TreeNodeEx("##row", flags, "%s  %s", getIcon(object), object.getName().c_str());
        ImGui::PopStyleColor();
        if (ImGui::IsItemToggledOpen())
        {
            isClosed ? (void)mClosed.erase(object.getId().value) : (void)mClosed.insert(object.getId().value);
        }
        else if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Left) && ImGui::GetDragDropPayload() == nullptr && ImGui::GetIO().MouseDragMaxDistanceSqr[0] < ImGui::GetIO().MouseDragThreshold * ImGui::GetIO().MouseDragThreshold)
        {
            clickRow(edits, object); // Once it's let go, so that several can be dragged at once
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            mWish.command = "view frame"; // It was chosen by the first click
        }
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && !edits.isChosen(object.getId()))
        {
            edits.choose({ object.getId() });
        }
        dragRow(edits, row);
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawMenu(&object, isGlobal(object));
            ImGui::EndPopup();
        }
        ImGui::PopID();
    }

    void HierarchyWindow::drawName(Edits& edits, const Row& row)
    {
        CORE_ASSERT(mRenamed == row.pObject->getId());
        const bool isFirst = std::exchange(mIsRenameNew, false);
        if (isFirst)
        {
            ImGui::SetKeyboardFocusHere();
            ImGui::SetScrollHereY();
        }
        ImGui::SetNextItemWidth(-1.0f);
        const bool isEntered = ImGui::InputText("##name", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        const bool isLeft = ImGui::IsKeyPressed(ImGuiKey_Escape);
        const bool isDone = isEntered || isLeft || (!isFirst && ImGui::IsItemDeactivated());
        if (isDone && !isLeft && !mNewName.empty() && mNewName != row.pObject->getName())
        {
            const Edits::Outcome outcome = edits.set({ mRenamed }, "name", core::Data(mNewName));
            CORE_ASSERT(outcome.isOk());
        }
        if (isDone)
        {
            mRenamed = {};
        }
    }

    void HierarchyWindow::clickRow(Edits& edits, const GameObject& object)
    {
        Edits::Ids ids = edits.getChosen();
        const objects::Id id = object.getId();
        CORE_ASSERT(!id.isNone());
        const std::vector<Row>& rows = isGlobal(object) ? mGlobalRows : mRows;
        const auto find = [&rows](objects::Id wanted) { return std::find_if(rows.begin(), rows.end(), [wanted](const Row& row) { return row.pObject->getId() == wanted; }); };
        if (ImGui::GetIO().KeyShift && find(mFrom) != rows.end()) // It can be in the other part
        {
            const std::ptrdiff_t from = find(mFrom) - rows.begin();
            const std::ptrdiff_t to = find(id) - rows.begin();
            const std::size_t last = std::min((std::size_t)std::max(from, to) + 1, rows.size());
            ids.clear();
            for (std::size_t i = (std::size_t)std::min(from, to); i < last; i++)
            {
                ids.push_back(rows[i].pObject->getId());
            }
            CORE_ASSERT(!ids.empty());
        }
        else if (ImGui::GetIO().KeyCtrl)
        {
            edits.isChosen(id) ? (void)std::erase(ids, id) : ids.push_back(id);
            mFrom = id;
        }
        else
        {
            ids = { id };
            mFrom = id;
        }
        edits.choose(ids);
        mShown = edits.getChosen(); // It can be seen already
        CORE_ASSERT(edits.getWorld() != nullptr);
    }

    void HierarchyWindow::dragRow(Edits& edits, const Row& row)
    {
        const GameObject& object = *row.pObject;
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (ImGui::BeginDragDropSource())
        {
            if (!edits.isChosen(object.getId()))
            {
                edits.choose({ object.getId() });
            }
            const std::uint64_t id = object.getId().value;
            ImGui::SetDragDropPayload(OBJECT_PAYLOAD, &id, sizeof(id));
            const std::size_t count = edits.getChosen().size();
            ImGui::TextUnformatted(count == 1 ? object.getName().c_str() : (std::to_string(count) + " objects").c_str());
            ImGui::EndDragDropSource();
        }
        if (!mSearch.empty() || !ImGui::BeginDragDropTarget()) // What's found isn't in any order
        {
            return;
        }
        const ImVec2 low = ImGui::GetItemRectMin();
        const ImVec2 high = ImGui::GetItemRectMax();
        const float part = (ImGui::GetIO().MousePos.y - low.y) / std::max(1.0f, high.y - low.y);
        const bool isBefore = part < 0.25f;
        const bool isAfter = part > 0.75f && (object.getChildren().empty() || mClosed.contains(object.getId().value));
        if (isBefore || isAfter)
        {
            const float y = isBefore ? low.y : high.y;
            ImGui::GetWindowDrawList()->AddLine({ low.x, y }, { high.x, y }, ImGui::GetColorU32(ImGuiCol_DragDropTarget), 2.0f);
        }
        const ImGuiDragDropFlags flags = isBefore || isAfter ? ImGuiDragDropFlags_AcceptNoDrawDefaultRect : ImGuiDragDropFlags_None;
        if (acceptDragged(flags))
        {
            const std::size_t place = edits.getWorld()->findPlace(object);
            const bool isBeside = isBefore || isAfter;
            const GameObject* pParent = object.getParent();
            mWish.moveTo = !isBeside ? object.getId() : pParent != nullptr ? pParent->getId() : objects::Id();
            mWish.moveBefore = isBefore ? place : isAfter ? place + 1 : objects::World::AT_END;
            mWish.isGlobal = isGlobal(object);
        }
        ImGui::EndDragDropTarget();
    }

    bool HierarchyWindow::acceptDragged(ImGuiDragDropFlags flags)
    {
        CORE_ASSERT(!mWish.isMoving);
        CORE_ASSERT(mWish.files.empty());
        if (ImGui::AcceptDragDropPayload(OBJECT_PAYLOAD, flags) != nullptr)
        {
            mWish.isMoving = true;
        }
        else if (const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD, flags))
        {
            mWish.files = readDraggedAssets(*pPayload);
        }
        return mWish.isMoving || !mWish.files.empty();
    }

    void HierarchyWindow::drawPrefabBar()
    {
        const OpenScene& scene = getEditor().getScene();
        CORE_ASSERT(scene.isPrefab());
        CORE_ASSERT(scene.isOpen());
        const std::string& last = scene.getLastScene();
        const std::string back = ICON_FA_ARROW_LEFT "  " + std::filesystem::path(last).stem().string();
        ImGui::BeginDisabled(last.empty());
        if (ImGui::Button((back + "###back").c_str()))
        {
            mWish.command = "prefab close";
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Go back to the scene");
        ImGui::SameLine();
        ImGui::TextColored(PREFAB_COLOR, "%s", scene.getName().c_str());
    }

    void HierarchyWindow::drawPrefabMenu(const GameObject& object)
    {
        const GameObject* pInstance = object.getWorld().findInstance(object);
        CORE_ASSERT(mWish.command.empty());
        const bool isStill = !getEditor().getPlayer().isPlaying(); // As prefabs are files
        if (pInstance == nullptr)
        {
            if (ImGui::MenuItem("Make a prefab", nullptr, false, isStill))
            {
                mWish.command = "prefab make";
            }
            return;
        }
        if (!ImGui::BeginMenu("Prefab"))
        {
            return;
        }
        constexpr std::array<std::array<const char*, 2>, 4> ITEMS = { { { "Open", "prefab open" }, { "Put changes in the prefab", "prefab apply" }, { "Revert to the prefab", "prefab revert" }, { "Unpack", "prefab unpack" } } };
        for (const std::array<const char*, 2>& item : ITEMS)
        {
            if (ImGui::MenuItem(item[0], nullptr, false, isStill))
            {
                mWish.command = item[1];
            }
        }
        if (ImGui::MenuItem("Show in the Project window"))
        {
            mWish.command = "asset show";
            mWish.given.set("path", pInstance->getPrefab());
        }
        ImGui::EndMenu();
        CORE_ASSERT(!pInstance->getPrefab().empty());
    }

    void HierarchyWindow::drawMenu(const GameObject* pObject, bool isGlobal)
    {
        CORE_ASSERT(mWish.command.empty());
        if (ImGui::BeginMenu(pObject != nullptr ? "Add inside" : "Add"))
        {
            drawAddMenu(pObject != nullptr ? pObject->getId() : objects::Id(), isGlobal);
            ImGui::EndMenu();
        }
        if (pObject == nullptr)
        {
            return;
        }
        ImGui::Separator();
        constexpr std::array<std::array<const char*, 3>, 3> ITEMS = { { { "Rename", "F2", "object rename" }, { "Duplicate", "Ctrl+D", "object copy" }, { "Delete", "Delete", "object delete" } } };
        for (const std::array<const char*, 3>& item : ITEMS)
        {
            if (ImGui::MenuItem(item[0], item[1]))
            {
                mWish.command = item[2];
            }
        }
        drawPrefabMenu(*pObject);
        if (ImGui::MenuItem("Picture from every side"))
        {
            mWish.command = "capture object";
        }
        ImGui::SetItemTooltip("Twelve on one sheet, in .editor/captures");
        ImGui::Separator();
        if (ImGui::MenuItem(pObject->isActive() ? "Turn off" : "Turn on"))
        {
            const Edits::Outcome outcome = getEditor().getChosenEdits().set(getEditor().getChosenEdits().getChosen(), "active", core::Data(!pObject->isActive()));
            CORE_ASSERT(outcome.isOk());
        }
    }

    void HierarchyWindow::drawAddMenu(objects::Id inside, bool isGlobal)
    {
        const auto drawKind = [this, inside, isGlobal](std::size_t i)
        {
            if (ImGui::MenuItem(KINDS[i].pName))
            {
                mWish.adds = (int)i;
                mWish.inside = inside;
                mWish.isGlobal = isGlobal;
            }
        };
        for (std::size_t i = 0; i < FIRST_UI; i++)
        {
            drawKind(i);
        }
        if (ImGui::BeginMenu("UI"))
        {
            for (std::size_t i = FIRST_UI; i < KINDS.size(); i++)
            {
                drawKind(i);
            }
            ImGui::EndMenu();
        }
        CORE_ASSERT(mWish.adds < (int)KINDS.size());
        CORE_ASSERT(mWish.command.empty());
    }

    void HierarchyWindow::grantWish()
    {
        const Wish wish = std::exchange(mWish, Wish());
        if (wish.isMoving)
        {
            const Edits::Outcome outcome = getEditor().moveObjects(getEditor().getChosenEdits().getChosen(), wish.isGlobal, wish.moveTo, wish.moveBefore);
            if (!outcome.isOk())
            {
                engine::logWarning("EDITOR: %s", outcome.getError().c_str());
            }
            mClosed.erase(wish.moveTo.value);
        }
        else if (!wish.files.empty() || wish.adds >= 0)
        {
            addWished(wish);
            mClosed.erase(wish.moveTo.value);
        }
        else if (!wish.command.empty())
        {
            getEditor().use(wish.command, wish.given);
        }
        CORE_ASSERT(mWish.command.empty());
        CORE_ASSERT(mWish.adds < 0);
    }

    objects::Id HierarchyWindow::findCanvas(Edits& edits, objects::Id inside)
    {
        const GameObject* pInside = edits.find(inside);
        // Bounded: each is further out
        for (const GameObject* pObject = pInside; pObject != nullptr; pObject = pObject->getParent())
        {
            if (pObject->find("Canvas") != nullptr)
            {
                return inside;
            }
        }
        for (const GameObject* pObject : edits.getWorld()->list())
        {
            if (pInside == nullptr && pObject->find("Canvas") != nullptr)
            {
                return pObject->getId();
            }
        }
        const GameObject* pAdded = edits.add({ .name = "Canvas", .parent = inside, .components = { "Canvas" } });
        return CORE_ASSERT(pAdded != nullptr) ? pAdded->getId() : inside;
    }

    void HierarchyWindow::addWished(const Wish& wish)
    {
        const core::Result<Edits*> opened = getEditor().openEdits(wish.isGlobal);
        if (!opened.isOk())
        {
            engine::logWarning("EDITOR: %s", opened.getError().c_str());
            return;
        }
        Edits& edits = *opened.getValue();
        for (const std::string& path : wish.files)
        {
            const core::Result<objects::Id> added = edits.addFile(path, wish.moveTo, wish.moveBefore);
            if (!added.isOk())
            {
                engine::logWarning("EDITOR: %s", added.getError().c_str());
            }
        }
        if (wish.adds < 0)
        {
            return;
        }
        const Kind& kind = KINDS[(std::size_t)wish.adds];
        Edits::Start start = { .name = wish.adds == 0 ? "Object" : kind.pName, .parent = wish.inside };
        if (kind.pComponent != nullptr)
        {
            start.components.emplace_back(kind.pComponent);
        }
        if (kind.pValue != nullptr)
        {
            start.values.set(kind.pValue, kind.pTo);
        }
        if (kind.pStyle != nullptr)
        {
            start.values.set("style", kind.pStyle);
        }
        const bool isElement = (std::size_t)wish.adds >= FIRST_ELEMENT && (std::size_t)wish.adds <= LAST_ELEMENT;
        if (isElement)
        {
            start.parent = findCanvas(edits, wish.inside);
        }
        const SceneWindow* pScene = static_cast<const SceneWindow*>(getEditor().find("Scene"));
        const bool isSomewhere = !wish.isGlobal && wish.inside.isNone() && (std::size_t)wish.adds < FIRST_UI;
        if (isSomewhere && CORE_ASSERT(pScene != nullptr)) // What's Global isn't anywhere in the scene
        {
            start.ground = pScene->findGround();
        }
        const GameObject* pAdded = edits.add(start);
        CORE_ASSERT(pAdded != nullptr);
    }
}
