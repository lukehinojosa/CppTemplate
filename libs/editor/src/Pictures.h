#pragma once

#include <span>
#include <string>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/Texture.h>

namespace editor
{
    // The .png file a picture is to go in, or nothing when it's another kind
    std::string findPicturePath(const std::string& wanted);

    // Shrinks one to at most so many pixels across or down, unless that's 0, and writes it. Says how large it is. It takes most
    // of a second for a large one, so do it in the background.
    core::Result<core::Data> savePicture(engine::Image& picture, const std::string& path, int largest);

    // A picture with a line of text over it
    struct SheetPart
    {
        engine::Image picture;
        engine::Image label; // As wide
    };
    // Puts parts that are all the same size beside each other, so many in a row
    engine::Image makeSheet(std::span<const SheetPart> parts, int across);
}
