/* wiiu_video.cpp - see wiiu_video.h */
#include "wiiu_video.h"
#include "wiiu_yuv.h"
#include "wiiu_perf.h"

#include <SDL.h>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

namespace {

SDL_sem *s_work_sem = nullptr;
SDL_mutex *s_out_mutex = nullptr;
SDL_Thread *s_thread = nullptr;
std::atomic<int> s_busy(0);

// worker input (owned by the worker while s_busy == 1)
uint8_t *s_y = nullptr, *s_u = nullptr, *s_v = nullptr;
int s_w = 0, s_h = 0, s_cap = 0;

// output double buffer (protected by s_out_mutex)
uint32_t *s_rgb[2] = { nullptr, nullptr };
int s_front = 0;
bool s_new = false;
int s_out_w = 0, s_out_h = 0;

int worker(void *)
{
    wiiu_pin_current_thread(0);
    for (;;) {
        SDL_SemWait(s_work_sem);
        uint64_t t0 = wiiu_perf_now_us();
        int back = s_front ^ 1;
        wiiu_yuv420_to_rgba(s_y, s_u, s_v, s_w, s_w / 2, s_w / 2,
                            s_rgb[back], s_w, s_w, s_h);
        SDL_LockMutex(s_out_mutex);
        s_front = back;
        s_out_w = s_w;
        s_out_h = s_h;
        s_new = true;
        SDL_UnlockMutex(s_out_mutex);
        wiiu_perf_add(PERF_CONVERT, wiiu_perf_now_us() - t0);
        s_busy = 0;
    }
    return 0;
}

void copy_plane(uint8_t *dst, const uint8_t *src, int w, int h, int pitch)
{
    if (pitch == w) { memcpy(dst, src, (size_t)w * h); return; }
    for (int y = 0; y < h; y++) memcpy(dst + y * w, src + y * pitch, w);
}

} // namespace

void wiiu_video_submit(const uint8_t *Y, const uint8_t *U, const uint8_t *V,
                       int ypitch, int upitch, int vpitch, int w, int h)
{
    if (!s_thread) {
        s_work_sem = SDL_CreateSemaphore(0);
        s_out_mutex = SDL_CreateMutex();
        s_thread = SDL_CreateThread(worker, "yuv2rgb", nullptr);
        if (!s_thread) return;
    }
    if (s_busy) return; // converter still busy: drop this frame for display

    if (w * h > s_cap) {
        // buffers are only touched by the worker while busy, and by the main
        // thread under s_out_mutex
        SDL_LockMutex(s_out_mutex);
        free(s_y); free(s_u); free(s_v); free(s_rgb[0]); free(s_rgb[1]);
        s_cap = w * h;
        s_y = (uint8_t *)memalign(64, s_cap);
        s_u = (uint8_t *)memalign(64, s_cap / 4);
        s_v = (uint8_t *)memalign(64, s_cap / 4);
        s_rgb[0] = (uint32_t *)memalign(64, (size_t)s_cap * 4);
        s_rgb[1] = (uint32_t *)memalign(64, (size_t)s_cap * 4);
        s_new = false;
        SDL_UnlockMutex(s_out_mutex);
    }

    s_w = w;
    s_h = h;
    copy_plane(s_y, Y, w, h, ypitch);
    copy_plane(s_u, U, w / 2, h / 2, upitch);
    copy_plane(s_v, V, w / 2, h / 2, vpitch);
    s_busy = 1;
    SDL_SemPost(s_work_sem);
}

bool wiiu_video_take(const uint32_t **pixels, int *w, int *h, int *pitch)
{
    if (!s_out_mutex) return false;
    SDL_LockMutex(s_out_mutex);
    if (!s_new) {
        SDL_UnlockMutex(s_out_mutex);
        return false;
    }
    s_new = false;
    *pixels = s_rgb[s_front];
    *w = s_out_w;
    *h = s_out_h;
    *pitch = s_out_w * 4;
    return true; // still locked
}

void wiiu_video_release()
{
    SDL_UnlockMutex(s_out_mutex);
}
