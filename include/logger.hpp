#pragma once
#include <chrono>        // timekeeping
#include <format>        // output formatting
#include <functional>    // callback function
#include <iostream>      // cerr, cout
#include <string>        // string
#include <unordered_map> // unordered_map
#include <utility>       // to_underlying

namespace razh::common {

#define LOGGER_SHORT_LEVEL_NAME

/// Gracefully stolen from https://github.com/dawn-winery/dwhbll
class Logger {
  using time_point =
      std::chrono::time_point<std::chrono::high_resolution_clock>;
  using output_function = std::function<void(const std::string &, int)>;

public:
  enum class Level : uint8_t {
    TRACE,
    DEBUG,
    INFO,
    WARN,
    ERROR,
    // CRITICAL and FATAL are synonyms
    CRITICAL,
    // CRITICAL and FATAL are synonyms
    FATAL,
    NONE
  };

  explicit Logger(std::string &&name,
                  output_function output = Logger::defaultOutput) {
    _name = std::move(name);
    _startTime = std::chrono::high_resolution_clock::now();
    _output = output;
  }
  explicit Logger(const std::string &name,
                  output_function output = Logger::defaultOutput) {
    _name = name;
    _output = output;
    _startTime = std::chrono::high_resolution_clock::now();
  }

  Logger clone(std::string &&name) const {
    Logger clonedLogger{std::move(name)};
    clonedLogger._errLevel = _errLevel;
    clonedLogger._level = _level;
    return clonedLogger;
  }

  void log(const std::string &msg, const Level level) {
    if (level < _level)
      return;
    auto timeDiff = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::high_resolution_clock::now() - _startTime)
                        .count();
    std::string outputMsg = std::vformat(
        "[{}][{}][{:c}]: {}",
        std::make_format_args(timeDiff, _name, levelsToString.at(level), msg));
    _output(outputMsg, std::to_underlying(level));
  }

  template <typename... Args>
  void fatal(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::FATAL);
    log(msg, Level::FATAL);
  }

  template <typename... Args>
  void critical(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::CRITICAL);
    log(msg, Level::CRITICAL);
  }

  template <typename... Args>
  void error(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::ERROR);
    log(msg, Level::ERROR);
  }
  template <typename... Args>
  void warn(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::WARN);
    log(msg, Level::WARN);
  }
  template <typename... Args>
  void info(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::INFO);
    log(msg, Level::INFO);
  }

  template <typename... Args>
  void debug(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::DEBUG);
    log(msg, Level::DEBUG);
  }

  template <typename... Args>
  void trace(const std::string &msg, Args &&...args) {
    if (sizeof...(Args) > 0)
      return log(std::vformat(msg, std::make_format_args(args...)),
                 Level::TRACE);
    log(msg, Level::TRACE);
  }

  static void defaultOutput(const std::string &msg, const int level) {
    if (level > std::to_underlying(Level::WARN)) {
      std::cerr << msg << std::endl;
      return;
    }
    std::cout << msg << std::endl;
  }

private:
  Level _level = Level::INFO;
  Level _errLevel = Level::ERROR;
  time_point _startTime;
  std::string _name;
  output_function _output;

#ifndef LOGGER_SHORT_LEVEL_NAME
  const std::unordered_map<Level, std::string> levelsToString = {
      {Level::TRACE, "TRACE"}, {Level::DEBUG, "DEBUG"},
      {Level::INFO, "INFO "},  {Level::WARN, "WARN "},
      {Level::ERROR, "ERROR"}, {Level::CRITICAL, "CRIT "},
      {Level::FATAL, "FATAL"}, {Level::NONE, "NONE "},
  };
#else
  const std::unordered_map<Level, unsigned char> levelsToString = {
      {Level::TRACE, 'T'}, {Level::DEBUG, 'D'}, {Level::INFO, 'I'},
      {Level::WARN, 'W'},  {Level::ERROR, 'E'}, {Level::CRITICAL, 'C'},
      {Level::FATAL, 'F'}, {Level::NONE, 'N'},
  };
#endif
};

} // namespace razh::common