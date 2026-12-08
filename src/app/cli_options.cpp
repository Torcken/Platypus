// Strict command-line parsing for the Platypus run and undo modes.
#include "cli_options.hpp"

#include <charconv>
#include <string_view>

namespace platypus::app {

util::Result<CliOptions> parse_args(int argc, char *argv[]) try {
    using Return = util::Result<CliOptions>;
    CliOptions options;
    auto take_value = [&](int &index, std::string_view option) -> util::Result<std::string> {
        if (++index >= argc)
            return util::Result<std::string>::fail("Missing value for " + std::string(option));
        return util::Result<std::string>::ok(argv[index]);
    };

    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--help" || argument == "-h") {
            options.help = true;
            return Return::ok(std::move(options));
        }
        if (argument == "--version") {
            options.version = true;
            return Return::ok(std::move(options));
        }
        if (argument == "run" || argument == "setup") {
            options.setup = options.setup || (argument == "setup" && i == 1);
            continue;
        }
        if (argument == "undo") {
            options.undo = true;
            continue;
        }
        if (argument == "--headless") {
            options.headless = true;
        } else if (argument == "--yes") {
            options.yes = true;
        } else if (argument == "--allow-shell") {
            options.allow_shell = true;
        } else if (argument == "--direct") {
            options.direct = true;
        } else if (argument == "--project") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.project = value.value();
        } else if (argument == "--endpoint") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.endpoint = value.value();
        } else if (argument == "--managed-model") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.managed_model = value.value();
        } else if (argument == "--server-bin") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.server_executable = value.value();
        } else if (argument == "--resume") {
            options.resume = true;
            if (i + 1 < argc && !std::string_view(argv[i + 1]).starts_with("-")) {
                const std::string_view candidate(argv[++i]);
                if (candidate.empty() ||
                    candidate.find_first_not_of("0123456789") != std::string_view::npos)
                    return Return::fail("--resume requires a numeric session id");
                options.resume_id = candidate;
            }
        } else if (argument == "--profile") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.profile_path = value.value();
        } else if (argument == "--backend") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            options.backend_name = value.value();
        } else if (argument == "--max-steps") {
            auto value = take_value(i, argument);
            if (!value.is_ok())
                return Return::fail(value.error());
            const auto text = value.value();
            const auto parsed =
                std::from_chars(text.data(), text.data() + text.size(), options.max_steps);
            if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size())
                return Return::fail("--max-steps requires an integer");
            if (options.max_steps < 1 || options.max_steps > 1000)
                return Return::fail("--max-steps must be between 1 and 1000");
        } else if (argument.starts_with('-')) {
            return Return::fail("Unknown option: " + argument);
        } else {
            if (!options.task.empty())
                options.task += ' ';
            options.task += argument;
        }
    }
    return Return::ok(std::move(options));
} catch (const std::exception &error) {
    return util::Result<CliOptions>::fail(error.what());
}

} // namespace platypus::app
