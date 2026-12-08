// Small process entry point: parse arguments, initialize shared services, and start the app.
#include "app/application.hpp"
#include "util/curl.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

int main(int argc, char *argv[]) {
    try {
        if (argc > 1 && std::string_view(argv[1]) == "update")
            return platypus::app::Application::run_update(argc, argv);
        if (argc > 1 && std::string_view(argv[1]) == "models")
            return platypus::app::Application::run_models(argc, argv);

        auto parsed = platypus::app::parse_args(argc, argv);
        if (!parsed.is_ok())
            throw std::runtime_error(parsed.error());
        const auto &options = parsed.value();
        if (options.help) {
            std::cout
                << "Platypus " << PLATYPUS_VERSION
                << "\nUsage: platypus run [--headless] [--yes] [--allow-shell] [--direct] "
                   "[--project DIR] [--endpoint URL] [--max-steps N] instruction\n"
                   "       platypus undo [--yes] [--project DIR]\nWithout an instruction, "
                   "starts an interactive session. /undo restores the latest snapshot.\n"
                   "       platypus setup  (interactive first-run setup)\n"
                   "       platypus models list|recommend|download MODEL_ID\n"
                   "       platypus update  (update from the latest GitHub Release)\n"
                   "       platypus run --managed-model FILE [--server-bin PATH] instruction\n"
                   "--allow-shell enables model-driven shell commands; combine with --yes only "
                   "for trusted unattended runs.\n";
            return 0;
        }
        if (options.version) {
            std::cout << PLATYPUS_VERSION << '\n';
            return 0;
        }
        auto initialized = platypus::util::ensure_curl_initialized();
        if (!initialized.is_ok())
            throw std::runtime_error(initialized.error());
        return platypus::app::Application{}.run(options);
    } catch (const std::exception &error) {
        std::cerr << "Platypus: " << error.what() << '\n';
        return 1;
    }
}
