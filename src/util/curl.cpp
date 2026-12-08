// Central process-wide libcurl lifecycle shared by remote, local and download transports.
#include "curl.hpp"

#include <curl/curl.h>

namespace platypus::util {
namespace {
struct CurlGlobalState {
    CURLcode result = curl_global_init(CURL_GLOBAL_DEFAULT);

    ~CurlGlobalState() {
        if (result == CURLE_OK)
            curl_global_cleanup();
    }
};
} // namespace

Result<Void> ensure_curl_initialized() {
    // Function-local static initialization is thread-safe, so independent transports cannot race
    // curl_global_init even when library callers bypass the CLI entry point.
    static const CurlGlobalState state;
    if (state.result != CURLE_OK)
        return Result<Void>::fail(std::string("curl_global_init failed: ") +
                                  curl_easy_strerror(state.result));
    return Result<Void>::ok();
}

} // namespace platypus::util
