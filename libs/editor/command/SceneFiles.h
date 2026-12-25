#pragma once

#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

// Merges two versions of a scene file into the second, given the one both started with, that one, the other, and then the
// file's path and what the versions are called if they're known. Gives what the program should return: 0 when it's all
// merged, 1 when there's something to settle, and 2 when a file can't be read, which leaves everything as it was.
int mergeSceneFiles(const std::vector<std::string>& given);

// What changed in a scene file since the last commit, or since another commit or file. Without a path it's every scene that has.
core::Result<core::Data> compareSceneFiles(const std::vector<std::string>& given);
