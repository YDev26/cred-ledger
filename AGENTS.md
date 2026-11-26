# CredLedger working agreement

This file defines working rules for contributors and coding assistants. Read it → [Chinese project entry](docs/README.zh-CN.md) → current STATUS entries → the documents needed for the task. The English [README](README.md) is the public showcase with screenshots and demos; read it when working on that presentation, not as a routine prerequisite. Keep the Chinese entry concise; the showcase need not follow the same length limit.

## Reading and ownership

- The Chinese entry provides project context and the task map. [STATUS](docs/log/STATUS.md) records current verification and open work; [the execution receipt](docs/log/STRUCTURE-EXECUTION-RECEIPT.md) preserves evidence. Detailed contracts belong to their linked specifications.
- Write the public README for the GitHub release audience: downloads come from that repository's Releases, not private Gitea or machine-local packages. Keep internal build versions and publication progress in STATUS and release records. Do not invent repository URLs or claim assets are published before verification.
- Before changing JSONL, CLI, HTTP or Broker behavior, read the relevant part of the [contract reference](docs/manuals/CRED-JSONL-CONTRACT-REFERENCE.md). For product edits, use the [source map](src/INDEX_1.md) to find the implementation, callers and focused tests.
- Read the selected route, not the entire documentation tree. Name the route and applicable contract in the first substantive update; report source/document mismatches at delivery. Navigation checks verify links and inventory, not contract compliance. Resolve source/specification differences explicitly; do not restore obsolete behavior or weaken authorization to satisfy old examples.
- Use the [structure plan](docs/design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md) for repository restructuring. It is not the default feature specification. User instructions take precedence over repository guidance; language does not determine authority.

## Implementation

- Keep owned product code and resources under `src/pipeline`: L0 entry points, L1 rules, L2 shared capabilities, L3 feature branches with L4 stages, and L5 workspace assembly. Keep layer/feature directories and stage identifiers in filenames, not a directory per stage. Node stages live directly in `src/pipeline/L3_3-Proxy` with `L4_3_2-` filenames. Add or merge layers only for actual responsibilities; group related functions and remove replaced copies.
- Assets belong in `L2-Common/assets`; `build` is local generated material. Preserve upstream material in `src/vendor`; do not add internal navigation files there or translate it in bulk.
- Preserve existing targets (`cred_ui`, `cred_folder_core`, `cred_legacy` and executables), retained test names, and authorization, revision/CAS, audit, HTTP and exit-code contracts. `cred_legacy` is an empty INTERFACE target. Node is the retained gateway backend.
- Do not restore removed Ledger/Value Store/Python, v2/envelope migration, Native HTTP backend, auth-key rotation, speculative grant dimensions or placement aliases/multiple-copy options, including their obsolete callers and dedicated tests. Current decisions and their history are in the [pipeline plan](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md).
- The product-size target is fewer than 10,000 physical lines of all owned product code, including UI, adapters, hosts and retained implementations. Exclude vendor code, JSONL data, tests, tools and build code. Report the complete total; do not hide code by moving, minifying or omitting it.
- Preserve existing uncommitted work and historical evidence. Update current links; explain historical literal paths through the migration receipt. Use the [reuse discussion](docs/design/engineering/CRED-REUSE-DESIGN-DISCUSSION.md) for unresolved similarities and grouped design decisions. Complete the full candidate and zero-hit responsibility review before choosing further replacements; a present difference does not rule out a better shared design. Keep review baselines and verified source transitions intact.

## Comments and language

- Use English identifiers, paths, code and execution instructions. Write explanations and new explanatory comments in Chinese; answer users in their requested language. Use UTF-8, preserving the repository's BOM/line-ending rules; BAT wrappers may remain ASCII.
- Explain each module's responsibility and reading flow, nontrivial inputs/outputs, ownership and lifetime, and failure or side effects. Explain why security, concurrency and revision checks occur in that order; define unfamiliar terms where needed.
- Keep comments consistent with callers. Avoid narrating obvious syntax or copying whole manuals into source. A mask, path check, hash or passing test must not be described as a stronger guarantee. A comments-only pass must preserve behavior and refresh guide hashes; it does not grant human review approval.

## Build and verification

Windows development requires Visual Studio 2022 C++ tools, the Windows SDK, CMake 3.21+ and Node. Standard commands from the repository root:

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
```

Outputs are in `build/vs/bin/<Configuration>`. `scripts/build/build.bat [Debug|Release|run] [run]` locates the repository and discovers Visual Studio's CMake when needed. Release build/test presets use `release`; full release acceptance is documented in the [development manual](docs/manuals/CRED-DEV-MANUAL.md).

- Match checks to the change. For UI-only iteration, build affected Debug targets and run one bilingual smoke: `ctest --preset debug -L ui-smoke --output-on-failure`. Add domain regressions when behavior changes. Do not repeat full configurations, language/DPI matrices or acceptance without a concrete reason. Prefer focused existing checks during refactoring; do not add or repeatedly run tests for capabilities under consideration for removal. Rerun a passing check only for a new change or concrete unresolved failure.
- For guide sources, run `node scripts/dev/generate-guide.mjs`, then `node scripts/dev/generate-guide.mjs --check`, `node scripts/checks/structure-check.mjs` and `git diff --check`. The `--check` command must remain read-only.
- For function maps or reuse tools, also run `node scripts/checks/function-map-check.mjs` and the affected view/review tests: `node tests/integration/function_inventory_view_tests.mjs`, `node tests/integration/function_similarity_view_tests.mjs`, `node tests/integration/reuse_review_tests.mjs`.
- Record actual commands, exit codes, failures and unverified items. State a bounded investigation budget before rerunning failures; do not substitute historical PASS or remove assertions to obtain success. Tests, tools and build implementation require verification, but are not required items in the user's file-by-file review.

## Working boundaries and delivery

- Use synthetic fixtures and `-SkipLive` for development acceptance. Do not deploy, call live providers, or change real credentials, ACLs, accounts, scheduled tasks, client homes or installed Git helpers without the user's authorization. Never print secrets or include personal configuration in commits.
- Keep `INDEX_<depth>.md` at the actual directory depth, listing direct children. Task routes may link directly to relevant documents. Keep the root below 16 direct items, including hidden/generated entries; report extras and never delete user material to meet the count.
- Update STATUS and the existing execution receipt with material results. Regenerate affected reading pages; distinguish verified behavior from plans, historical evidence and human approval.
- Do not add approval gates. Commit, push, merge and publish only when requested; honor existing authorization within its original scope. The OPT-02 R67 request authorizes a reviewed, scoped personal Gitea backup: select explicit files, exclude credentials/local configuration/build output, and do not force-push, merge or deploy under that authorization. A backup is separate from release acceptance. An independent release repository starts from the jointly reviewed snapshot; preserve the development history.
