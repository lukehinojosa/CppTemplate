#include "ProgramJob.h"

#include <core/Assert.h>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace engine
{
    std::shared_ptr<void> makeJob(unsigned long process)
    {
        CORE_ASSERT(process != 0);
        const HANDLE program = OpenProcess(PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, process);
        const HANDLE job = program != nullptr ? CreateJobObjectA(nullptr, nullptr) : nullptr;
        const bool isIn = job != nullptr && AssignProcessToJobObject(job, program) != FALSE;
        if (program != nullptr)
        {
            CloseHandle(program);
        }
        if (job != nullptr && !isIn)
        {
            CloseHandle(job);
        }
        return isIn ? std::shared_ptr<void>(job, [](void* pJob) { CloseHandle(pJob); }) : nullptr;
    }

    void endJob(void* pJob)
    {
        if (pJob != nullptr && TerminateJobObject(pJob, 1) == FALSE)
        {
            CORE_ASSERT(false);
        }
    }
}
