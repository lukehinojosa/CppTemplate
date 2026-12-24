#pragma once

#include <string>

#include <core/Data.h>

enum class RebuildOutcome
{
    BUILT,
    FAILED, // The old editor is still there
    GONE // It isn't
};

// Builds the editor, once it has closed, and a project if there's one, writing what the compiler says here. When it fails
// that's kept for the editor to show. It's given what the build says about where everything is.
RebuildOutcome rebuild(const core::Data& workplace, const std::string& project);

// So that a terminal of its own stays open long enough to be read
void waitForEnter();
