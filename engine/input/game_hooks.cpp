// Beat Down: Fists of Vengeance (USA) game descriptor and runtime hooks.
#include <cstdint>

#include "app/app.h"
#include "core/config.h"
#include "core/input.h"
#include "core/log.h"
#include "cpu/x86_ops.h"
#include "input/pad_hub.h"

namespace app {

uint32_t ConsoleLanguage() {
    return br::config::Current().console_language;
}

const GameInfo kGame = {
    L"Beat Down: Fists of Vengeance",
    L"Beat Down: Fists of Vengeance",
    L"BeatDown",
    "beatdown",
    "settings.toml",
    L"",
    L"Place Beat Down - Fists of Vengeance.iso in /storage/emulated/0/BeatDown/",
    {{"default.xbe", "BeatDown"}},
    {},
    nullptr,  // load
    nullptr,  // save
    []() {
        br::config::Load();
        LOGI("game: Beat Down: Fists of Vengeance (USA) initialized [lang=%u, scale=%u%%, fps=%u]",
             br::config::Current().console_language,
             br::config::Current().render_scale,
             br::config::Current().fps_limit);
    },
    nullptr,  // loaded
    nullptr,  // window
    nullptr,  // message
    nullptr,  // ui (handled natively in Android Black & Red UI)
    [](int /*port*/, input::Pad& pad) {
        if (br::pad::IsOverlayActive()) {
            // Mute game input while console overlay menu is open
            pad.buttons = 0;
            for (auto& a : pad.analog) a = 0;
            pad.lx = pad.ly = pad.rx = pad.ry = 0;
        }
    },
    [](int /*port*/, uint16_t& left, uint16_t& right) {
        if (!br::config::Current().gamepad_rumble) {
            left = right = 0;
        }
    },
};

}  // namespace app

// ---------------------------------------------------------------------------
// Beat Down: Fists of Vengeance (USA, Title ID 0x43430015) DSound HLE guards
// ---------------------------------------------------------------------------
// DirectSound buffers are host HLE handles, so stub unmapped XDK buffer methods
// called by game code so stock console XDK code never dereferences HLE handles.

// IDirectSoundBuffer_Pause(this, dwPause) at 0x0033577F (XTLID 0xB0057, stdcall ret 8)
X86_FUNC(sub_0033577F) {
    ctx.eax = 0u;
    ctx.esp += 12u;
}

// IDirectSoundBuffer_SetMode(this, dwMode, dwApply) at 0x00337623 (XTLID 0xB0073, stdcall ret 12)
X86_FUNC(sub_00337623) {
    ctx.eax = 0u;
    ctx.esp += 16u;
}

// IDirectSoundBuffer_SetRolloffFactor(this, fRolloff, dwApply) at 0x003376F5 (XTLID 0xB007A, stdcall ret 12)
X86_FUNC(sub_003376F5) {
    ctx.eax = 0u;
    ctx.esp += 16u;
}

// ---------------------------------------------------------------------------
// Beat Down CRT overscan border mask suppression (0x001E33B0 via thunk 0x00014C87)
// ---------------------------------------------------------------------------
// On original Xbox CRT TVs, Beat Down runs sub_00014C87 at the end of every frame to
// apply the screen-position offset (sub_00012D3D) and paint 4 solid black overscan
// border quads (top y=[-20..16], left x=[-20..0], right x=[640..660], bottom y=[464..504])
// over the full 640x480 render. Keep the screen-space offset call and skip the 4 CRT
// border masks so 16:9 / Fill displays render edge-to-edge without black bars.
X86_EXTERN_FUNC(sub_00012D3D);

X86_FUNC(sub_00014C87) {
    uint32_t off_x = static_cast<uint32_t>(static_cast<uint16_t>(X86_MEM16(0x8A8724u)));
    uint32_t off_y = static_cast<uint32_t>(static_cast<uint16_t>(X86_MEM16(0x8A8726u)));
    X86_PUSH32(off_y);
    X86_PUSH32(off_x);
    X86_PUSH32(0x1E33C8u);
    sub_00012D3D(ctx, base);
    ctx.esp += 8u;  // clean up cdecl arguments for sub_00012D3D
    ctx.esp += 4u;  // pop return address for sub_00014C87
}
