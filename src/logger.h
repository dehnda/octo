#pragma once

#include <format>
#include <iostream>
#include <memory>
#include <utility>

namespace octo {

enum class LogLevel { Debug, Info, Warning, Error };

inline auto to_string(LogLevel level) -> std::string_view {
  switch (level) {
  case LogLevel::Debug:
    return "Debug";
    break;
  case octo::LogLevel::Info:
    return "Info";
    break;
  case LogLevel::Warning:
    return "Warning";
    break;
  case LogLevel::Error:
    return "Error";
    break;
  default:
    return "UNKNOWN";
  }
}

class LogSink {
public:
  virtual ~LogSink() = default;
  virtual auto write(LogLevel level, std::string_view message) -> void = 0;
};

class TerminalSink final : public LogSink {
  auto write(LogLevel level, std::string_view message) -> void override {
    std::cout << "[" << to_string(level) << "]: " << message << std::endl;
  }
};

class Logger {
public:
  explicit Logger(std::unique_ptr<LogSink> sink) : _sink(std::move(sink)) {}

  auto write(LogLevel level, std::string_view message) -> void {
    if (level < _minLogLevel) {
      return;
    }
    _sink->write(level, message);
  }

  template <typename... Args>
  auto debug(std::format_string<Args...> fmt, Args &&...args) {
    write(LogLevel::Debug, std::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  auto info(std::format_string<Args...> fmt, Args &&...args) {
    write(LogLevel::Info, std::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  auto warning(std::format_string<Args...> fmt, Args &&...args) {
    write(LogLevel::Warning, std::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  auto error(std::format_string<Args...> fmt, Args &&...args) {
    write(LogLevel::Error, std::format(fmt, std::forward<Args>(args)...));
  }

private:
  std::unique_ptr<LogSink> _sink;
  LogLevel _minLogLevel = LogLevel::Info;
};

} // namespace octo
