// Owns libcurl's process-wide initialization for every HTTP-using module.
// Callers may invoke this concurrently; the one global lifecycle is synchronized.
#ifndef PLATYPUS_UTIL_CURL_HPP
#define PLATYPUS_UTIL_CURL_HPP

#include "result.hpp"

namespace platypus::util {

/// Initialize libcurl once and keep it initialized until process shutdown.
Result<Void> ensure_curl_initialized();

} // namespace platypus::util

#endif // PLATYPUS_UTIL_CURL_HPP
