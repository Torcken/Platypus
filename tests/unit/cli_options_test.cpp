// Unit tests for CLI validation that must run before backend or filesystem setup.
#include "app/cli_options.hpp"

#include <catch2/catch_test_macros.hpp>
#include <string>
#include <vector>

namespace {
platypus::util::Result<platypus::app::CliOptions> parse(std::vector<std::string> arguments) {
    std::vector<char *> pointers;
    pointers.reserve(arguments.size());
    for (auto &argument : arguments)
        pointers.push_back(argument.data());
    return platypus::app::parse_args(static_cast<int>(pointers.size()), pointers.data());
}
} // namespace

TEST_CASE("Resume rejects a non-numeric id instead of selecting the latest session") {
    auto result = parse({"platypus", "--resume", "notanid"});
    REQUIRE_FALSE(result.is_ok());
    REQUIRE(result.error() == "--resume requires a numeric session id");
}

TEST_CASE("Resume accepts an explicit id or latest-session mode") {
    auto identified = parse({"platypus", "--resume", "2147483648", "--headless"});
    REQUIRE(identified.is_ok());
    REQUIRE(identified.value().resume_id == "2147483648");
    REQUIRE(identified.value().headless);

    auto latest = parse({"platypus", "--resume", "--headless"});
    REQUIRE(latest.is_ok());
    REQUIRE(latest.value().resume);
    REQUIRE(latest.value().resume_id.empty());
}

TEST_CASE("CLI flags use strict step limits and keep shell access explicit") {
    auto valid = parse({"platypus", "--max-steps", "10", "--yes", "--allow-shell"});
    REQUIRE(valid.is_ok());
    REQUIRE(valid.value().max_steps == 10);
    REQUIRE(valid.value().yes);
    REQUIRE(valid.value().allow_shell);

    REQUIRE(parse({"platypus", "--max-steps", "10x"}).error() == "--max-steps requires an integer");
    REQUIRE(parse({"platypus", "--max-steps", "0"}).error() ==
            "--max-steps must be between 1 and 1000");
}

TEST_CASE("The setup command is recognized only as the first argument") {
    auto command = parse({"platypus", "setup"});
    REQUIRE(command.is_ok());
    REQUIRE(command.value().setup);

    auto task = parse({"platypus", "run", "prepare the setup guide"});
    REQUIRE(task.is_ok());
    REQUIRE_FALSE(task.value().setup);
    REQUIRE(task.value().task == "prepare the setup guide");
}
