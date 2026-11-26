# CredLedger

[English](README.md) | [简体中文](docs/README.zh-CN.md)

A native Windows app for credential records, scoped permissions, a local API relay, and Git authentication.

**Windows 10/11 · C++17 / Win32 · JSONL workspaces · GUI + CLI**

> **Early testing — not recommended for production.** Stability, reliability, and human-friendly interaction still need improvement. For personal experimentation, we recommend having an AI assistant handle setup and operation directly.

![CredLedger home screen](docs/images/product-home.png)

Screenshots and the slideshow below were captured on November 25, 2026, using fictional data. They show an earlier layout; see [image provenance](docs/images/README.md).

[Install](#install) · [Explore](#explore-the-app) · [Demo](#try-the-demo) · [Architecture](#how-it-works) · [Build](#build-from-source)

## Explore the app

| Credentials | Permissions |
|---|---|
| [![Credential records](docs/images/product-credentials.png)](docs/images/product-credentials.png) | [![Scoped permissions](docs/images/product-permissions.png)](docs/images/product-permissions.png) |
| Browse accounts, keys, and relationships. | Issue, inspect, narrow, or revoke grants. |

| Local API relay | Git configuration |
|---|---|
| [![API relay](docs/images/product-proxy.png)](docs/images/product-proxy.png) | [![Git assistant](docs/images/product-git.png)](docs/images/product-git.png) |
| Configure routes and control their runtime. | Preview and apply helper or SSH settings. |

![Slideshow of five captured views](docs/images/product-tour.gif)

### Features

- Shared lists, details, and record editors across the four workspaces.
- Stable IDs connect records; revision history preserves earlier values.
- Configuration, grant issuance, relay startup, and Git changes are separate actions.
- Local JSONL files support inspection and backup; GUI and CLI share modules.

## Install

Experimental Windows x64 installer EXEs and portable ZIPs already exist. They are test builds, not stable releases. The current local package is `0.0.0-dev.20261126.9`.

When published, download packages from this repository's GitHub Releases. A public download link is not available yet.

- **Installer:** run setup, then launch CredLedger.
- **Portable ZIP:** extract the complete archive to a writable folder and run `CredLedger.exe`; retain its runtime and templates.

Packages include the Node runtime. Build tools are needed only for source builds.

### Try the demo

1. Launch CredLedger and open the setup wizard.
2. Choose the fictional demo; the app creates an editable copy.
3. Explore records before creating or opening your own workspace.

The [source sample](examples/creds-demo/README.md) should also be copied before editing. See the [user guide](docs/manuals/CRED-USER-MANUAL.md) for operations.

## How it works

![Capabilities and an authorized relay request](docs/images/credledger-overview.svg)

A folder contract declares collections and fields; JSONL stores records and relationships. Relay authorization depends on route configuration. The illustrated Node direct route enables authorization checks; proxy routes and Broker have different contracts. Protect virtual keys and upstream credentials.

Read the [integration guide](docs/manuals/CRED-AI-INTEGRATION.md) or [offline HTML tutorial](docs/guide/index.html).

### Optional development workspace

A dedicated Windows account can restrict a coding client's access to credential files. Configuration and application are explicit; installing the app alone does not create accounts or change permissions. Current real-account, ACL, and client validation remains pending.

## Build from source

Requires Visual Studio 2022 C++ tools, Windows SDK, CMake 3.21+, and Node 20+.

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
.\build\vs\bin\Debug\CredLedger.exe
```

Start development with [AGENTS](AGENTS.md) and the [Chinese entry](docs/README.zh-CN.md).

## Current boundaries

CredLedger is not an encrypted vault: masking does not encrypt files, and revision history does not replace backups. See [current status](docs/log/STATUS.md) for known issues and verification limits.

## Development assistance

VSCode, Codex, ClaudeCode, Hermes, Gpt, Deepseek, and GLM assist development. I am responsible for requirements, architecture design, review, and release approval.

## License

[Apache-2.0](docs/LICENSE-2.0.txt). Third-party components retain their own licenses.
