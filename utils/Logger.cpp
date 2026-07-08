#include "Logger.h"
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace hs {

static std::shared_ptr<spdlog::logger> g_logger;

void Log::init(const std::string& logFilePath) {
    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
    sinks.push_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(logFilePath, true));
    g_logger = std::make_shared<spdlog::logger>("highh", sinks.begin(), sinks.end());
    g_logger->set_level(spdlog::level::info);
    g_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
    spdlog::register_logger(g_logger);
}

std::shared_ptr<spdlog::logger>& Log::logger() {
    if (!g_logger) init();
    return g_logger;
}

} // namespace hs
