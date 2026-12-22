# Contributing

Contributions are welcome via pull requests against `main` (or `dev`).

## Guidelines

- Keep changes focused and minimal; avoid unrelated refactoring.
- Target both 64-bit Windows (`win64`) and Linux (`linuxsteamrt64`).
- Follow C++20 conventions used in this repository and keep comments brief and block-styled (`/* ... */`).
- Never commit credentials, server IPs, game binaries, or reference clones (`ref/`).
- Use Conventional Commits for commit messages (`feat:`, `fix:`, `chore:`, `docs:`).

## Local Setup

1. Clone the repository.
2. Open it in VS Code (`.vscode/settings.json` disables format-on-save to keep diffs clean).
3. Use `scripts/` for any binary inspection or signature checks.
