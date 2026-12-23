#include "core/cheats.h"

#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>

#include "core/log.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace br::cheats {

namespace {
bool g_invincible = false;
uint32_t g_frame = 0;
bool g_seeded = false;
std::unordered_map<uint32_t, uint16_t> g_prev;

// READ-ONLY diagnostic: never writes guest memory (blind writes corrupted
// code pointers and caused indirect-call traps). Logs plausible 16-bit HP
// cells that decreased so the exact damage address can be hooked precisely.
void Scan(uint32_t lo, uint32_t hi, std::vector<std::pair<uint32_t, std::pair<uint16_t, uint16_t>>>& drops) {
    for (uint32_t page = lo; page < hi; page += mem::kPage) {
        if (!mem::IsCommitted(page)) continue;
        const uint8_t* p = kernel::g_base + page;
        for (uint32_t off = 0; off < mem::kPage; off += 2) {
            uint16_t v;
            std::memcpy(&v, p + off, 2);
            if (v < 1 || v > 9999) continue;   // HP-like 16-bit values only
            uint32_t va = page + off;
            auto it = g_prev.find(va);
            if (it == g_prev.end()) {
                g_prev.emplace(va, v);
                continue;
            }
            if (v < it->second) {
                if (drops.size() < 32) drops.emplace_back(va, std::make_pair(it->second, v));
                it->second = v;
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
        g_prev.clear();
        g_seeded = false;
    }
    g_invincible = invincible;
    if (invincible) LOGI("cheat: Kebal trace ON (read-only, no memory writes)");
}

void Tick() {
    if (!g_invincible || !kernel::g_base) return;
    if ((++g_frame % 10) != 0) return;  // 6 Hz
    std::vector<std::pair<uint32_t, std::pair<uint16_t, uint16_t>>> drops;
    Scan(0x00100000u, 0x7FE00000u, drops);
    Scan(0x80000000u, 0x81000000u, drops);
    if (!g_seeded) {
        g_seeded = true;
        LOGI("cheat: Kebal baseline captured (%zu HP-like cells), take a hit now", g_prev.size());
        return;
    }
    if (!drops.empty()) {
        for (const auto& d : drops)
            LOGI("cheat: HP-drop candidate %08X: %u -> %u", d.first, d.second.first, d.second.second);
    }
}

}  // namespace br::cheats
