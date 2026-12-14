#include "threadPool.h"

#include "core/Assert.h"
#include "core/Platform.h"

using namespace cyclone;

ThreadPool::ThreadPool(int threadCount)
{
    if (threadCount <= 0)
    {
        // hardware_concurrency() can return 0 if it doesn't know
        threadCount = (int)std::thread::hardware_concurrency();
        if (threadCount <= 0)
        {
            threadCount = 1;
        }
    }

    if (!core::HAS_THREADS)
    {
        threadCount = 1; // run() does every job inline
    }
    CORE_ASSERT(threadCount > 0);
    CORE_ASSERT(m_workers.empty());

    // The thread calling run() is one of them, so start one fewer
    for (int i = 1; i < threadCount; i++)
    {
        m_workers.emplace_back(&ThreadPool::workerLoop, this);
    }
}

ThreadPool::~ThreadPool()
{
    CORE_ASSERT(m_busyWorkers == 0);
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_stopping = true;
    }
    m_wake.notify_all();
    for (std::thread& worker : m_workers)
    {
        worker.join();
    }
}

void ThreadPool::run(int jobCount, const std::function<void(int)>& job)
{
    if (!CORE_ASSERT(job != nullptr))
    {
        return;
    }
    if (jobCount <= 0)
    {
        return;
    }

    // Waking threads costs more than a single job is worth splitting
    if (m_workers.empty() || jobCount == 1)
    {
        for (int i = 0; i < jobCount; i++)
        {
            job(i);
        }
        return;
    }

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_job = &job;
        m_jobCount = jobCount;
        m_nextJob = 0;
        m_busyWorkers = (int)m_workers.size();
        m_generation++;
    }
    m_wake.notify_all();

    // Help out instead of waiting idle
    doJobs();

    // Every worker has to check in, even ones that found no jobs left, so
    // none of them is still looking at this run when the next one starts
    std::unique_lock<std::mutex> lock(m_mutex);
    m_done.wait(lock, [this] { return m_busyWorkers == 0; });
    CORE_ASSERT(m_nextJob >= m_jobCount);
    m_job = nullptr;
}

void ThreadPool::workerLoop()
{
    uint64_t seenGeneration = 0;
    // Bounded: until the pool is destroyed
    while (waitForRun(seenGeneration))
    {
        doJobs();

        std::lock_guard<std::mutex> lock(m_mutex);
        CORE_ASSERT(m_busyWorkers > 0);
        m_busyWorkers--;
        if (m_busyWorkers == 0)
        {
            m_done.notify_one();
        }
    }
}

bool ThreadPool::waitForRun(uint64_t& seenGeneration)
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_wake.wait(lock, [this, &seenGeneration] { return m_stopping || m_generation != seenGeneration; });
    CORE_ASSERT(m_stopping || m_job != nullptr);
    seenGeneration = m_generation;
    return !m_stopping;
}

void ThreadPool::doJobs()
{
    if (!CORE_ASSERT(m_job != nullptr))
    {
        return;
    }
    const std::function<void(int)>& job = *m_job;
    // Each thread grabs the next untaken job, so a thread that gets quick
    // jobs ends up doing more of them
    for (int i = m_nextJob.fetch_add(1); i < m_jobCount; i = m_nextJob.fetch_add(1))
    {
        job(i);
    }
}
