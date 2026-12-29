#!/usr/bin/env python3
"""Verify Windows x64 GUI PE32+ executable headers, embedded resources, and DLL imports."""
import pathlib
import re
import struct
import sys


def main() -> int:
    pe_path = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "dist/Bloodcovery-windows-x64.exe")
    repo_root = pathlib.Path(__file__).resolve().parents[2]
    gui_pkg = repo_root / "gui" / "package.blood"
    pkg_text = gui_pkg.read_text(encoding="utf-8")
    ver_match = re.search(r'version:\s*"([^"]+)"', pkg_text)
    if not ver_match:
        raise SystemExit(f"Could not find version in {gui_pkg}")
    expected_version = ver_match.group(1)

    data = pe_path.read_bytes()
    if len(data) < 64 or data[:2] != b"MZ":
        raise SystemExit(f"{pe_path}: invalid MZ signature")
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if pe_off + 24 > len(data) or data[pe_off : pe_off + 4] != b"PE\x00\x00":
        raise SystemExit(f"{pe_path}: invalid PE signature")

    machine, num_sections, _, _, _, opt_hdr_size, _ = struct.unpack_from("<HHIIIHH", data, pe_off + 4)
    opt_off = pe_off + 24
    if opt_hdr_size < 128 or opt_off + opt_hdr_size + num_sections * 40 > len(data):
        raise SystemExit(f"{pe_path}: truncated PE optional/section headers")
    magic = struct.unpack_from("<H", data, opt_off)[0]
    subsystem = struct.unpack_from("<H", data, opt_off + 68)[0]
    import_rva, import_size = struct.unpack_from("<II", data, opt_off + 112 + 8)

    if machine != 0x8664:
        raise SystemExit(f"{pe_path}: expected machine 0x8664, got {hex(machine)}")
    if magic != 0x20B:
        raise SystemExit(f"{pe_path}: expected PE32+ magic 0x20b, got {hex(magic)}")
    if subsystem != 2:
        raise SystemExit(f"{pe_path}: expected SUBSYSTEM:WINDOWS (2), got {subsystem}")

    sec_off = opt_off + opt_hdr_size
    sections = []
    for i in range(num_sections):
        sec = data[sec_off + i * 40 : sec_off + (i + 1) * 40]
        name = sec[:8].rstrip(b"\x00").decode("ascii", "ignore")
        vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", sec, 8)
        if rptr + rsize > len(data):
            raise SystemExit(f"{pe_path}: section {name!r} extends past EOF")
        sections.append((name, vaddr, vsize, rptr, rsize))

    def rva_to_off(rva: int) -> int:
        for _, vaddr, vsize, rptr, rsize in sections:
            span = max(vsize, rsize)
            if vaddr <= rva < vaddr + span:
                off = rptr + (rva - vaddr)
                if rptr <= off < rptr + rsize and off < len(data):
                    return off
        raise SystemExit(f"{pe_path}: RVA {hex(rva)} not in any mapped raw section")

    rsrc_entries = [s for s in sections if s[0] == ".rsrc"]
    if not rsrc_entries:
        raise SystemExit(f"{pe_path}: missing .rsrc section")
    _, _, _, rsrc_raw, rsrc_sz = rsrc_entries[0]
    if rsrc_raw + rsrc_sz > len(data):
        raise SystemExit(f"{pe_path}: .rsrc section truncated")
    rsrc = data[rsrc_raw : rsrc_raw + rsrc_sz]

    png_cnt = rsrc.count(b"\x89PNG\r\n\x1a\n")
    if png_cnt != 7:
        raise SystemExit(f"{pe_path}: expected 7 PNG icon frames in .rsrc, got {png_cnt}")
    for needle in ("Bloodcovery", "Data recovery, two-pass disk imaging", expected_version):
        if needle.encode("utf-16le") not in rsrc:
            raise SystemExit(f"{pe_path}: missing UTF-16LE string {needle!r} in .rsrc")

    if import_rva == 0 or import_size < 20:
        raise SystemExit(f"{pe_path}: empty or truncated import table")
    imp_off = rva_to_off(import_rva)
    imp_end = min(len(data), imp_off + import_size)
    dlls = []
    for _ in range(512):
        if imp_off + 20 > imp_end:
            raise SystemExit(f"{pe_path}: import descriptor table overruns import_size")
        oft, _, _, name_rva, ft = struct.unpack_from("<IIIII", data, imp_off)
        if oft == 0 and name_rva == 0 and ft == 0:
            break
        off = rva_to_off(name_rva)
        end = data.index(b"\x00", off)
        dlls.append(data[off:end].decode("ascii"))
        imp_off += 20
    else:
        raise SystemExit(f"{pe_path}: too many import descriptors (> 512)")

    if len(dlls) < 15:
        raise SystemExit(f"{pe_path}: expected at least 15 DLL imports, got {len(dlls)}: {dlls}")
    bad_prefixes = ("libgcc", "libwinpthread", "libstdc++", "msys-", "cygwin")
    bad_dlls = [d for d in dlls if d.lower().startswith(bad_prefixes)]
    if bad_dlls:
        raise SystemExit(f"{pe_path}: unexpected non-MSVC/MinGW DLL imports: {bad_dlls}")

    print(
        f"PE32+_OK path={pe_path} size={len(data)} machine={hex(machine)} "
        f"magic={hex(magic)} subsystem={subsystem} png_icons={png_cnt} "
        f"version={expected_version} dlls={len(dlls)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
