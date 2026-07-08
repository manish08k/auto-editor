#pragma once
#include "RenderEngine.h"
#include <deque>
#include <thread>
#include <mutex>
#include <atomic>

namespace hs {

enum class RenderJobStatus { Queued, Rendering, Complete, Failed };

struct RenderJob {
    Timeline* timeline; // non-owning; timeline must outlive the job
    RenderSettings settings;
    RenderJobStatus status = RenderJobStatus::Queued;
    double progress = 0.0;
    std::string errorMessage;
};

// Background render queue (spec: "Render Queue", "Background Rendering").
// Runs one job at a time on a worker thread so the UI stays responsive.
class RenderQueue {
public:
    RenderQueue();
    ~RenderQueue();

    size_t enqueue(RenderJob job);
    const std::deque<RenderJob>& jobs() const { return m_jobs; }

private:
    void workerLoop();

    std::deque<RenderJob> m_jobs;
    std::mutex m_mutex;
    std::atomic<bool> m_running{true};
    std::thread m_worker;
    RenderEngine m_engine;
};

} // namespace hs
