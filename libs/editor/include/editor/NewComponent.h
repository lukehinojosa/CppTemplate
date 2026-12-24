#pragma once

#include <string>

#include <core/Result.h>

#include "Projects.h"

namespace editor
{
    // Whether it can be the name of a component's class, such as Spinner
    [[nodiscard]] bool isComponentName(const std::string& name);

    // Writes the file of a new component that does nothing yet, and adds it to what the project's CMakeLists.txt builds.
    // Gives its path in the project.
    [[nodiscard]] core::Result<std::string> writeComponent(const Project& project, const std::string& name);
}
