#include "ProgramJob.h"

#include <core/Assert.h>

namespace engine
{
    std::shared_ptr<void> makeJob(unsigned long)
    {
        return nullptr;
    }

    void endJob(void* pJob)
    {
        CORE_ASSERT(pJob == nullptr);
    }
}
