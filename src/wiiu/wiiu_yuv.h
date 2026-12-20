/*
 * wiiu_yuv.h - fast YV12 -> RGBA8888 conversion for the Wii U.
 *
 * The Wii U SDL2 renderer has no YUV texture support, so SDL would convert
 * every video frame in software on the main thread. We do the conversion
 * ourselves in the VLDP (video decoder) thread instead, with integer lookup
 * tables, and only upload a ready RGBA frame from the main thread.
 */
#ifndef WIIU_YUV_H
#define WIIU_YUV_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Converts a 4:2:0 frame (BT.601, limited range) into packed RGBA8888
 * (0xRRGGBBAA words, alpha = 0xFF). width and height must be even. */
void wiiu_yuv420_to_rgba(const uint8_t *Y, const uint8_t *U, const uint8_t *V,
                         int ypitch, int upitch, int vpitch,
                         uint32_t *dst, int dstpitch_px, int width, int height);

/* Pins the calling thread to one CPU core (0, 1 or 2). */
void wiiu_pin_current_thread(int core);

#ifdef __cplusplus
}
#endif

#endif
