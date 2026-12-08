// Parsed command-line options used by the application entry point.
// Keeping this value separate makes argument validation testable without starting a server.
#ifndef PLATYPUS_APP_CLI_OPTIONS_HPP
#define PLATYPUS_APP_CLI_OPTIONS_HPP

#include "util/result.hpp"
#include <filesystem>
#include <string>

namespace platypus::app {

/// Values accepted by `platypus run`; the application owns their runtime effects.
struct CliOptions {
    bool help = false;
    bool version = false;
    bool headless = false;
    bool yes = false;
    bool allow_shell = false;
    bool undo = false;
    bool resume = false;
    bool direct = false;
    bool setup = false;
    std::string resume_id;
    int max_steps = 25;
    std::string profile_path;
    std::string backend_name = "llama_server";
    std::string endpoint = "http://127.0.0.1:8080";
    std::string task;
    std::string server_executable = "llama-server";
    std::filesystem::path managed_model;
    std::filesystem::path project = std::filesystem::current_path();
};

/// Validate run options without constructing the backend, workspace, or user interface.
util::Result<CliOptions> parse_args(int argc, char *argv[]);

} // namespace platypus::app

#endif // PLATYPUS_APP_CLI_OPTIONS_HPP
