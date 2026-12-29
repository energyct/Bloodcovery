/* Non-Windows stub for Bloodcovery GUI drive enumerator FFI.
 * Linux enumerates /sys/block in pure Blood via core/source/drives.blood.
 */
#include <stdint.h>

int64_t bloodcovery_win_enumerate_drives(uint8_t *out, uint64_t out_cap) {
    (void)out;
    (void)out_cap;
    return -1;
}
