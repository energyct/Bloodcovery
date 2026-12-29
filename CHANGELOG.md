# Changelog

All notable changes to **Bloodcovery** (data recovery, damaged-disk imaging, and file carving suite in Blood) will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.2.2] - 2026-12-29

### Added
- **Real OS drive and volume detection** replacing hardcoded Quick Access chips:
  - **Windows GUI (`gui/win/drives_win.c`, `gui/drives.blood`)**: strictly read-only Win32 enumeration querying `\\.\PhysicalDrive0..31` (`IOCTL_STORAGE_QUERY_PROPERTY`, `IOCTL_DISK_GET_LENGTH_INFO`, `IOCTL_DISK_GET_DRIVE_GEOMETRY_EX`) and mounted/RAW logical volumes (`GetLogicalDrives`, `GetVolumeInformationW`, `GetDiskFreeSpaceExW`), showing real vendor/model names, USB/Disk/Vol badges, exact capacities, and `Admin` badges when elevation is needed (even without Administrator).
  - **Linux & pure-Blood fallback (`core/source/drives.blood`, zero FFI)**: reads `/sys/block` (filtering out virtual `loop`/`ram`/`zram`/`fd`/`nbd`/`sr` and zero-size devices), combines `vendor`/`model`, checks read-only openability, and provides `parse_drive_lines` plus a pure-Blood Windows `std.sys.Fs` fallback.
  - **CLI `drives` subcommand (`cli/main.blood`)**: lists real attached disks and volumes with kind, size, access level, and sanitized model/label.
  - **GUI Detected Drives list & Refresh button**: replaces static chip rows with clickable live drive rows and a localized **Refresh** button across all 8 languages (`en`, `es`, `fr`, `de`, `it`, `pt`, `ru`, `tr`).
- Expanded test suite to **58 tests** covering `parse_drive_lines`, `enumerate_linux_sysblock`, `bloodcovery drives`, empty `initial_state()` drives, and 8-language layout/WCAG contrast lints on live drive rows.

## [0.2.1] - 2026-12-29

### Security
- Hardened `check_safe_output` with lexical path canonicalization (`canonicalize_lex`), Windows extended-length/NT prefix parsing (`\\.\`, `\\?\`, `\??\`), physical drive detection, Linux whole-disk vs. partition base matching, and non-ASCII UTF-8 preservation.
- Hardened `sanitize_segment` to strip BiDi/zero-width/BOM characters, repeatedly trim trailing dots and spaces, cap filenames at 200 UTF-8-safe bytes, and neutralize Windows reserved device names (`CON`, `PRN`, `AUX`, `NUL`, `COM0`-`9`, `LPT0`-`9`, `CONIN$`, `CONOUT$`, `CLOCK$`).
- Added overflow-checked arithmetic (`checked_add`, `checked_mul`), extent/indirect walk budgets and cycle detection in ext4, interval merge/binary-search overlap checking in NTFS, bounded LFN/chain loops and `max_cluster` validation in FAT32, and strict GPT header size/range checks.
- Hardened GitHub Actions workflows (`ci.yml`, `release.yml`) with pinned commit SHAs, least-privilege permissions, verified Blood `0.0.26` SHA-256 download, safe env-var tag handling, and deterministic Linux `xwin` cross-compilation (`x86_64-pc-windows-msvc-clang`, `setup_xwin.sh`, `verify_win_pe.py`).
- Hardened `installer/Bloodcovery.iss` to allowlist `ActiveLanguage`, preserve existing `settings.json`, write ASCII JSON safely via `SaveStringToFile`, and use `BrazilianPortuguese.isl`.

### Fixed
- **Core recovery & forensic accuracy**: fixed ext4 `guess_ext` output (`".${k.ext()}"`), NTFS negative `spc_raw` cluster size decoding and resident/compressed/encrypted handling, cancelled Pass-2 clone bad-sector accounting and `.map.json` export (`cancelled: true`), MP4/MP3 boundary `.NeedMore` + `finalize_eof`, `gzip` step size, `BadMap.merge_from` across undelete and carving, collision-safe saves (`_1`..`_9999`), lossy XML escaping in DFXML (`<bloodcovery:cancelled>`, `<bloodcovery:dry_run>`), and CLI upfront `--format`/`--fs`/`--partition`/`--map` validation plus terminal output sanitization.
- **GUI, accessibility & i18n**: fixed dry-run status reporting (`msg_recover_dry_ok`, `"warn"` banner, results warning note), `last_export_dfxml` coupling, busy guards on mutation actions, `SourceChanged` handling, worker channel disconnect recovery, UTF-8 search lowering, language picker cancel (`CancelLanguagePicker`), WCAG 2.2 AA contrast for borders/switches/progress track/danger pressed state, `banner` close hit target, and grammar/terminology across ES/FR/DE/IT/PT/RU/TR.
- Updated `bug_report.yml` version placeholder to `v0.2.1` and expanded `.gitignore` secret/scratch patterns.

### Added
- Expanded headless test suite to **54 tests** covering path-safety canonicalization, `BadMap.overlaps`/`merge_from`, cancelled Pass-2 imaging maps, ext4/NTFS/FAT32/sanitizer regressions, MP4/MP3 EOF finalization, zero scanner options, DFXML flags, CLI upfront validation, GUI `SourceChanged` busy guards, UTF-8 search, dry-run/DFXML decoupling, language picker cancellation, and 8-language `ui.lint_layout` / WCAG contrast checks across `warn`/`danger` banners, dry-run, and semantic badges.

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
