# Flathub Submission Guide

Orbiscreen is not listed on Flathub yet. A Flathub submission PR was auto-closed by the submission checker because the mandatory checklist, demo video, and human-only attestations were missing. Flathub requires the project owner to open the submission pull request manually from the GitHub web interface; do not automate or submit it with an AI agent.

## Prepared Files

- `packaging/flatpak/com.orbiscreen.host.yml`
- `packaging/flatpak/cargo-sources.json`
- `packaging/flatpak/flathub.json`

## Manual Submission Steps

1. Open the Flathub repository on GitHub and fork `flathub/flathub` without selecting "Copy the master branch only".
2. Create a branch from `new-pr` (for example `com.orbiscreen.host`).
3. Add the three prepared files above at the repository root.
4. Open a pull request against the `new-pr` base branch titled `Add com.orbiscreen.host`.
5. Keep the PR template checklist and complete every item truthfully, including:
   - a short description of the application;
   - a video showcasing Orbiscreen running on Linux using this Flatpak;
   - confirmation that the Flatpak ID and submission follow Flathub requirements;
   - disclosure of any AI-generated material in the application or packaging;
   - the required human-only attestation about the submission PR and review interactions;
   - your role in the project.
6. Explain the requested permissions (`--device=all` for DRM/EVDI/uinput access, network sharing, PipeWire, Wayland/X11) when reviewers ask.
7. Wait for reviewer feedback; after comments are resolved a reviewer starts a test build with `bot, build`. Approval creates `flathub/com.orbiscreen.host`; an official build then publishes the app to the Flathub store, usually within 1-2 hours after merge.

## Verification

```bash
flatpak run --command=flatpak-builder-lint org.flatpak.Builder manifest packaging/flatpak/com.orbiscreen.host.yml
```

The release bundle `orbiscreen-x86_64.flatpak` on GitHub Releases is a manual install artifact, not a Flathub listing.
