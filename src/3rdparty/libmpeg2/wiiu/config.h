/* libmpeg2 config.h for Wii U (CafeOS, PowerPC 750 "Espresso", big-endian).
 * Hand written: the Wii U build compiles libmpeg2 with CMake instead of autotools.
 * Espresso has no AltiVec, so no ARCH_PPC acceleration is enabled. */
#define HAVE_BUILTIN_EXPECT 1
#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_UNISTD_H 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_SYS_TIME_H 1
#define HAVE_TIME_H 1
#define SIZEOF_CHAR 1
#define SIZEOF_SHORT 2
#define SIZEOF_INT 4
#define SIZEOF_LONG 4
#define SIZEOF_VOIDP 4
#define STDC_HEADERS 1
#define WORDS_BIGENDIAN 1
#define PACKAGE "mpeg2dec"
#define VERSION "0.5.1"
#define restrict __restrict
