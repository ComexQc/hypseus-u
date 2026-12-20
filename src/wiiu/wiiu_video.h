/*
 * wiiu_video.h - laserdisc video path for the Wii U.
 *
 * The Wii U SDL2 renderer has no YUV textures. Converting each frame to RGBA
 * costs ~12 ms, too much to do on the decoder core (core 2) when the video
 * runs at 60 fields per second. So:
 *   core 2 (VLDP thread)  decodes MPEG-2 and hands frames to wiiu_video_submit
 *   core 0 (worker)       converts YUV -> RGBA into a double buffer
 *   core 1 (main thread)  uploads the newest RGBA frame and renders
 * If the worker is still busy, a frame is simply not displayed.
 */
#ifndef WIIU_VIDEO_H
#define WIIU_VIDEO_H

#include <stdint.h>

// VLDP thread: queue a 4:2:0 frame for conversion (copied, returns at once).
void wiiu_video_submit(const uint8_t *Y, const uint8_t *U, const uint8_t *V,
                       int ypitch, int upitch, int vpitch, int w, int h);

// Main thread: if a new RGBA frame is ready, returns true and locks it until
// wiiu_video_release(). pitch is in bytes.
bool wiiu_video_take(const uint32_t **pixels, int *w, int *h, int *pitch);
void wiiu_video_release();

#endif
