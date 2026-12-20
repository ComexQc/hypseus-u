/* wiiu_yuv.c - see wiiu_yuv.h */
#include "wiiu_yuv.h"

#include <coreinit/thread.h>

static int s_init = 0;
static int32_t s_y[256], s_rv[256], s_gu[256], s_gv[256], s_bu[256];
static uint8_t s_clamp_buf[1024 + 256 + 1024];
static const uint8_t *s_clamp = s_clamp_buf + 1024;

static void init_tables(void)
{
    for (int i = 0; i < 256; i++) {
        /* 16.16 fixed point, results shifted by 16 then clamped */
        s_y[i]  = 76309 * (i - 16) + 32768; /* 1.164 */
        s_rv[i] = 104597 * (i - 128);       /* 1.596 */
        s_gu[i] = -25675 * (i - 128);       /* 0.392 */
        s_gv[i] = -53279 * (i - 128);       /* 0.813 */
        s_bu[i] = 132201 * (i - 128);       /* 2.017 */
    }
    for (int i = -1024; i < 256 + 1024; i++)
        s_clamp_buf[i + 1024] = (uint8_t)(i < 0 ? 0 : (i > 255 ? 255 : i));
    s_init = 1;
}

#define PIX(yv) \
    ( ((uint32_t)s_clamp[((yv) + rv) >> 16] << 24) | \
      ((uint32_t)s_clamp[((yv) + g) >> 16] << 16) | \
      ((uint32_t)s_clamp[((yv) + bu) >> 16] << 8) | 0xFFu )

void wiiu_yuv420_to_rgba(const uint8_t *Y, const uint8_t *U, const uint8_t *V,
                         int ypitch, int upitch, int vpitch,
                         uint32_t *dst, int dstpitch_px, int width, int height)
{
    if (!s_init) init_tables();

    for (int y = 0; y < height; y += 2) {
        const uint8_t *y0 = Y + y * ypitch;
        const uint8_t *y1 = y0 + ypitch;
        const uint8_t *u = U + (y >> 1) * upitch;
        const uint8_t *v = V + (y >> 1) * vpitch;
        uint32_t *d0 = dst + y * dstpitch_px;
        uint32_t *d1 = d0 + dstpitch_px;

        for (int x = 0; x < width; x += 2) {
            int32_t rv = s_rv[v[x >> 1]];
            int32_t g  = s_gu[u[x >> 1]] + s_gv[v[x >> 1]];
            int32_t bu = s_bu[u[x >> 1]];
            int32_t a = s_y[y0[x]], b = s_y[y0[x + 1]];
            int32_t c = s_y[y1[x]], e = s_y[y1[x + 1]];
            d0[x] = PIX(a);
            d0[x + 1] = PIX(b);
            d1[x] = PIX(c);
            d1[x + 1] = PIX(e);
        }
    }
}

void wiiu_pin_current_thread(int core)
{
    static const OSThreadAttributes cores[3] = {
        OS_THREAD_ATTRIB_AFFINITY_CPU0,
        OS_THREAD_ATTRIB_AFFINITY_CPU1,
        OS_THREAD_ATTRIB_AFFINITY_CPU2,
    };
    if (core < 0 || core > 2) return;
    OSSetThreadAffinity(OSGetCurrentThread(), cores[core]);
    OSYieldThread();
}
