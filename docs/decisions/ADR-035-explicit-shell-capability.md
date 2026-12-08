# ADR-035: Explicit Shell Capability

## Context

The `run` tool executes model-provided commands through `/bin/sh -c` with the user's privileges.
Previously, `--yes` approved every action and therefore enabled unrestricted shell execution in
headless runs. Workspace snapshots cannot reverse shell effects outside the project.

## Decision

Do not register the `run` tool by default. Require the separate `--allow-shell` option to make it
available to the model in either interactive or headless sessions. `--yes` continues to approve
actions but never enables shell capability on its own. Unattended shell execution therefore requires
both `--allow-shell` and `--yes`; without `--yes`, each command still asks for approval.

## Consequences

Headless file-edit workflows remain available with `--yes` and do not implicitly grant shell access.
Users who explicitly enable shell execution must still treat it as unrestricted host-level command
execution. Snapshots and `/undo` protect workspace state only and do not roll back external side
effects. A future command allowlist or sandbox would be a separate policy feature.
