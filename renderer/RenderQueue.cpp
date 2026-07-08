#include "RenderQueue.h"
#include "Logger.h"

namespace hs {

RenderQueue::RenderQueue() {
    m_worker = std::thread(&RenderQueue::workerLoop, this);
}

RenderQueue::~RenderQueue() {
    m_running = false;
    if (m_worker.joinable()) m_worker.join();
}

size_t RenderQueue::enqueue(RenderJob job) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_jobs.push_back(std::move(job));
    return m_jobs.size() - 1;
}

void RenderQueue::workerLoop() {
    while (m_running) {
        RenderJob* next = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            for (auto& job : m_jobs) {
                if (job.status == RenderJobStatus::Queued) { next = &job; break; }
            }
        }
        if (!next) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue;
        }

        next->status = RenderJobStatus::Rendering;
        auto result = m_engine.render(*next->timeline, next->settings,
            [next](double p) { next->progress = p; });

        if (result.isOk()) {
            next->status = RenderJobStatus::Complete;
        } else {
            next->status = RenderJobStatus::Failed;
            next->errorMessage = result.error();
            Log::error("Render job failed: {}", next->errorMessage);
        }
    }
}

} // namespace hs
