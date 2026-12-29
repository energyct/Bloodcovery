# Changelog

All notable changes to **Bloodcovery** (data recovery, damaged-disk imaging, and file carving suite in Blood) will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.2.0] - 2026-12-29

### Added
- **Native English rewrite across the entire codebase**: converted all canonical progress phase strings in `core/`, `gui/worker.blood`, default GUI copy, and package metadata to native English.
- **8-language GUI localization (`gui/i18n.blood`, `gui/i18n_data.blood`)**: English (`en`, default), Español (`es`), Français (`fr`), Deutsch (`de`), Italiano (`it`), Português (`pt`), Русский (`ru`), and Türkçe (`tr`), including translated progress phases, safety warnings, dialogs, and status banners.
- **First-launch language selector & sidebar switcher**: portable builds display a centered 8-language chooser on first run with live preview and persist the choice to `<config_dir>/Bloodcovery/settings.json` (overridable via `BLOODCOVERY_LANG`).
- **Windows multi-language installer (`installer/Bloodcovery.iss`)**: Inno Setup 6 installer (`Bloodcovery-Setup-x64.exe`) with built-in `[Languages]` dialog for all 8 languages that pre-seeds `%APPDATA%\Bloodcovery\settings.json`.
- Expanded headless test suite to **43 tests**, verifying `ui.lint_layout` and WCAG Light `ui.lint_contrast` (`4.5:1` / `3.0:1`) across the language setup screen and all 4 tabs in all 8 languages at `1180×760` and `940×620`, plus `settings.json` / `BLOODCOVERY_LANG` persistence.
- Regenerated all UI screenshots and animated walkthrough GIF in English, including `docs/screenshots/00-language-setup.png`.

### Fixed
- Explicitly pinned `BLOOD_CC` to `C:\Program Files\LLVM\bin\clang.exe` in `.github/workflows/release.yml` so GitHub's `windows-latest` runner never selects MinGW's `clang.exe`.

## [0.1.0] - 2026-12-29

### Added
- **Pure-Blood core recovery engine (`core/`, zero FFI)**:
  - Read-only `RawDisk` service with `BadMap`, resilient retries, exponential + binary size detection, same-drive overwrite guard, and thread-safe `JobControl` progress/cancellation snapshots.
  - Two-pass `ddrescue`-style disk imager (`clone_disk` / `clone_disk_with_progress`) with companion bad-sector JSON map export.
  - 11 structural file carvers: JPEG, PNG (IHDR + CRC-32), PDF, ZIP/DOCX/XLSX/PPTX/ODT/JAR/APK, MP4/MOV/M4A, RIFF (WAV/AVI/WEBP), GIF, BMP, SQLite3, GZIP (`std.compress.gzip.Decoder`), and MP3 (ID3v2 + Layer III + ID3v1).
  - Bad-sector-resilient scanner with SHA-256 hashing, deduplication (`--dedup`), and simulation mode (`--dry-run`).
  - Partition inspection (GPT with CRC-32, MBR, raw) and deleted-file recovery for **NTFS** (`$MFT` runlists, USA fixup, live-cluster overlap check), **FAT32** (UTF-16LE LFN), and **ext4** (extent trees and directory slack).
  - Unified forensic reporting: indented JSON (`report.json`) and XML-valid DFXML 1.0 (`report.dfxml` with `xmlns:bloodcovery="urn:bloodcovery:dfxml:1"`).
- **Cross-platform CLI (`cli/`)**:
  - `inspect`, `image`, `carve`, `undelete`, and `recover` subcommands with safety checks and zero GUI/FFI dependencies.
- **Native Windows 11 Light Fluent GUI (`gui/`)**:
  - `SUBSYSTEM:WINDOWS` `x86-64` desktop executable powered by Blood's native D3D12 + DirectWrite + DirectComposition + Win32 host (`pkg/ui` and `pkg/ui.desktop`).
  - Four tabs (*Origine e Partizioni*, *Recupero Dati*, *Clona Disco*, *Risultati*), native file/folder/save dialogs, Explorer reveal, persistent background worker thread, live Windows 11 Blue (`#0067C0`) progress bar and toggle switches, rounded semantic pill badges, and embedded multi-resolution `.ico` + `48×48` RGBA sidebar icon.
- **Verification & documentation**:
  - 41 passing tests across `core`, `cli`, and `gui`, including headless `ui.lint_layout` (`0` findings), WCAG Light `ui.lint_contrast` (`4.5:1` text / `3.0:1` UI, `0` findings) at `1180×760` and `940×620`, and `MemFs` / `ui.desktop.Host.Memory` click-path tests.
  - Real-engine rendered UI screenshots and animated walkthrough GIF in `docs/screenshots/`.
  - Open-source governance files, GitHub issue/PR templates, CI workflow, and dual-platform release workflow.

### Fixed
- Declared `xmlns:bloodcovery="urn:bloodcovery:dfxml:1"` on the root `<dfxml>` element so generated `report.dfxml` files parse strictly in standard XML parsers.
- Placed active recovery progress card above the fold, converted status tags to filled rounded pill containers, and replaced kit switch accents with Bloodcovery's Windows 11 blue (`#0067C0`).
