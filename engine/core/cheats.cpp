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
uint32_t g_restores = 0;
// 16-bit HP-like values (1..9999). The exact HP address isn't needed: we track
// every plausible 16-bit cell in committed guest RAM and refuse decrements.
std::unordered_map<uint32_t, uint16_t> g_hp;

void ScanRange(uint32_t lo, uint32_t hi, bool seed) {
    for (uint32_t page = lo; page < hi; page += mem::kPage) {
        if (!mem::IsCommitted(page)) continue;
        const uint8_t* p = kernel::g_base + page;
        for (uint32_t off = 0; off < mem::kPage; off += 2) {
            uint16_t v;
            std::memcpy(&v, p + off, 2);
            uint32_t va = page + off;
            auto it = g_hp.find(va);
            if (it == g_hp.end()) {
                if (seed && v >= 1 && v <= 9999) g_hp.emplace(va, v);
                continue;
            }
            uint16_t prev = it->second;
            if (v < prev && v >= 1) {
                std::memcpy(kernel::g_base + va, &prev, 2);
                ++g_restores;
                if (g_restores <= 8 || g_restores % 100 == 0)
                    LOGI("cheat: kebal restored HP at %08X (%u -> %u, total=%u)", va, v, prev, g_restores);
            } else {
                it->second = v;
            }
        }
    }
}
}  // namespace

void Configure(bool /*unlimited_turbo*/, bool /*instant_gamebreaker*/,
               bool /*max_trick_points*/, bool /*infinite_sp*/, bool invincible) {
    if (g_invincible && !invincible) {
        g_hp.clear();
        g_frame = 0;
    }
    g_invincible = invincible;
    if (invincible) LOGI("cheat: Kebal (Unlimited Health) ENABLED");
}

void Tick() {
    if (!g_invincible || !kernel::g_base) return;
    // Scan committed guest RAM every 3rd frame to stay cheap on low-end ARM64.
    if ((++g_frame % 3) != 0) return;
    bool seed = g_hp.empty();
    ScanRange(0x00100000u, 0x7FE00000u, seed);   // user virtual space (XBE .data + game heap)
    ScanRange(0x80000000u, 0x81000000u, seed);   // first 16 MB of contiguous physical RAM
}

}  // namespace br::cheats
