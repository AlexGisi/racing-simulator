#pragma once

// ------------------------ Export/visibility ------------------------
#if defined(_WIN32) || defined(_WIN64)
  #if defined(RACING_CORE_BUILD)
    #define RACING_CORE_API __declspec(dllexport)
  #else
    #define RACING_CORE_API __declspec(dllimport)
  #endif
#else
  #if defined(__GNUC__) || defined(__clang__)
    #define RACING_CORE_API __attribute__((visibility("default")))
  #else
    #define RACING_CORE_API
  #endif
#endif

// ------------------------ Versioning ------------------------
#define RACING_CORE_VERSION_MAJOR 0
#define RACING_CORE_VERSION_MINOR 1
#define RACING_CORE_VERSION_PATCH 0

#define RACING_CORE_STR_HELPER(x) #x
#define RACING_CORE_STR(x) RACING_CORE_STR_HELPER(x)
#define RACING_CORE_VERSION_STRING \
  RACING_CORE_STR(RACING_CORE_VERSION_MAJOR) "." \
  RACING_CORE_STR(RACING_CORE_VERSION_MINOR) "." \
  RACING_CORE_STR(RACING_CORE_VERSION_PATCH)

namespace racing::core {
struct Version { int major, minor, patch; };

} // namespace racing::core
