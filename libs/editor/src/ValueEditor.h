#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <objects/Property.h>

namespace objects
{
    class World;
}

namespace editor
{
    // What objects are dragged as, from the Hierarchy to anything that wants one. It holds the Id of one of those chosen.
    constexpr const char* OBJECT_PAYLOAD = "OBJECT";

    // Draws what a value is changed with, whatever kind it is
    class ValueEditor
    {
    public:
        // The paths of files with one of those endings, for values that are one
        using FileFinder = std::function<std::vector<std::string>(std::string_view endings)>;

        explicit ValueEditor(FileFinder findFiles);

        struct Answer
        {
            std::optional<core::Data> value{}; // What it was changed to
            int axis = -1; // Which part of a vector that's for, or -1 for all of it
            bool isLetGo = false; // Whether that's the end of dragging or typing it
        };
        // As wide as there's room for
        Answer draw(const objects::Property& property, const objects::World& world);

    private:
        Answer drawOne(const objects::Property& property, const core::Data& now, const objects::World& world);
        Answer drawList(const objects::Property& property, const core::Data& now, const objects::World& world);
        static Answer drawNumber(const objects::Property& property, const core::Data& now);
        static Answer drawVector(const objects::Property& property, const core::Data& now);
        static Answer drawChoice(const objects::Property& property, const core::Data& now);
        static Answer drawColor(const core::Data& now);
        Answer drawText(const core::Data& now);
        Answer drawFile(const objects::Property& property, const core::Data& now);
        // Text with a button beside it to choose one of these instead
        Answer drawChoosable(const core::Data& now, const char* pIcon, const std::function<std::vector<std::string>()>& list);
        Answer drawReference(const objects::Property& property, const core::Data& now, const objects::World& world);
        // The objects or files to choose from, in a popup. An empty text is for none of them.
        std::optional<std::string> drawChooser(const std::vector<std::pair<std::string, std::string>>& options, std::string_view none);

        FileFinder mFindFiles;
        std::vector<std::pair<std::string, std::string>> mOptions; // What's shown, and what it stands for
        std::string mSearch;
        std::string mTyped; // So far, in the text box that's in use
        unsigned int mTypedIn = 0; // By ImGui's number for it
    };
}
