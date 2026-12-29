/* Native Windows hardware drive and volume enumerator for Bloodcovery GUI.
 * Strictly read-only: queries StorageDeviceProperty, disk length/geometry,
 * GetLogicalDrives, GetVolumeInformationW, and GetDiskFreeSpaceExW.
 * Writes bounded UTF-8 TSV lines: path\tkind\tsize_bytes\tneeds_admin\tlabel\n
 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <winioctl.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t *buf;
    size_t cap;
    size_t pos;
} out_buf_t;

static void ob_push_bytes(out_buf_t *ob, const char *s, size_t n) {
    if (ob->pos >= ob->cap || n == 0) {
        return;
    }
    size_t avail = ob->cap - ob->pos;
    if (n > avail) {
        n = avail;
    }
    memcpy(ob->buf + ob->pos, s, n);
    ob->pos += n;
}

static void ob_push_cstr(out_buf_t *ob, const char *s) {
    if (s != NULL) {
        ob_push_bytes(ob, s, strlen(s));
    }
}

static void ob_push_sanitized(out_buf_t *ob, const char *s) {
    if (s == NULL) {
        return;
    }
    size_t start = ob->pos;
    bool prev_space = false;
    bool emitted = false;
    for (const unsigned char *p = (const unsigned char *)s; *p != 0; p++) {
        unsigned char c = *p;
        if (c <= 0x20u || c == 0x7Fu) {
            if (emitted && !prev_space) {
                char sp = ' ';
                ob_push_bytes(ob, &sp, 1);
                prev_space = true;
            }
        } else {
            char ch = (char)c;
            ob_push_bytes(ob, &ch, 1);
            prev_space = false;
            emitted = true;
        }
    }
    while (ob->pos > start && ob->buf[ob->pos - 1] == (uint8_t)' ') {
        ob->pos--;
    }
}

static void ob_push_u64(out_buf_t *ob, uint64_t val) {
    char tmp[32];
    int n = snprintf(tmp, sizeof(tmp), "%llu", (unsigned long long)val);
    if (n > 0) {
        ob_push_bytes(ob, tmp, (size_t)n);
    }
}

static void trim_ascii_copy(char *dst, size_t dst_cap, const uint8_t *base, size_t total_len, DWORD offset) {
    dst[0] = '\0';
    if (offset == 0 || (size_t)offset >= total_len || dst_cap < 2) {
        return;
    }
    size_t i = (size_t)offset;
    while (i < total_len && base[i] != 0 && (base[i] <= 0x20u || base[i] == 0x7Fu)) {
        i++;
    }
    size_t out = 0;
    bool prev_space = false;
    while (i < total_len && base[i] != 0 && out + 1 < dst_cap) {
        uint8_t c = base[i++];
        if (c < 0x20u || c == 0x7Fu) {
            c = ' ';
        }
        if (c == ' ') {
            if (out > 0 && !prev_space) {
                dst[out++] = ' ';
                prev_space = true;
            }
        } else {
            dst[out++] = (char)c;
            prev_space = false;
        }
    }
    while (out > 0 && dst[out - 1] == ' ') {
        out--;
    }
    dst[out] = '\0';
}

static bool ascii_starts_with_ci(const char *haystack, const char *prefix) {
    while (*prefix != '\0') {
        unsigned char a = (unsigned char)*haystack;
        unsigned char b = (unsigned char)*prefix;
        if (a == '\0') {
            return false;
        }
        if (a >= 'A' && a <= 'Z') a = (unsigned char)(a + 32u);
        if (b >= 'A' && b <= 'Z') b = (unsigned char)(b + 32u);
        if (a != b) {
            return false;
        }
        haystack++;
        prefix++;
    }
    return true;
}

static uint64_t query_handle_length(HANDLE h) {
    GET_LENGTH_INFORMATION len_info;
    DWORD returned = 0;
    if (DeviceIoControl(
            h,
            IOCTL_DISK_GET_LENGTH_INFO,
            NULL,
            0,
            &len_info,
            (DWORD)sizeof(len_info),
            &returned,
            NULL)) {
        if (len_info.Length.QuadPart > 0) {
            return (uint64_t)len_info.Length.QuadPart;
        }
    }
    DISK_GEOMETRY_EX geom;
    returned = 0;
    if (DeviceIoControl(
            h,
            IOCTL_DISK_GET_DRIVE_GEOMETRY_EX,
            NULL,
            0,
            &geom,
            (DWORD)sizeof(geom),
            &returned,
            NULL)) {
        if (geom.DiskSize.QuadPart > 0) {
            return (uint64_t)geom.DiskSize.QuadPart;
        }
    }
    return 0;
}

static void query_storage_props(HANDLE h, char *model_out, size_t model_cap, bool *is_removable) {
    model_out[0] = '\0';
    *is_removable = false;

    STORAGE_PROPERTY_QUERY query;
    memset(&query, 0, sizeof(query));
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;

    uint8_t raw[1024];
    memset(raw, 0, sizeof(raw));
    DWORD returned = 0;
    if (!DeviceIoControl(
            h,
            IOCTL_STORAGE_QUERY_PROPERTY,
            &query,
            (DWORD)sizeof(query),
            raw,
            (DWORD)sizeof(raw),
            &returned,
            NULL)) {
        return;
    }
    if (returned < (DWORD)sizeof(STORAGE_DEVICE_DESCRIPTOR)) {
        return;
    }
    const STORAGE_DEVICE_DESCRIPTOR *desc = (const STORAGE_DEVICE_DESCRIPTOR *)raw;
    size_t valid_len = (size_t)returned;
    if (desc->Size > 0 && (size_t)desc->Size < valid_len) {
        valid_len = (size_t)desc->Size;
    }
    if (desc->RemovableMedia ||
        desc->BusType == BusTypeUsb ||
        desc->BusType == BusTypeSd ||
        desc->BusType == BusTypeMmc) {
        *is_removable = true;
    }
    char vendor[128];
    char product[128];
    trim_ascii_copy(vendor, sizeof(vendor), raw, valid_len, desc->VendorIdOffset);
    trim_ascii_copy(product, sizeof(product), raw, valid_len, desc->ProductIdOffset);

    if (vendor[0] != '\0' && product[0] != '\0') {
        if (ascii_starts_with_ci(product, vendor)) {
            snprintf(model_out, model_cap, "%s", product);
        } else {
            snprintf(model_out, model_cap, "%s %s", vendor, product);
        }
    } else if (product[0] != '\0') {
        snprintf(model_out, model_cap, "%s", product);
    } else if (vendor[0] != '\0') {
        snprintf(model_out, model_cap, "%s", vendor);
    }
}

static void emit_drive_line(
    out_buf_t *ob,
    const char *path,
    const char *kind,
    uint64_t size_bytes,
    bool needs_admin,
    const char *label
) {
    /* Ensure enough headroom for a complete line so we never truncate mid-record. */
    size_t need = strlen(path) + strlen(kind) + strlen(label) + 48u;
    if (need > ob->cap || ob->pos > ob->cap - need) {
        return;
    }
    ob_push_cstr(ob, path);
    ob_push_cstr(ob, "\t");
    ob_push_cstr(ob, kind);
    ob_push_cstr(ob, "\t");
    ob_push_u64(ob, size_bytes);
    ob_push_cstr(ob, "\t");
    ob_push_cstr(ob, needs_admin ? "1" : "0");
    ob_push_cstr(ob, "\t");
    ob_push_sanitized(ob, label);
    ob_push_cstr(ob, "\n");
}

static void enumerate_physical_drives(out_buf_t *ob) {
    for (int idx = 0; idx < 32; idx++) {
        WCHAR wpath[48];
        char apath[48];
        swprintf(wpath, 48, L"\\\\.\\PhysicalDrive%d", idx);
        snprintf(apath, sizeof(apath), "\\\\.\\PhysicalDrive%d", idx);

        bool needs_admin = false;
        HANDLE h = CreateFileW(
            wpath,
            GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            NULL,
            OPEN_EXISTING,
            0,
            NULL
        );
        if (h == INVALID_HANDLE_VALUE) {
            DWORD err = GetLastError();
            if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
                continue;
            }
            needs_admin = true;
            h = CreateFileW(
                wpath,
                0,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                NULL,
                OPEN_EXISTING,
                0,
                NULL
            );
            if (h == INVALID_HANDLE_VALUE) {
                DWORD err2 = GetLastError();
                if (err2 == ERROR_ACCESS_DENIED) {
                    emit_drive_line(ob, apath, "physical", 0, true, "");
                }
                continue;
            }
        }

        char model[192];
        bool is_rem = false;
        query_storage_props(h, model, sizeof(model), &is_rem);
        uint64_t size_bytes = query_handle_length(h);
        CloseHandle(h);

        /* Skip empty removable card-reader slots with no inserted media. */
        if (is_rem && size_bytes == 0 && !needs_admin) {
            continue;
        }
        emit_drive_line(ob, apath, is_rem ? "removable" : "physical", size_bytes, needs_admin, model);
    }
}

static void wchar_to_utf8(const WCHAR *src, char *dst, size_t dst_cap) {
    dst[0] = '\0';
    if (src == NULL || src[0] == L'\0' || dst_cap < 2) {
        return;
    }
    int n = WideCharToMultiByte(CP_UTF8, 0, src, -1, dst, (int)dst_cap, NULL, NULL);
    if (n <= 0) {
        dst[0] = '\0';
    }
}

static void enumerate_logical_volumes(out_buf_t *ob) {
    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if ((mask & (1u << i)) == 0) {
            continue;
        }
        WCHAR root[4] = { (WCHAR)(L'A' + i), L':', L'\\', L'\0' };
        UINT dtype = GetDriveTypeW(root);
        if (dtype != DRIVE_FIXED && dtype != DRIVE_REMOVABLE) {
            continue;
        }
        const char *kind = (dtype == DRIVE_REMOVABLE) ? "removable" : "fixed";

        WCHAR vol_w[128];
        WCHAR fs_w[64];
        vol_w[0] = L'\0';
        fs_w[0] = L'\0';
        BOOL has_vol = GetVolumeInformationW(
            root,
            vol_w,
            (DWORD)(sizeof(vol_w) / sizeof(vol_w[0])),
            NULL,
            NULL,
            NULL,
            fs_w,
            (DWORD)(sizeof(fs_w) / sizeof(fs_w[0]))
        );

        ULARGE_INTEGER total_bytes;
        total_bytes.QuadPart = 0;
        BOOL has_space = GetDiskFreeSpaceExW(root, NULL, &total_bytes, NULL);
        uint64_t size_bytes = has_space ? (uint64_t)total_bytes.QuadPart : 0;

        WCHAR dev_w[16] = { L'\\', L'\\', L'.', L'\\', (WCHAR)(L'A' + i), L':', L'\0' };
        char dev_a[16];
        snprintf(dev_a, sizeof(dev_a), "\\\\.\\%c:", 'A' + i);

        bool needs_admin = false;
        HANDLE h = CreateFileW(
            dev_w,
            GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            NULL,
            OPEN_EXISTING,
            0,
            NULL
        );
        if (h == INVALID_HANDLE_VALUE) {
            needs_admin = true;
            h = CreateFileW(
                dev_w,
                0,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                NULL,
                OPEN_EXISTING,
                0,
                NULL
            );
        }
        if (h != INVALID_HANDLE_VALUE) {
            if (size_bytes == 0) {
                size_bytes = query_handle_length(h);
            }
            CloseHandle(h);
        }

        /* Skip empty removable card readers with no media inserted. */
        if (dtype == DRIVE_REMOVABLE && !has_vol && !has_space && size_bytes == 0) {
            continue;
        }

        char vol_utf8[256];
        char fs_utf8[96];
        wchar_to_utf8(vol_w, vol_utf8, sizeof(vol_utf8));
        wchar_to_utf8(fs_w, fs_utf8, sizeof(fs_utf8));

        char label[384];
        if (vol_utf8[0] != '\0' && fs_utf8[0] != '\0') {
            snprintf(label, sizeof(label), "%c: %s (%s)", 'A' + i, vol_utf8, fs_utf8);
        } else if (vol_utf8[0] != '\0') {
            snprintf(label, sizeof(label), "%c: %s", 'A' + i, vol_utf8);
        } else if (fs_utf8[0] != '\0') {
            snprintf(label, sizeof(label), "%c: (%s)", 'A' + i, fs_utf8);
        } else {
            snprintf(label, sizeof(label), "%c: (RAW)", 'A' + i);
        }

        emit_drive_line(ob, dev_a, kind, size_bytes, needs_admin, label);
    }
}

int64_t bloodcovery_win_enumerate_drives(uint8_t *out, uint64_t out_cap) {
    if (out == NULL || out_cap == 0) {
        return -1;
    }
    out_buf_t ob;
    ob.buf = out;
    ob.cap = (size_t)out_cap;
    ob.pos = 0;

    enumerate_physical_drives(&ob);
    enumerate_logical_volumes(&ob);
    return (int64_t)ob.pos;
}
