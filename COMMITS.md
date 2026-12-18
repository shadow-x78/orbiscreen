# Commit Message Convention

Every commit subject starts with `orbiscreen | `.

- Regular change: `orbiscreen | <type>: <summary>`
- Release commit: `orbiscreen | vX.Y.Z | <type>: <summary>` (add `(#issue)` when applicable)

Allowed types: `feat`, `fix`, `chore`, `docs`, `build`, `refactor`, `test`.
Use the imperative mood and a concise summary of what changed.

Examples:

```text
orbiscreen | fix: match Display Profiles design and clean legacy launchers
orbiscreen | v0.52.0 | feat: dim Android screens when the host locks, idles or suspends (#132)
```

Enable the local hook once per clone:

```bash
git config core.hooksPath .githooks
```

## Releases

Each release is exactly one commit on `main`: `orbiscreen | vX.Y.Z | <type>: <summary>`.
That commit contains the version bump, changelog, metainfo, checksums, and tag-based
Flatpak manifest update. Do not push a follow-up metadata commit for a release.

- The in-repo Flatpak manifest tracks the release tag only; commit pins belong in the
  external Flathub submission when it is prepared.
- The in-repo Nix expression uses the local source tree; a Nixpkgs submission copy gets
  its `fetchFromGitHub` source hash at submission time, outside `main`.
- After pushing the release commit and signed tag, update external distribution PRs
  without committing those hashes back into `main`.

CI validates the same rule for new commits in `.github/workflows/ci.yml`.
