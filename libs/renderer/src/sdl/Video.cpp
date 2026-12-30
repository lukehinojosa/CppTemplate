#include "renderer/Video.h"

#include <core/Assert.h>

// SDL can't make video, so nothing asks for the rest of these
namespace renderer
{
    void setVideoWanted(bool)
    {
    }

    bool hasVideo()
    {
        return false;
    }

    unsigned int makeVideo(const VideoShape&)
    {
        return 0;
    }

    void freeVideo(unsigned int video)
    {
        CORE_ASSERT(video == 0);
    }

    bool addPicture(unsigned int video, unsigned int, bool)
    {
        CORE_ASSERT(video == 0);
        return false;
    }

    bool takePiece(unsigned int video, VideoPiece&)
    {
        CORE_ASSERT(video == 0);
        return false;
    }
}
