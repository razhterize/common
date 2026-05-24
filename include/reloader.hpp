#pragma once
#ifdef _DEBUG
#include "logger.hpp"
#include "utils.hpp"

#include <chrono>
#include <dlfcn.h>
#include <memory>

#if (__unix__)
#define LIB_POSTFIX "so"
#endif

#if (__APPLE__)
#define LIB_POSTFIX "dylib"
#endif

#if (__WIN32__)
#define LIB_POSTFIX "dll"
#endif

#ifndef LIB_POSTFIX
#error "Unsupported dynamic library extension"
#endif

namespace razh::common {

class LibHandler {

public:
  explicit LibHandler(std::string name) {
    _name = std::move(name);
    _log = std::make_unique<Logger>(std::move(rootLogger->clone("LibHandler")));
    const auto libPath =
        utils::strfmt("{}/{}.{}", utils::libDir.string(), _name, LIB_POSTFIX);
    _log->info("Loading Library {}", libPath);
    void *lib = dlopen(libPath.c_str(), RTLD_LAZY);
    if (!lib) {
      _log->error("{}", dlerror());
      return;
    }
    _handle = std::make_unique<void *>(lib);
  }

  ~LibHandler() {
    if (_handle) {
      dlclose(*_handle);
    }
  }

  std::expected<void (*)(), std::nullptr_t>
  getFunction(const std::string &name) {
    _log->debug("Finding method {}", name);
    if (!_handle) {
      _log->warn("Could not found function {}", name);
      return nullptr;
    }
    void *newFn = dlsym(*_handle, name.c_str());
    _log->trace("{} -> {}", name, newFn);
    if (newFn == nullptr)
      return nullptr;
    return reinterpret_cast<void (*)()>(newFn);
  }

  template <typename Ret, typename... ArgsTypes>
    requires(sizeof...(ArgsTypes) > 0)
  std::expected<Ret (*)(ArgsTypes...), std::nullptr_t>
  getFunction(const std::string &name) {
    _log->debug("Finding method {}", name);
    if (!_handle) {
      _log->warn("Could not found function {}", name);
      return nullptr;
    }
    void *fn = dlsym(*_handle, name.c_str());
    _log->trace("{} -> {}", name, fn);
    if (!fn)
      return nullptr;
    auto ptr = reinterpret_cast<Ret (*)(ArgsTypes...)>(fn);
    return ptr;
  }

  template <typename Ret>
  std::expected<Ret (*)(void), std::nullptr_t>
  getFunction(const std::string &name) {
    _log->debug("Finding method {}", name);
    if (!_handle) {
      _log->warn("Could not found function {}", name);
      return nullptr;
    }
    void *fn = dlsym(*_handle, name.c_str());
    if (!fn)
      return nullptr;
    _log->trace("{} -> {}", name, fn);
    auto *fnPtr = reinterpret_cast<Ret (*)()>(fn);
    return fnPtr;
  }

  void reloadLibrary() {
    _log->debug("Reloading {}", _name);

    if (_handle) {
      dlclose(*_handle);
      _handle = nullptr;
      if (!_tmpLib.empty()) {
        fs::remove(_tmpLib);
      }
    }

    auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    std::string prevLib = std::move(_tmpLib);
    _tmpLib = utils::strfmt("{}/{}_{}.{}", utils::libDir.string(), _name, now,
                            LIB_POSTFIX);

    try {
      fs::copy_file(
          utils::strfmt("{}/{}.{}", utils::libDir.string(), _name, LIB_POSTFIX),
          _tmpLib, fs::copy_options::overwrite_existing);
      fs::remove(prevLib);
    } catch (const fs::filesystem_error &e) {
      _log->error("{}", e.what());
      return;
    }

    _handle = std::make_unique<void *>(dlopen(_tmpLib.c_str(), RTLD_LAZY));
    if (!_handle) {
      _log->error("{}", dlerror());
      _handle = nullptr;
    }
  }

private:
  std::string _name;
  std::string _tmpLib;
  std::unique_ptr<void *> _handle = nullptr;
  std::unique_ptr<Logger> _log = nullptr;
};

} // namespace razh::common
#endif