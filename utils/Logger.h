#pragma once
#include <spdlog/spdlog.h>
#include <memory>

namespace hs {

// Central logging facility used by every module.
// Usage: hs::Log::info("Imported {} clips", count);
class Log {
public:
    static void init(const std::string& logFilePath = "highh-studio.log");
    static std::shared_ptr<spdlog::logger>& logger();

    template <typename... Args>
    static void trace(fmt::format_string<Args...> fmt, Args&&... args) {
        logger()->trace(fmt, std::forward<Args>(args)...);
    }
    template <typename... Args>
    static void info(fmt::format_string<Args...> fmt, Args&&... args) {
        logger()->info(fmt, std::forward<Args>(args)...);
    }
    template <typename... Args>
    static void warn(fmt::format_string<Args...> fmt, Args&&... args) {
        logger()->warn(fmt, std::forward<Args>(args)...);
    }
    template <typename... Args>
    static void error(fmt::format_string<Args...> fmt, Args&&... args) {
        logger()->error(fmt, std::forward<Args>(args)...);
    }
};

} // namespace hs
