#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include <core/Data.h>

namespace objects
{
    // What everything in a scene file is called, for telling people about it by more than its Id. That takes the prefabs it
    // has objects from as well.
    class SceneNames
    {
    public:
        // Gives what's in a file such as "assets/post.prefab", or nothing
        using ReadFile = std::function<core::Data(const std::string& path)>;

        struct Known
        {
            std::string id;
            std::string name; // An object's
            std::string type{}; // A component's
            std::string above{}; // The object it's on, or that it's inside
            std::string entry{}; // The object of the file that it came with, which is another for what's in a prefab
        };

        SceneNames(const core::Data& scene, const ReadFile& read);

        // Null when there's nothing by that Id
        const Known* find(const std::string& id) const;
        // Such as "Pads/Post1" for an object, or for the one a component is on
        std::string getPath(const std::string& id) const;
        // The same, with the component as well: "Pads/Post1 Light"
        std::string describe(const std::string& id) const;

    private:
        std::unordered_map<std::string, Known> mKnown;
    };
}
