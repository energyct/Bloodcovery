# Contributing to Bloodcovery

Thank you for your interest in contributing to **Bloodcovery**! Please review these guidelines before opening an issue or pull request.

## Core Rules (Non-Negotiable)

1. **Strictly read-only source access**
   - Source disks and images must never be opened for writing or mutated in any way.
   - Same-drive output refusal checks must remain enforced by default in both CLI and GUI.
2. **Pure-Blood, zero-FFI `core/`**
   - `core/package.blood` must stay pure Blood (`caps: [.Fs]`) with zero FFI bindings so recovery logic remains portable and deterministically testable under `std.sys.MemFs`.
3. **Clean-room engineering**
   - Never copy code or proprietary assets from closed-source recovery tools.
   - Document structural format assumptions and cite public specifications or verified synthetic test fixtures.
4. **UI quality & accessibility**
   - Preserve the light Windows 11 Fluent palette and keep `ui.lint_layout` and WCAG Light `ui.lint_contrast` (`min_text: 4.5`, `min_ui: 3.0`) at zero findings across both `1180×760` and `940×620`.
   - Keep source files focused and under 800 lines.

## Local Development & Testing

Install [Blood `0.0.26`](https://github.com/anomalyco/blood/releases/tag/v0.0.26) and Clang 16+ / LLD, then run:

```bash
export PATH="$HOME/.blood/bin:$PATH"
BLOOD_CPU=x86-64 blood check
BLOOD_CPU=x86-64 blood lint
BLOOD_CPU=x86-64 blood test --all-reaching
```

*(On older ARM64 CPUs such as Raspberry Pi 4, set `BLOOD_CPU=generic`.)*

To build the CLI binary locally:

```bash
BLOOD_CPU=x86-64 blood build bloodcovery.main --release -o dist/bloodcovery-linux-x64
```

## Pull Request Process

1. Fork the repository and create a feature branch from `main`.
2. Add or update unit tests (Arrange-Act-Assert style) in `core/*/*_tests.blood`, `cli/main_tests.blood`, or `gui/gui_tests.blood` — prefer synthetic `MemFs` disk fixtures and never commit real personal disk images.
3. Confirm `blood check`, `blood lint`, and `blood test --all-reaching` pass and GitHub Actions **CI** is green.
4. Use [Conventional Commits](https://www.conventionalcommits.org/) (`feat:`, `fix:`, `docs:`, `refactor:`, `test:`, `chore:`, `ci:`).
5. Complete the pull request checklist.

By contributing to Bloodcovery, you agree that your contributions will be licensed under the **MIT License** (see [LICENSE](LICENSE)).
