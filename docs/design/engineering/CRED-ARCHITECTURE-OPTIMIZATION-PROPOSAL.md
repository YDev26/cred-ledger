# CredLedger architecture optimization proposal

> 路径：`docs/design/engineering/CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 阅读入口调整：按用户要求，先审阅中文[目录与文件结构提案](CRED-REPOSITORY-STRUCTURE-PROPOSAL.md)，确定根目录、下一层职责与阅读路线。本文保留首版英文技术分析，供后续内部模块设计参考；其目录建议尚未采纳。

Date: 2026-11-17. Status: proposed; implementation and adoption have not occurred.
Reviewed baseline: `29b65b2` (`Add project overview and refresh human documentation`).

**Recommendation: evolve CredLedger into a modular C++ application with one shared access service, explicit storage and transport ports, and build-enforced dependencies.** Keep the Windows UI and existing data model. Prioritize consistent authorization, audit behavior, and reviewability before adding caching, more concurrency, or another process.

This proposal draws on DevelopmentExample as reference material. It does not adopt its complete scaffolding, workflow restrictions, or candidate ideas as requirements for CredLedger. The request is architecture design; the changes delivered here are documentation only.

**Current strengths and gaps**

The project has already delivered much of the earlier Hazel-inspired foundation. [Design gaps](CRED-DESIGN-GAPS.md) records PCH, `/MP`, `Result<T>`, logging, repository access, `AppContext`, UI layers, invalidation events, background reads, limited metadata undo, profiling, and CMake Presets. These should be extended where needed, rather than proposed again as missing infrastructure.

| Observed implementation | Architectural consequence | Proposed response |
|---|---|---|
| [CMakeLists.txt](../../../CMakeLists.txt) separates `cred_ui`, `cred_folder_core`, and `cred_legacy`; the core includes storage, policy, broker, endpoint, transport, and platform code | The build separates legacy/UI but does not enforce the main business and infrastructure boundaries | Extract a small policy target and application target, then isolate adapters incrementally |
| `src/adapters/CredNativeRequest.cpp`（已删除）, [CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp), and [cred-gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) assemble separate request flows; some helpers/evaluator logic are already shared | Shared grant evaluation alone does not guarantee matching identity, placement, model, audit, and execution behavior | Introduce one access orchestration service with explicit ingress authentication profiles |
| Native writes an audit start record before upstream dispatch; broker `Audit()` ignores append failure; Node explicitly documents best-effort audit | Operational behavior differs across entry points | Record these differences, then adopt an explicit audit policy in a separate behavior change |
| [CredFolderRepository](../../../src/pipeline/L2-Common/L2_1-FolderRepository.h) is a final, concrete, one-shot wrapper returning `FolderLoad`; it explicitly has no cache, locking, or reference validation | It standardizes errors but is not yet a storage abstraction or a consistent multi-file snapshot boundary | Add narrow read/write interfaces around existing implementations; define consistency before optimizing reads |
| [CredFolderModel.h](../../../src/pipeline/L2-Common/L2_1-FolderModel.h) exposes raw JSON, historical/current rows, UI field descriptions, and write-session APIs | Broad snapshots carry secrets and storage details into many consumers | Separate catalog projections, authorization inputs, and explicit secret resolution |
| `CredCli.cpp`: 3,294 lines; `CredEntityWrite.cpp`: 1,465; `CredFolderModel.cpp`: 1,462; `CredBroker.cpp`: 1,126; `CredFolderUi.cpp`: 1,154 | Individual files contain several review responsibilities | Extract by responsibility and public contract, using size as a signal rather than a mandatory threshold |
| `src/adapters/CredNativeEndpoint.cpp`（已删除） accepts and fully serves one connection before accepting the next | A streaming or slow request delays other clients | Add bounded concurrency after request ownership, cancellation, and policy consistency are defined |
| [Target architecture](CRED-TARGET-ARCHITECTURE.md) describes native endpoint/tray as future work and excludes 4b; newer code and documents include native/tray and 4b-lite work | Intended design, implemented behavior, and deployment evidence can be confused | Give each topic one current owner and label historical snapshots explicitly |

These are code observations, not a complete security audit. File sizes were measured from the reviewed checkout. The [status board](../../log/history/CRED-STATUS-BOARD-2026-11-16.md) reports Debug 23/23 synthetic CTest results, with live gates outstanding. Those results were not rerun for this documentation task. Earlier deployment claims remain dated evidence, not proof of the current environment.

**What to borrow from DevelopmentExample**

Reference definitions: [architecture ideas registry](../../../../DevelopmentExample/docs/spec/10-architecture-ideas-registry.md), [synthesis](../../../../DevelopmentExample/docs/spec/04-synthesis-skeleton-and-criteria.md), and [idea absorption](../../../../DevelopmentExample/docs/how/08-architecture-idea-absorption.md). These sibling-repository links work in the supplied workspace; an independent checkout needs the reference repository alongside it.

| Reference idea | Application to CredLedger | Deliberate adaptation |
|---|---|---|
| A-19: one core with thin entry points; A-20: separate human/AI interaction contracts | GUI, CLI, HTTP, and pipe adapters call the same application operations | One semantic authority can have several protocols; forcing every GUI action through a CLI would add process and serialization overhead |
| H-02: replace implementations behind ports; H-05: library/application separation | Storage, clock, audit, transport, and process execution are replaceable dependencies | Introduce interfaces at actual I/O/testing seams, not one interface per class; these H ideas remain candidates in the reference registry |
| H-03: host assembles and forwards | `main`/`AppWindow` own lifecycle and wiring, while application services own workflows | Win32 message dispatch remains in the host; business validation moves out |
| A-23: reviewable units and reuse; A-22/A-24: review map and coverage | Each service documents inputs, outputs, invariants, and relevant tests | Inspect security test expectations and production scripts as needed; directory placement never makes security-relevant code exempt from review |
| A-17: one editable authority; A-10: navigation by topic | Current architecture, current status, and historical receipts have distinct owners | Reuse existing manuals/indexes; avoid importing the reference repository's complete document tree or numeric budgets |
| V-01/V-02: distinguish verification levels and supply runnable checks | Separate policy tests, adapter integration, desktop checks, and live evidence | These are proposed local practices, not automatically adopted standards |
| A-01/H-04: bus and handled events | Reuse existing notifications for view invalidation and status changes | Keep authorization and writes as explicit calls returning results; notification delivery must not determine whether access is allowed |

Do not copy the reference's seven layers literally. Its scaffolding/product concerns differ from a credential manager. No renderer, ECS, general plugin framework, universal message bus, or compulsory new document set is justified here.

**Proposed module boundaries**

The diagram shows compile-time dependencies. Concrete adapters implement ports owned by the application layer; executable hosts assemble them.

```mermaid
flowchart TD
    Host[GUI and CLI hosts / composition roots] --> UI[Win32 presentation]
    Host --> Ingress[CLI / HTTP / named-pipe adapters]
    Host --> Infra[JSONL / WinHTTP / Windows adapters]
    UI --> App[Application use cases and port interfaces]
    Ingress --> App
    Infra --> App
    App --> Domain[Domain types and deterministic policy]
```

| Module / eventual target | Responsibilities and starting points | Dependency rule |
|---|---|---|
| `cred_domain` | Grant evaluation, identity/resource constraints, model policy, typed decisions; extract evaluator from `CredGrants.cpp` and separate file parsing/loading | Standard C++ types; no filesystem I/O, Win32, HTTP, UI, or logging side effects; time passed as input |
| `cred_application` | `AccessService`, `GrantService`, `CatalogService`; workflow orchestration and narrow port definitions | Domain and ports only; no concrete JSONL/WinHTTP implementations |
| `cred_storage` | JSONL codecs/replay, repository implementation, current revision checks, write locking, backup coordination, audit persistence, secret resolution | Implements application ports; preserve existing formats and writer semantics |
| `cred_platform` | WinHTTP, Windows handles/ACL inspection, Git process execution, clock/random providers | Implements external-operation ports; no independent grant decisions |
| `cred_ingress` | Native HTTP parsing, broker framing/authentication, request normalization, response/status mapping | Calls application services; cannot directly load secrets or execute upstream requests |
| `cred_ui` | Views, forms, layout, DPI/locale, presenters, secret-free summaries | Calls application services; Win32 stays here; no direct append/write implementation |
| Executable hosts + `cred_legacy` | Construct concrete dependencies, manage lifecycle, retain compatibility dispatch | Hosts may see concrete adapters; legacy remains isolated from GUI and new application internals |

These are destinations, not a requirement to create seven libraries immediately. First extract `cred_domain` and the first application workflow; retain `cred_folder_core` as a temporary compatibility facade while callers migrate. Add adapter targets as concrete dependencies are removed. Avoid empty directories and forwarding classes created solely to resemble the diagram.

An eventual layout can remain under the existing `CredLedger/src`: `domain/`, `application/`, `adapters/`, `ui/`, `host/`, and `legacy/`. Do not combine behavior changes with a repository-wide move. First separate symbols and targets in place; move owned files in later mechanical commits.

Use private implementation include paths and `PRIVATE` links by default. Expose only actual public headers. Keep PCH local to targets, with Windows/WinHTTP headers excluded from the domain PCH. A proposed dependency check should reject domain-to-adapter/UI includes and reverse links, including transitive leaks. New ports must be implemented by a production adapter and a focused test double to demonstrate their usefulness.

**One access service with explicit caller provenance**

Proposed execution path:

```text
Ingress validation and caller evidence
  -> normalized AccessRequest + trusted ExecutionContext
  -> current catalog/grant read and consistency validation
  -> shared identity/binding/placement/grant/model/service decisions
  -> required start-audit acknowledgement
  -> scoped secret resolution and authorization-header construction
  -> bounded transport execution and response redaction
  -> terminal audit outcome + protocol-specific response
```

`AccessRequest` identifies the operation, credential, requested model, and bounded payload. `ExecutionContext` supplies verified/configured caller provenance, trusted time, cancellation, and correlation ID. `AccessDecision` contains stable reason codes, relevant IDs/revisions, and allowed limits, with no secret or raw ledger rows. Protocol adapters map the same decision into HTTP status, broker frames, or CLI exit codes.

The shared service must preserve ingress differences deliberately. Native currently associates a placeholder with configured subject/binding/run; broker uses B2 run authentication; Node has its own compatibility behavior. A placeholder does not establish an OS identity or prove possession of a broker run key. Represent these modes explicitly, such as `ConfiguredRoute` and `VerifiedRun`, and prevent caller JSON from selecting the trusted mode or principal. Tests should compare equivalent validated contexts, not assume different authentication mechanisms are interchangeable.

Use direct typed calls for policy and commands. The existing [CredEvents](../../../src/pipeline/L1-Core/L1-Events.h) mechanism can publish invalidations after successful changes. A missed notification may leave a stale screen; it must never preserve an authorization that should have expired or been revoked.

Start with `http.request` as the vertical slice, because native HTTP, broker, and Node overlap there. Keep operation-specific Git execution separate behind the same policy orchestration where appropriate. Do not collapse unrelated Human metadata grants and AI execution rights into a generic CRUD permission.

**Audit behavior is a policy decision**

Recommended target: required access operations persist a start record before upstream dispatch, then record one terminal outcome with the same request ID. A start-audit failure prevents dispatch. Diagnostic logging can remain best effort; audit and logging have distinct contracts.

If terminal audit fails after an upstream action or stream began, that action cannot be undone and an HTTP status already sent cannot be replaced. Surface degraded audit health, track the incomplete outcome, and avoid automatic replay of the external action. Treat unmatched start records as incomplete/unknown during inspection, not as proof of success or failure. Define write acknowledgement/durability explicitly; an ordinary successful file append is not proof of power-loss durability.

This changes current broker/Node behavior. Extract the present behavior first, then implement and document the agreed policy separately with audit-failure tests. Do not make a silent behavioral change under the label of deduplication.

**Storage consistency and secret ownership**

Preserve JSONL revisions, tombstones, current CAS behavior, backup/restore semantics, and credential-only AI execution. [The current app/service decision](../access/CRED-APP-SERVICE-GRANT-MODEL.md) explicitly keeps `credentials.jsonl` as the AI execution resource and adds no new JSONL collection. App/service relationships can improve navigation without granting implicit access.

Use three narrow concepts:

1. `CatalogReader`: metadata and authorization projections from the existing ledger. Routine list/search/UI snapshots should not retain every historical secret-bearing JSON object.
2. Command-specific writers: operations such as `EditMetadata`, `IssueGrant`, and `RevokeGrant`, carrying expected revision/event IDs. They call the existing lock/reload/CAS/backup implementation before replacing any of it.
3. `SecretProvider`: resolves a credential only inside the execution path or an explicit human reveal action. A scoped buffer minimizes copies and wipes owned memory when practical; C++ strings, JSON values, and transport buffers mean this is exposure reduction, not a guarantee that no copy ever exists.

The current repository reads collections separately, and grants are loaded separately again. Fresh reads on each request do not establish an atomic multi-file snapshot. Define the authorization linearization point and the behavior of a concurrent revoke/rotation before introducing shared caches.

Recommended initial contract: a completed revoke is observed by authorizations beginning afterward; an already dispatched request may finish. For managed writers, use a common coordination protocol to establish the snapshot/decision ordering, preserve per-file CAS, and release locks before network I/O. Every participating writer must obey the protocol; an in-process mutex alone cannot coordinate CLI and GUI processes. Detect unsupported concurrent external edits or document them as outside the consistency guarantee. Stronger stream cancellation on revoke is a separate feature.

Begin with fresh reads, then add indexes within each request/snapshot to avoid repeated row scans. UI projection caching can be added independently. Cross-request authorization caching remains deferred until snapshot generations, external-change detection, and revoke semantics are verified. Never cache an allow decision solely on credential ID or a time-to-live.

Multi-file writes and state-plus-audit commits are not currently a database transaction. Preserve and test partial-failure reporting. If actual workloads require atomic multi-entity commits, benchmark a SQLite metadata/journal adapter later; database adoption would require explicit import/export, recovery, and rollback design. It is not necessary to obtain the first architectural gains.

**UI and runtime lifecycle**

Extend the existing controllers, `AppContext`, `ReadTask`, and UI layers. Extract permission-form preparation/validation/issuance into application operations. Keep confirmation, focus, DPI, selection, and localization in presentation. GUI and CLI should use the same command contracts and error codes while retaining their appropriate interaction styles.

Avoid turning `AppContext` into a global service locator. Hosts own concrete services, and each presenter/use case receives only its dependencies. Grant previews remain advisory: the commit path must reload and revalidate after human review, preserving the existing CAS protections.

The current background reader already caps the process at four reads and cancels delivery when a page closes. Preserve that behavior. If write latency requires background commands, serialize conflicting writes and return revision-based results; never carry a live view pointer into a worker or expand metadata undo into secret/authorization rollback.

For native requests, introduce a bounded queue and worker limit with per-request transport ownership, a request deadline, and cancellation propagated into upstream I/O. Confirm transport thread safety before sharing instances. Define overload rejection and stop/drain behavior; increasing `listen()` backlog alone does not add concurrency. Measure a slow stream plus a small second request, disconnect cleanup, and stop during a stalled upstream.

Keep one GUI deployment initially. A future headless access host can reuse the same application core if uptime must outlive the desktop UI or stronger isolation is required. Splitting executables alone adds no security boundary: account identity, filesystem ACLs, authenticated IPC, and authority over grant writes must be defined together. Preserve the existing 4b-lite deployment direction and distinguish it from native placeholder authentication and full service isolation.

Network egress remains external, consistent with the existing target design. CredLedger owns service allowlists, credential injection, and audit; the external proxy owns connectivity. Protocol translation remains an explicit adapter/external component.

**Node gateway convergence**

The native configuration presently supports one direct authenticated route and the Responses path; Node supports a broader compatibility surface. Removing Node now would not be a behavior-preserving cleanup.

Maintain a small capability matrix covering route count, endpoints, authentication modes, request/response streaming, model constraints, headers, proxies, audit failures, and client configuration. Migrate one supported route at a time. For a long-lived compatibility requirement, a Node adapter should ultimately call a protected execution interface without reading keys or duplicating policy; assess the cost against implementing that route natively.

Use captured synthetic inputs/fake transports to compare outcomes. Never duplicate real upstream requests for shadow comparison, because requests may incur charges or side effects. Keep rollback at route/configuration level until parity and the relevant real client checks are complete. Unsupported routes should be explicit in the matrix rather than silently downgraded to weaker enforcement.

**Documentation and review architecture**

Keep [docs/README.md](../../README.md) as the navigation owner. Clarify the existing owners:

| Question | Owner |
|---|---|
| What is the intended current architecture? | `CRED-TARGET-ARCHITECTURE.md`, updated when a proposal is adopted |
| What is implemented and what evidence exists? | Current status board, with dated configuration/commit and synthetic/live labels |
| Where do I change a subsystem? | Developer manual: module map, dependency rules, request/write sequence |
| Why was a decision made? | A concise decision entry linked from the owning design; old receipts remain historical |
| What is being proposed now? | This document, clearly separated from adopted design |

Add a short project `AGENTS.md` during implementation to route contributors to current design/status and relevant tests. Do not duplicate all manuals there. Prefer topic navigation and stable source links over a growing list of round-specific instructions. An architecture idea becomes a project rule only after a local trial and evidence; the reference registry's candidate/adopted label is not local adoption.

Review in the order: public contracts and invariants -> policy decisions -> orchestration -> storage/secret/transport adapters -> protocol mapping -> UI -> key test expectations. This minimizes how much context a reviewer must hold while still inspecting production code that can read secrets or change authority.

**Staged implementation and acceptance**

Each stage should fit into independently reviewable changes. Effort depends on the first extraction; these are sequencing recommendations, not delivery-time promises.

| Stage | Deliverable | Acceptance evidence | Rollback boundary |
|---|---|---|---|
| 0. Establish behavioral baseline | Capability matrix, dependency map, authentication/audit differences, current Debug/Release results | Reproduce configured suites; record unavailable tests; compare documented and actual entry points | Documentation and fixtures only |
| 1. Extract deterministic policy | `cred_domain`; separate grant parsing/loading from evaluation; stable decision types | Policy target links without Win32/network/storage; expiry, deny precedence, malformed constraints, revision/model cases retain expected results | Compatibility facade keeps callers unchanged |
| 2. Share HTTP access orchestration | Application ports + `AccessService`; native and broker integration | Equivalent trusted contexts produce matching domain decisions; distinct ingress authentication still enforced; fake transport proves denied requests never dispatch | Migrate one adapter at a time |
| 3. Make audit/consistency semantics explicit | Chosen audit policy, common snapshot/commit protocol, secret-scoped execution | Unwritable audit, concurrent revoke/rotation, competing writers, truncated append, post-dispatch audit failure; record partial outcomes honestly | No data-format migration; revert code only when no newer semantics would be misinterpreted |
| 4. Complete application/UI boundary | Grant/catalog services, metadata projections, presenter integration | Same command outcomes from GUI/CLI; stale preview CAS rejection; existing history/undo/DPI/locale behavior preserved | Per-workflow migration with old interfaces temporarily retained |
| 5. Improve throughput and converge gateways | Bounded native execution, route parity, targeted indexing | Slow-stream fairness, overload/cancel/stop behavior, memory limits, native/Node compatibility cases; real client evidence recorded separately | Per-route configuration rollback; no duplicate upstream sends |
| 6. Enforce boundaries in regular checks | Target dependency check, test labels, Windows CI when runner exists | Forbidden dependency example fails; required test groups cannot silently disappear; release evidence names commit/configuration | Local checks remain runnable without CI |

Existing tests provide a strong starting point: [grant tests](../../../tests/core/cred_grants_tests.cpp), [grant writer tests](../../../tests/core/cred_grant_write_tests.cpp), [broker auth tests](../../../tests/integration/cred_broker_auth_tests.cpp), [broker/native HTTP tests](../../../tests/integration/cred_broker_http_tests.cpp), [edit command tests](../../../tests/core/cred_edit_commands_tests.cpp), and [gateway security cases](../../../tests/fixtures/gateway_security_cases.mjs). Preserve their behavior assertions; add only tests that establish the new boundaries or failure semantics.

Proposed verification commands use the existing presets:

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
```

Require Node when claiming full gateway compatibility coverage; CMake currently skips the two Node test registrations when Node is absent. Track individual invariant coverage and skips rather than treating a fixed test count as the acceptance criterion. Desktop/live checks remain distinct from these synthetic suites.

Record baseline and changed measurements on the same machine/configuration: incremental build time, catalog load time and peak memory, authorization p50/p95, small-request latency while another stream is active, and shutdown latency. Use synthetic datasets of increasing size and an injected clock where timing affects policy. Set performance targets after the baseline; no speedup is claimed by this proposal.

The recommended first implementation is **the policy extraction plus one shared HTTP execution slice**. It proves the new boundaries on an existing feature, reduces the most consequential duplicated workflow, and creates evidence for deciding whether broader file moves, caching, or a separate service process are worthwhile.

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
