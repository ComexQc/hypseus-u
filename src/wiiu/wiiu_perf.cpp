/* wiiu_perf.cpp - see wiiu_perf.h */
#include "wiiu_perf.h"

#include <atomic>
#include <cstdio>
#include <coreinit/time.h>
#include <plog/Log.h>

static std::atomic<uint32_t> s_time[PERF_COUNT]; // us, reset every report
static std::atomic<uint32_t> s_count[PERF_COUNT];
static uint64_t s_last_report = 0;

uint64_t wiiu_perf_now_us(void)
{
    return (uint64_t)OSTicksToMicroseconds(OSGetSystemTime());
}

void wiiu_perf_add(int id, uint64_t us)
{
    s_time[id] += (uint32_t)us;
    s_count[id] += 1;
}

void wiiu_perf_report_if_due(void)
{
    uint64_t now = wiiu_perf_now_us();
    if (s_last_report == 0) { s_last_report = now; return; }
    uint64_t span = now - s_last_report;
    if (span < 3000000) return;
    s_last_report = now;

    uint64_t t[PERF_COUNT];
    uint32_t c[PERF_COUNT];
    for (int i = 0; i < PERF_COUNT; i++) {
        t[i] = s_time[i].exchange(0);
        c[i] = s_count[i].exchange(0);
    }
    double sec = span / 1e6;
    auto pct = [&](int id) { return 100.0 * t[id] / (double)span; };
    auto fps = [&](int id) { return c[id] / sec; };
    auto avg = [&](int id) { return c[id] ? t[id] / 1000.0 / c[id] : 0.0; };

    char line[400];
    snprintf(line, sizeof(line),
             "PERF %.1fs | decoded %.1f fps, shown %.1f fps | core2: mpeg2 %.0f%% "
             "io %.0f%% | core0: convert %.0f%% (%.1f ms) | core1: blit %.0f%% (%.1f ms, "
             "%.1f fps) loop %.1f fps",
             sec, fps(PERF_DRAW_FRAME), fps(PERF_PREPARED), pct(PERF_MPEG2_PARSE),
             pct(PERF_IO_READ), pct(PERF_CONVERT), avg(PERF_CONVERT),
             pct(PERF_BLIT), avg(PERF_BLIT), fps(PERF_BLIT), fps(PERF_GAME_FRAME));
    LOGI << line;
}
