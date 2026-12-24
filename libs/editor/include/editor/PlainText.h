#pragma once

#include <string>

#include <core/Data.h>

namespace editor
{
    // A command's answer for people to read: a list of groups as a table, a group as a line for each value
    std::string writePlainly(const core::Data& data);
}
