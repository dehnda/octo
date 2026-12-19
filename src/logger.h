#pragma once

#include <format>
#include <memory>
#include <string>
#include <utility>

namespace octo {

enum class LogLevel { Debug, Info, Warning, Error };

class LogSink {
public:
  virtual ~LogSink() = delete;
  virtual auto write(LogLevel level, std::string_view message) -> void = 0;
};

class TerminalSink final : public LogSink {
  auto write(LogLevel level, std::string_view message) -> void override {
    std::cout << "[" << std::to_string(level) << "]: " << message << std::endl;
  }
};

class Logger {
public:
  explicit Logger(std::unique_ptr<LogSink> sink) : _sink(std::move(sink)) {}

  auto write(LogLevel level, std::string_view message) -> void;

  template <typename... Args>
  auto info(std::format_string<Args...> fmt, Args &&...args) {
    write(LogLevel::Info, std::format(fmt, std::forward<Args>(args)...));
  }

private:
  std::unique_ptr<LogSink> _sink;
  LogLevel _minLogLevel = LogLevel::Info;
};

} // namespace octo
