#include "core/cheats.h"

// Kebal (invincibility) is not wired yet: the read-only 16/32-bit scans across
// user virtual, contiguous and system-pool RAM could not isolate a true HP cell
// (all stable-drop candidates were cyclic animation/UI counters). Blind memory
// writes caused indirect-call traps, so keep this a safe no-op until the exact
// Beat Down damage function is identified via disassembly.
namespace br::cheats {

void Configure(bool /*unlimited_turbo*/, bool /*instant_gamebreaker*/,
               bool /*max_trick_points*/, bool /*infinite_sp*/, bool /*invincible*/) {}
void Tick() {}

}  // namespace br::cheats
