// Runtime orchestration for model, setup, session and interactive commands.
#ifndef PLATYPUS_APP_APPLICATION_HPP
#define PLATYPUS_APP_APPLICATION_HPP

#include "cli_options.hpp"

namespace platypus::app {

/// Own the runtime wiring for one parsed CLI invocation and its sequential UI loop.
class Application {
  public:
    int run(CliOptions options);
    static int run_models(int argc, char *argv[]);
    static int run_update(int argc, char *argv[]);
};

} // namespace platypus::app

#endif // PLATYPUS_APP_APPLICATION_HPP
