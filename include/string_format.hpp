#pragma once
#include <format>
#include <string>

namespace razh::common {

/// @brief format string
/// @param fmt the format string
/// @param args the variables or value to insert into format string
/// @return the formatted string
template <typename... Args>
  requires(sizeof...(Args) > 0)
inline std::string strfmt(const std::string &fmt, Args &&...args) {
  return std::vformat(fmt, std::make_format_args(args...));
}

/// @brief format string
/// @param fmt the format string
/// @param args the variables or value to insert into format string
/// @return the formatted string
template <typename... Args>
  requires(sizeof...(Args) > 0)
inline std::string strfmt(const char *fmt, Args &&...args) {
  return std::vformat(std::string(fmt), std::make_format_args(args...));
}

} // namespace razh::common