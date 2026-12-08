# Platypus architecture

The current implementation retains `core/` compatibility names while converging on the module
interfaces in CLAUDE.md. The C++ executable runs either a headless task or the FTXUI terminal.

```mermaid
flowchart LR
    CLI[src/main.cpp] --> Args[app::parse_args]
    Args --> App[app::Application]
    App --> E[core::ExecutionEngine]
    UI[FTXUI terminal] --> E
    E --> B[llm::LlmBackend::complete]
    B --> HTTP[libcurl / llama-server]
    B -. managed OOM recovery .-> SM[platform::ServerManager]
    CLI --> SM
    SM --> HTTP
    B --> Fake[FakeBackend fixtures]
    E --> C[agent::ContextManager / budget and append-only turns]
    C --> B
    E --> PC[core::ProjectCheckRunner]
    E --> T[tools::ToolRegistry / run is opt-in]
    E --> S[SQLite session log]
    T --> A[safety::SnapshotStore / approvals]
    A --> G[shadow Git snapshots]
    T --> P[platform process groups]
```

A turn starts with fixed system instructions and tool definitions. User requests and responses
append to history; a profile renders raw `/completion` prompts or the generic transport uses
`/v1/chat/completions`. The selected syntax codec extracts calls. ToolRegistry validates flat
arguments and executes one action at a time. `tools::Tool` returns explicit error/truncation flags;
its common boundary sanitizes UTF-8 and caps successful and failed observations for model recovery.
The context manager reserves reply space before generation. Native profiles tokenize the rendered
prompt with the inference server; generic chat uses a labelled byte estimate. Full budgets and
tokenizer failures stop before generation without removing turns. The terminal receives copied
usage values through a worker callback. Legacy explicit compaction is never called mid-task.

Mutations show a diff and require approval, then commit a full workspace snapshot in the shadow
repository. The user's `.git/` is excluded. `--yes` approves normal mutations, but does not register
the shell tool; `--allow-shell` is a separate capability flag. With shell access enabled, `--yes`
also auto-approves commands. Undo previews the full restore, saves recovery state, and walks a durable
undo stack. Undo covers workspace state only, not shell effects elsewhere on the machine.
Snapshot IDs can be listed and restored internally; a restore retains its prior state for undo.
Validated manifests preserve permissions and empty directories. Stale approval previews are refused,
and failed restore application attempts recovery from the captured prior state.
Approved shell commands run in their own process group with a deadline and bounded output;
cancellation kills descendants. Shell commands remain intentionally powerful after approval.

Session turns append to SQLite with database triggers prohibiting updates/deletes. Resume loads
them in order without duplicating records. The terminal runs generation on one joined worker,
wakes the UI with PostEvent, and waits on a cancellable condition variable for approvals.

First-run setup downloads and verifies a catalog model, starts the pinned server on loopback, waits
for health, then runs a read-only README summary task before opening the terminal. Managed inference
OOMs are classified from the failed HTTP response or bounded child diagnostics. The server restarts
at reduced context within its configured limit; generation retries only if no response token was
already emitted. Manual endpoints do not use managed recovery.

Start reading `src/main.cpp`, `src/app/cli_options.cpp`, and `src/app/application.cpp`, then
`src/core/execution_engine.cpp` and `src/core/project_check_runner.cpp`,
`src/agent/context_manager.cpp`, `src/tools/builtins.cpp`, `src/tools/tool.cpp`, and
`src/safety/snapshot_store.cpp`. Tests in `tests/unit/regression_tests.cpp` cover the audit findings;
`tests/integration/test_cli.py` exercises the executable through a real loopback HTTP fixture.

The standard-library Python benchmark launches subprocesses in disposable repositories and an
empty HOME, streams through `bench/proxy.py`, runs maintained verifiers, derives metrics from
recordings, and writes JSONL. Its end-to-end test requires neither GPU nor external network.
