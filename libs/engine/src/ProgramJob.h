#pragma once

#include <memory>

namespace engine
{
    // Keeps a program together with whatever it starts, so all of them can be ended at once. Null where that can't be done.
    std::shared_ptr<void> makeJob(unsigned long process);
    void endJob(void* pJob);
}
