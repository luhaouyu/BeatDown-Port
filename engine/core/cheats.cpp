#include "core/cheats.h"

#include <array>
#include <cstdint>
#include <cstring>

#include "kernel/kernel.h"

namespace br::cheats {

namespace {
bool g_invincible = false;
// Beat Down's battle state / HP values live in this 16-bit guest RAM window.
// Snapshot every 16-bit cell on the first frame after enabling God Mode, then
// restore any cell that was a plausible HP value (1..9999) and decreased since
// the previous frame. This stops damage from landing without needing to know
// the exact damage call site (the original Xbox cheat codes use 9999 max HP).
constexpr uint32_t kLo = 0x006CC000u;
constexpr uint32_t kHi = 0x006D1000u;
constexpr uint32_t kCount = (kHi - kLo) / 2;
std::array<uint16_t, kCount> g_snap{};
bool g_has_snap = false;
}  // namespace

void Configure(bool /*unlimited_turbo*/, bool /*instant_gamebreaker*/,
               bool /*max_trick_points*/, bool /*infinite_sp*/, bool invincible) {
    if (g_invincible && !invincible) g_has_snap = false;
    g_invincible = invincible;
}

void Tick() {
    if (!g_invincible || !kernel::g_base) return;
    uint8_t* base = kernel::g_base;
    uint32_t i = 0;
    for (uint32_t va = kLo; va < kHi; va += 2, ++i) {
        uint16_t v;
        std::memcpy(&v, base + va, 2);
        if (!g_has_snap) {
            g_snap[i] = v;
            continue;
        }
        uint16_t prev = g_snap[i];
        if (prev >= 1 && prev <= 9999 && v < prev) {
            std::memcpy(base + va, &prev, 2);  // kebal: refuse the damage decrement
        } else {
            g_snap[i] = v;
        }
    }
    g_has_snap = true;
}

}  // namespace br::cheats
