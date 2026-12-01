# VANTA · security

Canonical [Sentry / VANTA](https://github.com/Ailol/TheFoundry/blob/c9834e9e4a96956bc6287904c6adfc8254623b7d/The%20sentry/README.md) remains in TheFoundry. [Reference record](vanta.ref.json) pins the exact source, Git blob and SHA-256 of returned UTF-8 text. The [egg inventory](../c%27ild/egg/sources.md) already pins the Nano/Pico research; do not duplicate it.

## Permeation contract

Use explicit, read-only source references. A changed upstream source does not silently change this reference. Updates require review and a new pinned version. Missing or mismatched sources remain unavailable rather than being replaced automatically. No auto-fetch, recursive traversal, execution, writes, personal data or credential access. A future resolver must enforce these restrictions independently; no resolver is provided here.

Git symbolic links are local path aliases (mode 120000); they do not resolve remote GitHub URLs or impose read-only permissions. Windows checkouts may not materialize them as links. Git submodules pin another repository but require a separate local checkout. Neither is necessary for this documentation-only envelope. A future local runtime can use externally enforced read-only mounts of explicitly approved files, not broad links to a home directory.

SHA-256 is an integrity fingerprint against a trusted manifest, not encryption, confidentiality, authorization, or protection against a malicious replacement of both source and manifest. This is a public repository. No security audit or sandbox guarantee is claimed.
