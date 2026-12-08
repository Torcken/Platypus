// Runs configured project checks and carries their bounded repair state across agent turns.
#ifndef PLATYPUS_CORE_PROJECT_CHECK_RUNNER_HPP
#define PLATYPUS_CORE_PROJECT_CHECK_RUNNER_HPP

#include "project_checks.hpp"

namespace platypus::core {

enum class ProjectCheckStatus { passed, retry, declined, exhausted, cancelled };

/// Outcome for one final-answer check pass, including any untrusted repair observation.
struct ProjectCheckOutcome {
    ProjectCheckStatus status;
    std::string observation;
    std::size_t passed = 0;
    std::size_t total = 0;
};

/// Own check records and the three-attempt retry limit for a single task execution.
class ProjectCheckRunner {
  public:
    ProjectCheckRunner(std::filesystem::path root, std::vector<ProjectCheck> checks);

    /// Clear prior task records and publish the empty status file, warning if storage fails.
    void reset();
    /// Run checks in order, stopping at the first failure or declined approval.
    util::Result<ProjectCheckOutcome> run(const ProjectChecks::Confirmer &confirm,
                                          std::stop_token stop = {});

  private:
    void persist_records();

    std::filesystem::path root_;
    std::vector<ProjectCheck> checks_;
    std::vector<ProjectCheckRecord> records_;
    std::size_t attempts_ = 0;
};

} // namespace platypus::core

#endif // PLATYPUS_CORE_PROJECT_CHECK_RUNNER_HPP
