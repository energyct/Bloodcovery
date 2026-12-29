# Security Policy

## Supported Versions

| Version | Supported |
| ------- | --------- |
| 0.2.x   | Yes       |
| 0.1.x   | No        |

## Data-Safety & Security Architecture

Bloodcovery is designed to handle fragile and untrusted storage media safely:

- **Read-only source handles**: The `RawDisk` service opens source drives and disk images strictly in `.Read` mode.
- **Same-drive overwrite guard**: Both CLI and GUI refuse to write recovered files or cloned images to the same drive as the source unless the user explicitly passes `--force` on the CLI.
- **Bounds-checked binary parsing**: Partition tables, NTFS `$MFT` records, FAT32 directory chains, ext4 extent trees, and all 11 file carvers validate offsets, lengths, and checksums before allocating or writing output.
- **Offline & zero telemetry**: No network access, no cloud services, no analytics, and zero third-party DLL dependencies.
- **Pure-Blood recovery engine**: `core/` contains zero FFI bindings and zero unsafe memory operations.

## Reporting a Vulnerability

If you discover a security vulnerability (such as a parser crash, out-of-bounds read, path traversal during undelete extraction, or safety-check bypass):

1. **Do NOT open a public GitHub issue.**
2. Use **GitHub Private Vulnerability Reporting** under the repository's **Security** tab (`Security → Report a vulnerability`).
3. Include reproduction steps, affected version/commit, and (if possible) a minimal synthetic test fixture.

## What Never to Post Publicly

When filing bugs or discussions, **never upload or paste**:
- Real disk images or partitions containing personal or confidential data
- Raw `$MFT` dumps or directory listings containing private filenames
- Recovered documents, photos, databases, or credentials
- Local host paths containing private usernames or secrets
