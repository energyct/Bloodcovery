<div align="center">
  <img src="assets/bloodcovery.png" alt="Bloodcovery App Icon" width="120" height="120" />

  <h1>Bloodcovery</h1>

  <p>
    <strong>Bloodcovery: data recovery, damaged-disk imaging, and file carving suite</strong> — written 100% in Blood with a native Windows 11 Light Fluent GUI (8 languages), multi-language installer, and a zero-FFI Linux CLI.
  </p>

  <p>
    <a href="https://github.com/energyct/Bloodcovery/actions/workflows/ci.yml">
      <img src="https://github.com/energyct/Bloodcovery/actions/workflows/ci.yml/badge.svg" alt="CI Build & Test" />
    </a>
    <a href="LICENSE">
      <img src="https://img.shields.io/badge/license-MIT-blue.svg" alt="License: MIT" />
    </a>
    <img src="https://img.shields.io/badge/Windows-10%2F11%20x64-0067C0.svg" alt="Windows 10/11 x64" />
    <img src="https://img.shields.io/badge/Linux-CLI%20(x64%20%2F%20ARM64)-1A1A1A.svg" alt="Linux CLI (x64 / ARM64)" />
    <img src="https://img.shields.io/badge/Blood-0.0.26-B42318.svg" alt="Blood 0.0.26" />
    <img src="https://img.shields.io/badge/safety-read--only%20%26%20offline-0F6A2F.svg" alt="Read-Only & Offline" />
  </p>

  <p>
    Read-only source access &bull; Same-drive overwrite protection &bull; Zero telemetry &bull; Zero third-party DLLs &bull; 100% Blood
  </p>

  <br />
  <img src="docs/screenshots/bloodcovery-walkthrough.gif" alt="Bloodcovery Windows 11 Light Fluent GUI walkthrough" width="840" />
</div>

---

## Table of Contents

- [Features](#features)
- [Interface Preview](#interface-preview)
- [Platform & Format Compatibility](#platform--format-compatibility)
- [Installation](#installation)
- [Quick Start](#quick-start)
- [Architecture & Workspace Structure](#architecture--workspace-structure)
- [Safety & Forensic Integrity](#safety--forensic-integrity)
- [Building & Running Tests](#building--running-tests)
- [Contributing](#contributing)
- [Acknowledgments](#acknowledgments)
- [License & Disclaimer](#license--disclaimer)

---

## Features

- **Native Windows 11 Light Fluent GUI (`SUBSYSTEM:WINDOWS`)**
  - Four focused tabs: *Source & Partitions*, *Data Recovery*, *Clone Disk*, and *Results*, plus a first-launch **8-language setup screen** and sidebar switcher.
  - Native English default with built-in support for **English (`en`)**, **Español (`es`)**, **Français (`fr`)**, **Deutsch (`de`)**, **Italiano (`it`)**, **Português (`pt`)**, **Русский (`ru`)**, and **Türkçe (`tr`)**.
  - Persists language selection to `%APPDATA%\Bloodcovery\settings.json` (also pre-seeded by the Windows installer and overridable via `BLOODCOVERY_LANG`).
  - Native Win32 Open File, Folder Picker, Save File dialogs, and Explorer Reveal integration via `ui.desktop`.
  - Non-blocking background worker thread with live progress bar (bytes scanned, files found, unreadable bytes), cancellation, and generation-guarded stale-job rejection.
  - Embedded multi-resolution `.ico` (7 PNG frames: `16–256 px`) in PE resource group 1 plus in-app `48×48` RGBA sidebar icon.
- **Two-Pass Damaged-Disk Imager (`image`)**
  - `ddrescue`-style acquisition in read-only mode: Pass 1 reads large sequential blocks (`64 KiB`–`1 MiB`), Pass 2 subdivides failing regions down to sector granularity (`512 B` / `4096 B`) with configurable retries.
  - Writes a companion JSON bad-sector map (`--map`) recording every unreadable byte range.
- **11-Format Structural File Carving (`carve`)**
  - Validates headers, framing, lengths, and checksums rather than blindly slicing between magic bytes:
    **JPEG** (SOS-checked), **PNG** (full IHDR + CRC-32), **PDF** (`%PDF-X.Y`..`%%EOF`), **ZIP / DOCX / XLSX / PPTX / ODT / JAR / APK**, **MP4 / MOV / M4A**, **RIFF (WAV / AVI / WEBP)**, **GIF**, **BMP**, **SQLite3**, **GZIP** (validated via `std.compress.gzip.Decoder`), and **MP3** (ID3v2 + Layer III + ID3v1).
- **Filesystem Undelete (`inspect`, `undelete`)**
  - Parses **GPT** (CRC-32 validated), **MBR**, and raw filesystem volumes.
  - **NTFS**: `$MFT` runlist parsing, USA fixup validation, and live-cluster overlap checks.
  - **FAT32**: deleted directory entry recovery with UTF-16LE Long File Name (LFN) reconstruction.
  - **ext4**: extent-tree traversal and directory slack filename recovery.
- **Unified Forensic Reporting (`recover`)**
  - Runs both undelete and signature carving in a single workflow, outputting formatted **`report.json`** and XML-valid **DFXML 1.0** (`report.dfxml` with `xmlns:bloodcovery="urn:bloodcovery:dfxml:1"`).
  - Computes **SHA-256** hashes for every recovered artifact, supports `--dedup` (skip duplicate carved payloads) and `--dry-run` (scan and hash without writing files).

---

## Interface Preview

<p align="center">
  <img src="docs/screenshots/00-language-setup.png" alt="Bloodcovery first-launch 8-language selector" width="680" />
</p>

| Source & Partitions | Data Recovery (Active Progress) |
|---|---|
| ![Source and Partitions](docs/screenshots/01-source-partitions.png) | ![Data Recovery](docs/screenshots/02-data-recovery.png) |

| Clone Disk (2 Passes) | Recovery Results |
|---|---|
| ![Clone Disk](docs/screenshots/03-clone-disk.png) | ![Recovery Results](docs/screenshots/04-results.png) |

> *Screenshots and the walkthrough GIF were rasterized on Linux directly from Blood's real `ui.engine.encode_gpu` draw lists using `DejaVu Sans` / `DejaVu Sans Mono` in place of Windows 11 `Segoe UI Variable`, with simulated Windows 11 window chrome.*

---

## Platform & Format Compatibility

| Component | Details |
| :--- | :--- |
| **Windows GUI** | Windows 10 / 11 `x86-64` (`PE32+`, `SUBSYSTEM:WINDOWS`, Direct3D 12 + DirectWrite + DirectComposition + Win32) |
| **Windows Runtime** | Windows system DLLs only + `VCRUNTIME140.dll` (*Microsoft Visual C++ Redistributable x64*); zero third-party DLLs |
| **Windows Raw Disk Access** | Run as **Administrator** to open `\\.\PhysicalDriveN` or raw volume paths (disk images need no elevation) |
| **Linux CLI** | `x86-64` and `ARM64` (`glibc 2.27+`), pure Blood executable with zero GUI or FFI dependencies |
| **Partition Tables** | GPT (CRC-32 validated), MBR, raw single-volume images |
| **Filesystems (Undelete)** | NTFS, FAT32, ext4 |
| **Carved Formats (11)** | JPEG, PNG, PDF, ZIP/Office/JAR/APK, MP4/MOV/M4A, RIFF (WAV/AVI/WEBP), GIF, BMP, SQLite3, GZIP, MP3 |
| **Report Formats** | Indented JSON (`report.json`) & DFXML 1.0 (`report.dfxml`), bad-sector map JSON (`*.map.json`) |
| **Languages (GUI & Installer)** | English (native default), Español, Français, Deutsch, Italiano, Português, Русский, Türkçe |
| **Toolchain** | Blood `0.0.26` + Clang 16+ / LLD (baseline `BLOOD_CPU=x86-64`, no AVX2 required) |

---

## Installation

### Option A — Download Prebuilt Binaries

1. Download the binary for your platform from [**Releases**](https://github.com/energyct/Bloodcovery/releases):
   - **Windows Installer (`x86-64` GUI, recommended):** `Bloodcovery-Setup-x64.exe` — prompts you to pick one of 8 languages during setup and pre-configures Bloodcovery automatically.
   - **Windows Portable (`x86-64` GUI):** `Bloodcovery-windows-x64.exe` — displays an in-app 8-language chooser on first launch.
   - **Linux (`x86-64` CLI):** `bloodcovery-linux-x64` *(built automatically by CI)*
   - **Linux (`ARM64` CLI):** `bloodcovery-linux-arm64` *(attached when provided for ARM64 releases)*
2. Verify the download against `SHA256SUMS.txt`.
3. On Windows, run `Bloodcovery-Setup-x64.exe` (recommended) or launch the portable `Bloodcovery-windows-x64.exe` (**Run as Administrator** if reading physical drives like `\\.\PhysicalDrive1`). If Windows reports a missing `VCRUNTIME140.dll`, install the latest *Microsoft Visual C++ Redistributable (x64)*.
4. On Linux, mark the binary executable:
   ```bash
   chmod +x bloodcovery-linux-x64
   ```

### Option B — Build from Source

Requires [Blood `0.0.26`](https://github.com/anomalyco/blood/releases/tag/v0.0.26) and Clang 16+ (`clang`, `lld`).

```bash
git clone https://github.com/energyct/Bloodcovery.git
cd Bloodcovery

# Linux CLI (set BLOOD_CPU=generic on older ARM64 CPUs such as Raspberry Pi 4)
BLOOD_CPU=x86-64 blood build bloodcovery.main --release -o dist/bloodcovery-linux-x64

# Windows x64 GUI — cross-compile from Linux via xwin (used by CI)
.github/scripts/setup_xwin.sh /tmp/xwin/sdk
BLOOD_CC="$PWD/.github/scripts/x86_64-pc-windows-msvc-clang" BLOOD_CPU=x86-64 \
  XWIN_SDK_DIR=/tmp/xwin/sdk VCToolsInstallDir=/tmp/xwin/sdk/crt \
  WindowsSdkDir=/tmp/xwin/sdk/sdk UniversalCRTSdkDir=/tmp/xwin/sdk/sdk \
  WindowsSDKVersion=10.0.26100.0 UCRTVersion=10.0.26100.0 \
  blood build bloodcovery.gui.main --release --target windows-x64 -o dist/Bloodcovery-windows-x64.exe

# Windows x64 GUI — native Windows (pin BLOOD_CC if MinGW clang is also on PATH)
BLOOD_CC="C:\Program Files\LLVM\bin\clang.exe" BLOOD_CPU=x86-64 \
  blood build bloodcovery.gui.main --release --target windows-x64 -o dist/Bloodcovery-windows-x64.exe
```

---

## Quick Start

### Windows GUI

1. Choose your preferred language during installation (with `Bloodcovery-Setup-x64.exe`) or on first launch (portable `Bloodcovery-windows-x64.exe`). You can switch languages anytime via the **Language** button in the sidebar.
2. Open **Source & Partitions**, pick a disk image (`.img`, `.dd`, `.raw`) or a physical drive shortcut, and click **Inspect source**.
3. Switch to **Data Recovery**, choose a recovery mode (*Full*, *Deleted files*, or *Carve only*), select a destination folder on a **different drive**, and click **Start recovery**.
4. If a drive has physical read errors, use **Clone Disk (2 passes)** first to clone healthy blocks into an `.img` file with a `.map.json` bad-sector map, then click **Use this image as source**.
5. Inspect recovered files, confidence labels, and SHA-256 hashes in **Results**, and open the output folder or JSON/DFXML reports directly in File Explorer.

### Linux CLI

Always write output to a **different drive** than the source device or image:

```bash
# 1. Inspect partitions and filesystems (read-only)
./bloodcovery-linux-x64 inspect disk.img

# 2. Clone a failing disk in two passes with a bad-sector JSON map
./bloodcovery-linux-x64 image /dev/sdb /mnt/backup/clone.img --map /mnt/backup/clone.map.json

# 3. Run signature-based file carving with SHA-256 deduplication
./bloodcovery-linux-x64 carve disk.img -o /mnt/backup/carved --types all --dedup

# 4. Run deleted-file recovery only (NTFS / FAT32 / ext4)
./bloodcovery-linux-x64 undelete disk.img -o /mnt/backup/undeleted

# 5. Run full recovery (undelete + carve) with JSON and DFXML 1.0 reports
./bloodcovery-linux-x64 recover disk.img -o /mnt/backup/recovered --format both
```

Run `./bloodcovery-linux-x64 <COMMAND> --help` for all options (`--sector`, `--retries`, `--dry-run`, `--dedup`, `--offset`, `--size`, `--force`).

---

## Architecture & Workspace Structure

```text
Bloodcovery/
├── workspace.blood              # 3-member Blood workspace: core, cli, gui
├── package.lock                 # Locked dependencies (12 packages for gui)
├── assets/
│   ├── bloodcovery.png          # Source icon (1024×1024 RGBA)
│   └── bloodcovery.ico          # Multi-resolution Windows icon (7 PNG frames)
├── core/                        # bloodcovery.core (pure Blood, zero FFI)
│   ├── source/                  # Read-only RawDisk service, real drive enumerator, BadMap, JobControl
│   ├── imager/                  # Two-pass ddrescue-style disk cloner
│   ├── carve/                   # 11 structural file carvers
│   ├── scanner/                 # Bad-sector-resilient scanner, SHA-256, dedup
│   ├── fs/                      # GPT/MBR parser + NTFS, FAT32, ext4 undelete
│   └── report/                  # Pretty JSON & DFXML 1.0 encoders
├── cli/                         # bloodcovery (Linux / cross-platform CLI)
│   ├── main.blood
│   └── main_tests.blood
├── gui/                         # bloodcovery.gui (native Windows 11 Light Fluent GUI)
│   ├── assets/bloodcovery.ico   # Embedded PE group-1 icon
│   ├── drives.blood             # WinDriveSys bridge to real attached disks & volumes
│   ├── drives_stub.c            # Non-Windows stub (Linux uses core pure-Blood /sys/block)
│   ├── win/drives_win.c         # Read-only Win32 hardware & volume enumerator
│   ├── icon_data.blood          # Deflate-compressed 48×48 RGBA in-app brand icon
│   ├── i18n.blood               # Lang enum, locale parser, dynamic message helpers
│   ├── i18n_data.blood          # Static UI copy tables for 8 languages
│   ├── settings.blood           # Persistent settings.json + BLOODCOVERY_LANG override
│   ├── theme.blood              # Windows 11 Light Fluent palette, pills, switches, progress bar
│   ├── state.blood              # AppState, Msg, safety guards, anti-race job generation
│   ├── worker.blood             # Background inspection, recovery, and imaging runner
│   ├── view.blood               # Language setup screen & 4-tab layout
│   ├── main.blood               # ui.app.Runner loop & persistent worker channel
│   └── gui_tests.blood          # Headless 8-language layout/WCAG lint & click-path tests
├── installer/
│   └── Bloodcovery.iss          # Inno Setup 6 multi-language Windows installer script
├── docs/screenshots/            # Rendered UI screenshots and walkthrough GIF
└── .github/                     # Issue/PR templates, CI/Release workflows, and scripts/
```

**Recovery Pipeline:**
`RawDisk (read-only)` → `detect_size` → `GPT/MBR/Raw Inspection` → `Two-Pass Imager (optional)` → `NTFS/FAT32/ext4 Undelete` + `11-Format Structural Carving` → `SHA-256 & Dedup` → `report.json` + `report.dfxml`

---

## Safety & Forensic Integrity

| Guarantee | Implementation |
| :--- | :--- |
| **Read-only source access** | `RawDisk` opens sources strictly with `.Read`; write calls do not exist on source handles |
| **Same-drive overwrite refusal** | Both CLI and GUI block recovery/imaging when output resolves to the same drive as the source |
| **Bad-sector resilience** | Unreadable sectors are retried, recorded in `BadMap`, zero-padded in clones, and exported to JSON/DFXML |
| **Pure-Blood zero-FFI core** | `core/package.blood` declares `caps: [.Fs]` only — no FFI, no unsafe code, deterministic `MemFs` testing |
| **Zero network / telemetry** | Completely offline; zero analytics, zero external servers, zero third-party DLLs |
| **Verification by hash** | SHA-256 computed for every recovered item with optional content deduplication (`--dedup`) |

See [`SECURITY.md`](SECURITY.md) for data-handling guidance and vulnerability reporting.

---

## Building & Running Tests

Run checks, linting, and the full 58-test suite across `core`, `cli`, and `gui`:

```bash
export PATH="$HOME/.blood/bin:$PATH"
BLOOD_CPU=x86-64 blood check
BLOOD_CPU=x86-64 blood lint
BLOOD_CPU=x86-64 blood test --all-reaching
```

*(On older ARM64 CPUs such as Raspberry Pi 4, use `BLOOD_CPU=generic` and `BLOOD_CC=clang-19`.)*

Test coverage includes:
- Read-only `RawDisk`, `BadMap` merging, `detect_size`, and cancellation (`core/source`)
- Two-pass cloning with simulated unreadable sectors (`core/imager`)
- All 11 structural carvers, bad-sector skipping, SHA-256 hashing, and deduplication (`core/carve`, `core/scanner`)
- GPT/MBR parsing, NTFS `$MFT`/USA/cluster-overlap, FAT32 LFN, and ext4 extents (`core/fs`)
- Pretty JSON roundtrips and XML-escaped DFXML 1.0 (`core/report`)
- Embedded `48×48` icon decoding, headless `ui.lint_layout` (`0` findings), WCAG `ui.lint_contrast` Light (`4.5:1` text / `3.0:1` UI, `0` findings) across the language setup screen and all 4 tabs in **all 8 languages** at `1180×760` and `940×620`, `settings.json` / `BLOODCOVERY_LANG` persistence, and end-to-end `MemFs` + `ui.desktop.Host.Memory` click-path tests (`gui/gui_tests.blood`).

> **Live Windows desktop note:** Interactive Windows 10/11 rendering has not yet been executed on physical Windows hardware; automated verification currently covers headless Blood UI layout/WCAG/click-path tests plus PE32+ header, resource, and DLL import inspection.

---

## Contributing

Contributions are welcome! Please read [`CONTRIBUTING.md`](CONTRIBUTING.md) and our [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md) before opening a pull request. See [`CHANGELOG.md`](CHANGELOG.md) for release history.

---

## Acknowledgments

- [**ostafen/digler**](https://github.com/ostafen/digler) (MIT) — inspiration for Bloodcovery's carving and DFXML workflow.
- [**anomalyco/blood**](https://github.com/anomalyco/blood) — the Blood programming language, standard library, and native `pkg/ui` desktop toolkit.

---

## License & Disclaimer

Licensed under the **MIT License** — see [`LICENSE`](LICENSE) for the full text.

> **Disclaimer:** Bloodcovery is provided as-is without warranty of any kind. Always work on a bit-for-bit clone of a failing drive whenever possible, and **never** write recovered output back to the source disk. Verify critical recovered files independently before deleting or reformatting original media.
