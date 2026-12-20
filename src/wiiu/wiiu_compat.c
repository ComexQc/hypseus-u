/*
 * wiiu_compat.c - small POSIX shims missing from wut's newlib.
 * Part of the Hypseus U (Wii U) port.
 */
#include <sys/types.h>
#include <sys/stat.h>

/* The Wii U SD card (FAT32) has no permission bits: umask is a no-op. */
mode_t umask(mode_t mask)
{
    (void)mask;
    return 022;
}
