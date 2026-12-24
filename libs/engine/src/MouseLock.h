#pragma once

namespace engine
{
    // Lets go of a mouse the game has locked, without the game knowing, until it's told not to
    void keepMouseFree(bool isKeptFree);
}
