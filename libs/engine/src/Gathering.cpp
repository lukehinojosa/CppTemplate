#include "Gathering.h"

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        Gathering*& current()
        {
            static Gathering* pCurrent = nullptr;
            return pCurrent;
        }
    }

    Gathering* Gathering::getCurrent()
    {
        return current();
    }

    void Gathering::start()
    {
        CORE_ASSERT(current() == nullptr);
        current() = this;
    }

    void Gathering::stop()
    {
        CORE_ASSERT(current() == this);
        current() = nullptr;
    }
}
