#pragma once
#include <expected>
#include <string>

namespace razh::common {
struct Error {
  int code;
  std::string message;
  constexpr Error() : code(1), message("Some error happened") {}
  constexpr Error(int code, const std::string &msg)
      : code(code), message(msg) {}
  constexpr Error(int code, std::string &&msg)
      : code(code), message(std::move(msg)) {}
  constexpr Error(const Error &err) = default;
  constexpr Error(Error &err) = default;
  constexpr Error(Error &&err) = default;
  [[nodiscard]] std::string str() const {
    return message + ": " + std::to_string(code);
  }
};

template <typename T> using Expect = std::expected<T, Error>;

} // namespace razh::common