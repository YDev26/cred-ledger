# CredLedger quick start

[English](CRED-USER-QUICKSTART.en.md) | [简体中文](CRED-USER-MANUAL.md)

CredLedger manages local credential records, permissions, API relays and Git credential helpers on Windows. The interface shows Chinese and English together. Masking hides values on screen; it does not encrypt the underlying files.

## Install and explore

Use the installer or portable ZIP in the public GitHub repository's **Releases → Assets**, when published. Source-build instructions are in the [development manual](CRED-DEV-MANUAL.md). Internal packages and current verification belong in [STATUS](../log/STATUS.md).

1. Launch **CredLedger.exe**. Selecting a core feature for the first time opens the shared setup wizard.
2. Choose the demonstration option to work in an isolated copy of fictional records, or create a personal workspace.
3. A personal container has `creds/` for credential data and `RunWorkspaces/` for its permissions, relay and Git configuration.
4. Select a collection and record to explore its fields and links. Use **Switch workspace** or `Ctrl+O` to select another container. Cancellation keeps the current context.

The wizard can also open an existing workspace or be explicitly skipped. Successfully creating or selecting a workspace, or explicitly skipping, ends automatic onboarding. Cancelling or failing does not mark it complete. Templates are starting material, not personal data folders.

![CredLedger with fictional credential records](../images/product-credentials.png)

This screenshot records the interface on November 25, 2026, using fictional data. See the [image notes](../images/README.md) for provenance; current fields follow the installed version and folder contract.

## Edit and inspect records

Use **New** or **Edit** to open a draft. Review the fields and save; cancelling discards the draft. Existing IDs and system revision fields are read-only. A successful edit appends a revision. External changes can cause a conflict: reload and review before saving again.

Secrets start masked. **Show** reveals a value until hidden or the view closes; it is not a timed reveal. **Copy** requires confirmation and starts automatic clipboard clearing, normally after 30 seconds. Clearing only affects clipboard content still owned by CredLedger; other applications may retain copies. Raw JSONL and private-key views can contain plaintext and historical secrets.

Deleting a record appends a tombstone. History restoration appends a new revision and can reactivate an old secret. Restoring a deleted record and restoring a selected historical revision have different confirmation flows; read the displayed action before applying it.

## Grant permission

Open **Permissions Management**, select the intended subject and resource, and review the device, run, actions, operations, models and expiry. A saved identity or binding is not a grant. Issuance and revocation use the dedicated permission tool; the event records are not edited as ordinary rows.

Route preflight describes intended metadata. It does not prove a live route will accept a request. A grant's active status describes time and revocation; the runtime still checks the current binding and policy. Revoking one grant leaves independent grants in place, and may not stop an already admitted request.

## Configure a local relay

The current gateway uses **Node**. Select a relay configuration, verify its credential and grant sources, route prefix and listening address, then start it explicitly.

- The home-page relay **title opens the page**; its **capsule starts or stops the selected instance**. Multiple configurations require an explicit choice.
- New configurations default to `127.0.0.1:4011`, `auto_start=false` and `stop_on_app_exit=true`. Existing instances retain their configured ports.
- Saving a running configuration requires a manual restart. Enabling automatic startup applies at Windows user login.
- Closing an editor does not stop a relay. Closing the manager follows each instance's `stop_on_app_exit` setting.
- A running indicator confirms local process state, not authorization or upstream health.

Configure clients with the actual listening address and route prefix, using the expected placeholder token rather than the provider secret. Route path conventions differ by protocol; use the [integration guide](CRED-AI-INTEGRATION.md) before editing client settings. Full grant enforcement depends on `enforce_auth`; an unrestricted compatibility route has a different boundary.

## Configure Git

Choose the target URL, credential, device and user-global or repository scope. Save the draft, **Preview**, then **Apply** after checking the plan. Applying changes Git configuration; saving the JSONL draft does not.

Remove an installed helper through its explicit removal action before deleting an unneeded draft. Deleting a draft does not uninstall the helper. Moving the executable or data folder can invalidate stored absolute paths.

## Optional development workspace

The native development workspace separates saved configuration, plan preview, system application, account state and editor-window state. Applying a plan may create an account or change access permissions after elevation and confirmation; it does not automatically log in or open an editor. Account and window controls are separate. Follow the [desktop configuration guide](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) and the verification status for your build.

## More detail

[Chinese user manual](CRED-USER-MANUAL.md) · [Project overview](CRED-PROJECT-OVERVIEW.md) · [Backup and recovery](CRED-ADMIN-MANUAL.md) · [Current status](../log/STATUS.md)

Back up the complete data and configuration before maintenance. Revision history is not an independent backup. Real installation, ACL, clipboard, multi-monitor and provider validation are tracked separately from automated checks.
