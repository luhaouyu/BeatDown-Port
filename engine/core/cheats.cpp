#include "core/cheats.h"

#include <cstdint>
#include <cstring>
#include <unordered_map>

#include "core/log.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace br::cheats {

namespace {
bool g_invincible = false;
uint32_t g_frame = 0;
bool g_seeded = false;

struct Track { uint32_t v; uint8_t stable; };
std::unordered_map<uint32_t, Track> g16, g32;

inline float AsFloat(uint32_t v) { float f; std::memcpy(&f, &v, 4); return f; }

uint32_t g_logged_this_tick = 0;

inline bool CanLog() { return g_logged_this_tick < 12; }

void Scan(uint32_t lo, uint32_t hi, bool seed) {
    for (uint32_t page = lo; page < hi; page += mem::kPage) {
        if (!mem::IsCommitted(page)) continue;
        const uint8_t* p = kernel::g_base + page;
        for (uint32_t off = 0; off < mem::kPage; off += 4) {
            uint32_t va = page + off;
            uint32_t v32;
            std::memcpy(&v32, p + off, 4);
            uint16_t v16 = uint16_t(v32);

            // 32-bit HP-like cells (int 1..50000 or float 1..20000).
            int32_t i32 = int32_t(v32);
            float f32 = AsFloat(v32);
            bool hp32 = (i32 >= 1 && i32 <= 50000) ||
                        (f32 >= 1.0f && f32 <= 20000.0f && f32 == f32);
            if (hp32) {
                auto it = g32.find(va);
                if (it == g32.end()) {
                    if (seed) g32.emplace(va, Track{v32, 0});
                } else {
                    uint32_t prev = it->second.v;
                    bool drop = false;
                    int32_t pi = int32_t(prev), ni = i32;
                    float pf = AsFloat(prev);
                    if (pi >= 1 && ni >= 1 && pi > ni && (pi - ni) <= 500) drop = true;
                    if (pf >= 1.0f && f32 >= 1.0f && pf > f32 && (pf - f32) <= 250.0f) drop = true;
                    if (!drop) {
                        it->second.v = v32;
                        if (it->second.stable < 255) it->second.stable++;
                    } else {
                        // HP only changes when hit: require several stable ticks first,
                        // which filters out constantly-moving physics/counters.
                        if (it->second.stable >= 8 && CanLog()) {
                            ++g_logged_this_tick;
                            LOGW("cheat: HP32-drop %08X: %d / %.2f -> %d / %.2f (stable=%u)",
                                 va, pi, pf, ni, f32, unsigned(it->second.stable));
                        }
                        it->second.v = v32;
                        it->second.stable = 0;
                    }
                }
            }

            // 16-bit HP-like cells (1..9999), also stability-filtered.
            if (v16 >= 1 && v16 <= 9999) {
                auto it = g16.find(va);
                if (it == g16.end()) {
                    if (seed) g16.emplace(va, Track{v16, 0});
                } else {
                    uint16_t prev = uint16_t(it->second.v);
                    if (v16 < prev) {
                        if (it->second.stable >= 8 && CanLog()) {
                            ++g_logged_this_tick;
                            LOGW("cheat: HP16-drop %08X: %u -> %u (stable=%u)",
                                 va, prev, v16, unsigned(it->second.stable));
                        }
                        it->second.v = v16;
                        it->second.stable = 0;
                    } else {
                        it->second.v = v16;
                        if (it->second.stable < 255) it->second.stable++;
                    }
                }
            }
        }
    }
}
}  // namespace

void Configure(bool /*unlimited_turbo*/, bool /*instant_gamebreaker*/,
               bool /*max_trick_points*/, bool /*infinite_sp*/, bool invincible) {
    if (g_invincible && !invincible) {
        g16.clear();
        g32.clear();
        g_seeded = false;
    }
    g_invincible = invincible;
    if (invincible) LOGW("cheat: Kebal trace ON (read-only, 16+32-bit stable-drop detector)");
}

void Tick() {
    if (!g_invincible || !kernel::g_base) return;
    if ((++g_frame % 10) != 0) return;  // 6 Hz
    bool seed = !g_seeded;
    g_logged_this_tick = 0;
    Scan(0x00100000u, 0x7FE00000u, seed);
    Scan(0x80000000u, 0x81000000u, seed);
    Scan(0xB0000000u, 0xB4000000u, seed);   // system pool (AllocSystem fighter structs)
    if (seed) {
        g_seeded = true;
        LOGW("cheat: Kebal baseline captured (16bit=%zu, 32bit=%zu), take a hit now", g16.size(), g32.size());
    }
}

}  // namespace br::cheats
