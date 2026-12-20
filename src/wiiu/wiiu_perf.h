/*
 * wiiu_perf.h - tiny profiler for the Wii U port.
 * Every few seconds a line like this is written to logs/hypseus.log:
 *   PERF 3.0s | decode 61.2 fps (mpeg2 92% core2) io 3% | shown 28.1 fps ...
 */
#ifndef WIIU_PERF_H
#define WIIU_PERF_H

#include <stdint.h>

enum WiiuPerfId {
    PERF_MPEG2_PARSE = 0, // time inside mpeg2_parse (decoder)
    PERF_IO_READ,         // time reading the .m2v from the SD card
    PERF_DRAW_FRAME,      // pictures the decoder finished
    PERF_PREPARED,        // pictures handed to video (not dropped)
    PERF_CONVERT,         // YUV -> RGBA conversion
    PERF_BLIT,            // main thread vid_blit (upload + render + present)
    PERF_GAME_FRAME,      // whole main-loop iteration (Singe script etc.)
    PERF_COUNT
};

#ifdef __cplusplus
extern "C" {
#endif

uint64_t wiiu_perf_now_us(void);
void wiiu_perf_add(int id, uint64_t us);   // adds time and +1 to the count
void wiiu_perf_report_if_due(void);        // call from the main thread

#ifdef __cplusplus
}
#endif

#endif
