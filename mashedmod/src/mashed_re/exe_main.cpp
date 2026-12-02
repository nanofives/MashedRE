// Mashed RE — standalone executable.
// Milestone A (done): opens a real Win32 window, runs a message pump, exits cleanly.
// Milestone B0 (done): adds a D3D9 device and clears the backbuffer to a
//                      teal color every frame.
// Milestone B1 (done): loads original/TOASTART/Common/Frontend.piz at
//                      startup via Piz/PizReader (C++ port of
//                      re/tools/piz_extract.py), writes a directory
//                      listing to mashed_re.log next to the exe, and
//                      appends the entry count to the window title.
// Milestone B2 (done): extracts the TEXTURES.TXD blob from the loaded
//                      Frontend.piz to extracted/TEXTURES.TXD next to the exe,
//                      walks its RWS chunk tree via Rws/RwsChunkWalker, and
//                      appends the tree to mashed_re.log.
// Milestone B3 (done): decodes the proprietary chunk-0x23 TXD format via
//                      Txd/TxdDecoder, emits a per-texture table (name, w, h,
//                      bpp, format, mip count, palette status) to
//                      mashed_re.log, and reflects the decoded texture count
//                      in the window title.
// Milestone B4 (done): uploaded one decoded ARGB8888/PAL8 texture (default:
//                      "main", 256x256) to a D3D9 IDirect3DTexture9 via
//                      D3d9Render/QuadRenderer and drew it as a centered
//                      screen-space quad each frame on top of the teal clear.
// Milestone B5 (prior revision): uploads ALL 8 decoded Frontend.piz textures
//                               into QuadRenderer slots 0..7 and draws them
//                               as a fixed 4x2 atlas in the 800x600 window
//                               (160x160 content per cell, cell pitch 200x270,
//                               row 0 starts at y=50, row 1 at y=320).
//                               Window title reflects atlas mode.
// Milestone B6 (Phase F gate per FRONTEND_ROADMAP):
//                               renders ONE textured 2D quad — the 'main'
//                               texture (256x256 PAL8 from Frontend.piz/
//                               TEXTURES.TXD) — centered at title-screen
//                               position scaled to 512x512. This closes
//                               the "RW replacement layer renders 1
//                               textured sprite" milestone (M6, smallest-
//                               viable-demo path). Atlas mode is retained
//                               as a build-time fallback via kTitleMode
//                               toggle — set to false for the diagnostic
//                               4x2 view.
// Milestone B11 (Phase H input slice): adds DirectInput8 keyboard polling.
//                               Per-frame reads 256-byte key state, updates
//                               the window title with arrow / Enter / Esc.
// Milestone B12 (this revision; Phase H render-feedback slice): connects the
//                               DirectInput state to the title-screen
//                               render. Arrow keys translate the 'main'
//                               texture quad around the window in 4-pixel
//                               steps; Enter resets to center; Esc exits.
//                               First end-to-end input -> visual loop in
//                               the standalone. Pre-requisite for full
//                               menu-nav: once Phase F supplies an
//                               RwIm2DRenderPrimitive replacement, the same
//                               poll loop can drive MASHED's menu state
//                               machine.
// Milestone B7 (this revision; Phase G wedge): VirtualAlloc-maps the
//                               MASHED.exe data-section address range
//                               (0x00500000..0x009fffff) into the
//                               standalone's process at startup so that
//                               reimpls referencing MASHED RVAs (e.g.
//                               MenuEntryArrayInit zeroing the array at
//                               0x00898ac4) can run without AV. This is
//                               the prerequisite for compiling the
//                               Boot/Frontend/HUD/etc. reimpl set into
//                               the exe target — Phase C's runtime gate.
//                               After the mapping is established, calls
//                               one pure-leaf reimpl (MenuEntryArrayInit)
//                               to verify the wedge. Failure to allocate
//                               is non-fatal; rendering still proceeds.
// Milestone B15 (Phase F/H; 2026-05-30): RW Im2D -> D3D9 bridge. Installs a
//                               fake RW device at *(0x007d3ff8) so MASHED's
//                               bit-identical C3 Im2D draw reimpls
//                               (Frontend/DrawQuadPrimitives.cpp: HudIm2DQuad,
//                               ChromeBaseDraw, ...) render through our D3D9
//                               device instead of AV'ing on a null RW device.
//                               Each reimpl writes the DAT_00898a20 4-vertex
//                               buffer + dispatches via device +0x20/+0x30; the
//                               bridge (D3d9Render/RwIm2DBridge.cpp) translates
//                               that into DrawPrimitiveUP. Verified: HudIm2DQuad
//                               renders a correctly-colored alpha-blended quad
//                               (verify/b15_bridge.png). Also hardened boot:
//                               exe target now builds /EHa (so the boot chain's
//                               __try/__except guards catch partial-wedge AVs)
//                               and ExecuteFrontendBootChain step 1 zeroes
//                               granule-by-granule.
// Milestone B16 (Phase C/F/H; 2026-05-31): menu CHROME. Renders MASHED's menu
//                               chrome (top/bottom bands + white divider lines,
//                               MenuChromeShellA's 640x480 layout scaled to
//                               800x600) through the B15 bridge. Two paths:
//                               (a) FAITHFUL — call MASHED's real MenuChromeShellA
//                               (0x0042e3a0); its by-RVA calls to the Im2D draws
//                               + screen getters are redirected by standalone RVA
//                               thunks (Compat/StandaloneRvaThunks: VirtualAlloc
//                               the MASHED .text granules RWX + write E9 JMP
//                               thunks -> our reimpls/stubs). Gated on cold-start
//                               granule availability (getter granule 0x00420000
//                               is often unclaimable). (b) RELIABLE — issue the
//                               same chrome via self-contained HudIm2DQuad (no
//                               .text-granule dep); renders on every boot.
//                               Verified: verify/b16_chrome.png.
//
// This file is intentionally self-contained. The Boot/*.cpp reimplementations
// (Window.cpp, VideoConfig.cpp, FrameDispatch.cpp, RwEngineInit.cpp, ...) read
// from MASHED.exe absolute globals (HWND at 0x007e9584, MSG buffer at
// 0x007e95a0, quit flag at 0x00773918, etc.). Those addresses are part of
// MASHED.exe's process image; they don't exist in mashed_re.exe's address
// space and cannot be reused as-is. The .asi target still loads them for hook
// verification — they prove our understanding of MASHED's boot is correct.
// For the standalone exe we replicate the *pattern* using our own
// locally-defined state.
//
// D3D9 pattern lifted from mashedmod/src/d3d9_shim/d3d9_shim.cpp (our own
// CreateDevice proxy) and from the canonical D3D9 init flow Mashed uses:
//   Direct3DCreate9(D3D_SDK_VERSION) -> IDirect3D9*
//   IDirect3D9::CreateDevice(0, HAL, hwnd, SOFTWARE_VERTEXPROCESSING, &pp,
//                            &device)
//   pp.Windowed = TRUE, BackBufferWidth/Height = 800x600,
//   pp.SwapEffect = D3DSWAPEFFECT_DISCARD,
//   pp.BackBufferFormat = D3DFMT_UNKNOWN (driver picks)
//
// What this does:
//   1. RegisterClassA on a custom WNDPROC.
//   2. CreateWindowExA at 800x600 (matches Mashed's canonical videocfg).
//   3. ShowWindow / UpdateWindow.
//   4. Direct3DCreate9 + CreateDevice (HAL, software vertex processing).
//   5. Message pump loop with RenderFrame() each iteration:
//        device->Clear(0, NULL, D3DCLEAR_TARGET, teal, 1.0f, 0)
//        device->BeginScene(); device->EndScene();
//        device->Present(NULL, NULL, NULL, NULL)
//   6. Device-lost handling: on D3DERR_DEVICELOST wait for D3DERR_DEVICENOTRESET
//      then Reset(); on Reset failure, exit.
//   7. WNDPROC handles WM_DESTROY (sets quit flag) and WM_KEYDOWN ESC.
//   8. On exit, Release(device) + Release(d3d) + DestroyWindow + UnregisterClassA.
//
// What this does NOT do:
//   - Load any Mashed asset (.piz, videocfg.bin, etc.).
//   - Initialise RenderWare (RwEngineInit and friends).
//   - Draw anything inside the cleared region.

#include <float.h>   // _controlfp_s (D2 precision probe)
#include "Core/X87Pc.h"   // [PORT-X87-PC24] the game thread at PC_24 from device creation on (default ON, L-105; MASHED_NO_X87_PC24=1 opts out)
#include <windows.h>
#include <d3d9.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <delayimp.h>   // D5-SHIM-GUARD: __pfnDliNotifyHook2
#include "DllGuard.h"   // D5-SHIM-GUARD(-DSOUND): System32-only loads
#include <psapi.h>      // B17: GetMappedFileName — identify MEM_MAPPED squatters
#include <cstdint>
#include <cstdlib>      // B19a: std::free for WIC-decoded BGRA buffers
#include <cmath>        // R5: drive-demo steering waveform
#include <cwchar>       // R6: swprintf for the HUD result banner
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <climits>
#include <vector>       // 2026-07-14: watchdogged InitD3D9 attempt list
#include <thread>       // 2026-07-14: CreateDevice hang watchdog (detached worker)
#include <atomic>       // 2026-07-14: watchdog completion flag
#include <memory>       // 2026-07-14: shared_ptr keeps the worker's result alive
#include <utility>      // 2026-07-14: std::swap for attempt ordering

#include "Input/JoyFilter.h"   // [PLAYTEST-JOYFILTER] steering-controller predicate (default path only)
#include "Piz/PizReader.h"
#include "Rws/RwsChunkWalker.h"
#include "Txd/TxdDecoder.h"
#include "D3d9Render/QuadRenderer.h"
#include "D3d9Render/TrackRenderer.h"
#include "D3d9Render/RwIm2DBridge.h"        // B15: RW Im2D -> D3D9 bridge
#include "D3d9Render/PickupField.h"         // pickup acceptance projection dump
#include "D3d9Render/PngLoader.h"           // B19a: WIC PNG decode (bg/logo assets)
#include "D3d9Render/MpegVideoTexture.h"    // F1: frontend.mpg backdrop (DirectShow)
#include "D3d9Render/TextRenderer.h"        // B19b: GDI text -> BGRA (menu item strings, fallback)
#include "D3d9Render/MashedFont.h"          // B19: faithful FGDC20 glyph font
#include "D3d9Render/MenuStringTable.h"     // menu id->glyph-string (sprite-by-id)
#include "D3d9Render/DrawStreamDump.h"      // parity harness: MASHED_DBG_DRAWSTREAM
#include "D3d9Render/DrawRec.h"             // d1r1: per-draw recorder, MASHED_DBG_D3DREC
#include "LibRw/RwBridge.h"                 // M3-E1': vendored librw seam (MASHED_LIBRW_SMOKE)
#include "LibRw/RwRaceSubmit.h"             // E2'b step 3: in-loop submit (the shipping race renderer)
#include "Compat/StandaloneRvaThunks.h"     // B16: standalone RVA-thunk installer
#include "Frontend/MenuNavSM.h"             // standalone menu nav state machine (FUN_0043d2a0 port)
#include "Frontend/RowMovers.h"             // FrontendModeIndex / SplitScreenTrackAssignment: matched 0x004309b0 / 0x00430830
#include "Frontend/PortStateFrontend.h"     // MASHED_PORTSTATE_FRONTEND + the DAT_0067e9fc bridge (PORT-STATE-01)
#include "Compat/PortStateSeed.h"           // port-state seed (default ON, MASHED_NO_PORTSTATE_SEED=1 opts out): original file-backed bytes into the pad (PORT-STATE-02, L-99 a)
#include "Compat/PortTopCodePtr.h"          // PORT-OT-SEED-CODEPTR: code-pointer bindings, MASHED_ORIG_TOP only
#include "Compat/PortStateImage.h"          // IMG-2-LOADER: whole data image, MASHED_ORIG_TOP + MASHED_PORTSTATE_IMAGE only
#include "Compat/CodeTrap.h"                // IMG-3-TEXT-TRAP: trap on the original code range, MASHED_ORIG_TOP + MASHED_CODE_TRAP only
#include "Frontend/MenuMeasure.h"           // MenuMenusBA: the shared 0x004282a0 body + its cells
#include "Race/GameFlow.h"                  // top-level game state machine + race scaffold
#include "Race/GameModeState.h"             // [MATCH-PORTSTATE-GAMEFLOW] game-mode machine port-state (knob)
#include "Race/GameModeMachine.h"           // [MATCH-PORTSTATE-GAMEFLOW-FU] 0x004929d0 racing-phase tick (knob)
#include "Race/RaceModes.h"                 // [WS-G1] real game-mode -> race-rule pipeline
#include "Audio/AudioEngine.h"              // real DirectSound playback (in-race ambience)
#include "Audio/AudioWire.h"                // [D4-WSJ-WIRE] MASHED_AUDIO_WIRE race SFX (default ON, L-27)

// s24/s18 power-up table: the save-span MODEL; the boot load also mirrors the span to 0x007f0a40
// (CopySpanAndRederive, MenuNavSM.cpp; verify/portstate_20261109/RESULT_PORT-SAVE-SPAN-MIRROR.md).
namespace mashed_re { namespace Frontend { unsigned char* Nav_SaveSpanData(); } }

// B15 — the frontend's bit-identical C3 Im2D quad draw (0x00450b10,
// Frontend/DrawQuadPrimitives.cpp). Writes the DAT_00898a20 vertex buffer and
// dispatches through *(0x007d3ff8) — which RwIm2DBridge_Install() points at our
// fake RW device. Calling this from the standalone routes the draw into D3D9.
//   tex_handle: 0 = untextured (uses diffuse color); else a handle registered
//               via RwIm2DBridge_RegisterTexture.
//   uv: [u0_bits, v0_bits, u1_bits, v1_bits] as float32 bit patterns.
extern "C" void __cdecl HudIm2DQuad(
    std::int32_t tex_handle, float x, float y, float w, float h,
    std::uint32_t argb, std::uint32_t* uv);
// Per-corner-color variant (TL/TR/BL/BR) for the chrome gradient quads
// recorded in log/menu_draw_dump.json (2026-06-12 ground truth).
extern "C" void __cdecl HudIm2DQuadCorners(
    std::int32_t tex_handle, float x, float y, float w, float h,
    std::uint32_t argb_tl, std::uint32_t argb_tr,
    std::uint32_t argb_bl, std::uint32_t argb_br, std::uint32_t* uv);

// B16 — MASHED's real per-frame menu-chrome drawer (0x0042e3a0,
// Frontend/MenuSpriteDispatch.cpp). It draws two gradient bands + two white
// divider lines by calling the C3 Im2D draws *by MASHED RVA*
// (TextGradientV0V1Override @0x00472f40, TextGradientV2V3Override @0x004730b0,
// ChromeBaseDraw @0x00472c60) and the screen-dim getters @0x0042b8b0/c0. Those
// RVAs are redirected to our standalone reimpls/stubs by the B16 thunk install
// below, so calling MenuChromeShellA() renders the actual menu chrome via the
// B15 bridge. The three Im2D draws are also declared so we can thunk to them.
extern "C" void __cdecl MenuChromeShellA(void);
// FUN_0040b890 / FUN_0040b8e0 shared bodies (Gameplay/Thresholds_ah4.cpp, both targets).
extern "C" int __cdecl GridCount8or12Core(int cars, int ea64, int fd0);
extern "C" int __cdecl ScoreThreshold7or10Core(int cars, int ea64, int fd0);
// R2-4 animated logo overlay (verbatim FUN_00473ee0 port; Frontend/
// DrawQuadPrimitives.cpp). Coords 640x480-virtual; vscale folds the original's
// in-helper ScreenW/640, ScreenH/480 multiply.
extern "C" void __cdecl LogoOverlayFadeSet(int target, int cur);
extern "C" void __cdecl LogoOverlayDraw(float slide_x, float wave_t,
                                        float vscale_x, float vscale_y);
extern "C" void __cdecl ChromeBaseDraw(float x, float y, float w, float h, std::uint32_t argb);
extern "C" void __cdecl TextGradientV0V1Override(float x, float y, float w, float h, std::uint32_t argb);
extern "C" void __cdecl TextGradientV2V3Override(float x, float y, float w, float h, std::uint32_t argb);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "delayimp.lib")

// ===========================================================================
// D5-SHIM-GUARD — resolve d3d9.dll / dinput8.dll from System32 only.
//
// A static import is bound by the loader before any user code (TLS callback
// included), searching the exe's own directory first, so a dev proxy
// (mashedmod\build_d3d9_shim.bat / build_dinput8_shim.bat output) or any
// stray d3d9.dll / dinput8.dll beside mashed_re.exe used to be bound by name
// (verify/d5shimstatic_20261030 R1/R14). build.bat links both DLLs with
// /DELAYLOAD, and this delay-load hook loads them with
// LOAD_LIBRARY_SEARCH_SYSTEM32 at their first call, so the exe directory and
// cwd are never searched for them. Only these two names are touched; the
// process-wide search order (and the relative LoadLibraryEx of
// original\MASHED.exe) is unchanged. The resolved path goes to mashed_re.log.
// dsound.dll (D5-SHIM-GUARD-DSOUND) is not a delay-load: it is loaded the
// same way in WinMain, before the boot movies (see DllGuard.h).
// ===========================================================================
namespace {
FARPROC WINAPI DllGuardDelayHook(unsigned notify, PDelayLoadInfo info) {
    if (notify != dliNotePreLoadLibrary || info == nullptr || info->szDll == nullptr) return nullptr;
    if (_stricmp(info->szDll, "d3d9.dll") != 0 && _stricmp(info->szDll, "dinput8.dll") != 0)
        return nullptr;
    HMODULE mod = mashed_re::DllGuardLoadSystem32(info->szDll);
    // Fail closed: a NULL return would let the helper fall back to the default
    // search (exe dir first), the hazard this guard exists for.
    if (mod == nullptr)
        RaiseException(VcppException(ERROR_SEVERITY_ERROR, ERROR_MOD_NOT_FOUND), 0, 0, nullptr);
    return reinterpret_cast<FARPROC>(mod);
}
}  // namespace
extern "C" const PfnDliHook __pfnDliNotifyHook2 = DllGuardDelayHook;

// ===========================================================================
// B17 — image-pad: own the low MASHED arena via the exe IMAGE itself.
//
// Proven root cause of the cold-start lottery: at /BASE:0x10000000 the legacy
// 0x00400000..0x009fffff range is vacant, so Windows fills it bottom-up (before
// any user code) with NLS section mappings + the process heap + d3d9's heap, at
// per-run-varying addresses. The reimpls' hardcoded MASHED RVAs then land in
// foreign/READONLY memory ~half the time, gating boot and the faithful menu path.
//
// Deterministic fix: rebase the exe to /BASE:0x10000 and emit this ~10MB zero-
// init array. It makes the exe image's VA span cover the entire MASHED address
// arena (~0x00401000..0x009fffff). Every hardcoded MASHED RVA then resolves to
// OUR image's committed, writable, zero-filled memory — present from load,
// immune to NLS/heap/d3d9 squatting (which are forced above the image). This
// recreates MASHED's own low-memory layout (a low-based image owning the arena),
// which is exactly the environment d3d9's CreateDevice is built for.
//
// The Phase-G wedge + B16 RVA thunks still run, but now they re-protect already-
// committed image pages and write JMP thunks into our .bss — guaranteed to
// succeed. External linkage + the WinMain reference keep /OPT:REF from dropping
// the array. On-disk size is unaffected (.bss has no raw data).
// ===========================================================================
extern "C" char g_b17_low_arena_pad[0x00A00000];
char            g_b17_low_arena_pad[0x00A00000];

// ===========================================================================
// B17 — earliest-possible low-arena reservation (TLS callback).
//
// Root cause of the cold-start lottery (proven by the B17 region maps): the exe
// is based at 0x10000000, vacating the legacy 0x00400000..0x009fffff range. The
// Windows bottom-up VA allocator then fills that range with NLS code-page section
// mappings (C_1252/C_850/l_intl/locale.nls — READONLY), the process heaps, and
// d3d9's heap (which grows during CreateDevice). Their placement varies per run,
// so our reimpls' hardcoded MASHED RVAs (.text getters/draws at 0x42xxxx/0x47xxxx,
// .data/.bss at 0x63xxxx/0x67xxxx/0x7dxxxx/0x7fxxxx/0x89xxxx, .rdata scale at
// 0x5cxxxx) land sometimes in free space (claimable), sometimes inside a foreign
// mapping (lost) — gating boot AND the faithful MenuChromeShellA path.
//
// Fix: a TLS callback runs in LdrpRunInitializeRoutines — before CRT init and
// before WinMain, the earliest user code in the process. It RESERVEs (no commit)
// the exact 64KB granules our reimpls need, claiming them while they are still
// free so the bottom-up allocator routes d3d9/heaps/CRT-init NLS around them.
// WinMain's existing commit paths (MapMashedDataSection for >=0x500000,
// StandaloneThunks_MapRange for 0x420000/0x470000/0x5c0000) then commit our
// MEM_RESERVE granules on demand. Granules already occupied by kernel/ntdll-early
// NLS at TLS time cannot be reclaimed; the WinMain region dump reports them.
//
// Reserving only the exact granules (512KB of VA, 0 committed) — not the whole
// arena — keeps d3d9's CreateDevice low-address space largely unobstructed, per
// the prior finding that a committed 4MB wedge before d3d9 caused ~60% failures.
// MUST use only kernel32/ntdll calls here: the CRT is not yet initialized.
// ===========================================================================
namespace {
const std::uintptr_t kB17ReserveBases[] = {
    0x00420000u,  // .text getters (0x0042b8b0/c0, credits 0x0042d5a0)
    0x00470000u,  // .text Im2D draws (0x00472c60/2f40, 0x004730b0)
    0x005c0000u,  // .rdata scale consts (1/640 @5cd5a8, 1/480 @5cc560)
    0x00630000u,  // .data boot params (0x00636ae8) + timer (0x0063d558)
    0x00670000u,  // .data race-state array (0x0067ea10)
    0x007d0000u,  // .data RW device slot (*(0x007d3ff8)) — B15 bridge
    0x007f0000u,  // .bss big buffer (0x007f0f60) + input (0x007f1044)
    0x00890000u,  // .bss menu-entry array + vtx buffer (0x00898a20/ac0)
};
volatile long g_b17_tls_reserved  = 0;  // granules we reserved at TLS time
volatile long g_b17_tls_seen_free = 0;  // granules that were FREE at TLS time
}  // namespace

extern "C" void NTAPI B17_TlsReserve(PVOID, DWORD reason, PVOID) {
    if (reason != DLL_PROCESS_ATTACH) return;
    for (std::size_t i = 0; i < sizeof(kB17ReserveBases) / sizeof(kB17ReserveBases[0]); ++i) {
        const std::uintptr_t base = kB17ReserveBases[i];
        MEMORY_BASIC_INFORMATION mbi;
        if (VirtualQuery(reinterpret_cast<LPVOID>(base), &mbi, sizeof(mbi)) == 0) continue;
        if (mbi.State == MEM_FREE) {
            ++g_b17_tls_seen_free;
            if (VirtualAlloc(reinterpret_cast<LPVOID>(base), 0x10000u,
                             MEM_RESERVE, PAGE_READWRITE) != nullptr) {
                ++g_b17_tls_reserved;
            }
        }
    }
}

// Register B17_TlsReserve as an EXE TLS callback. /INCLUDE:__tls_used forces the
// PE TLS directory to be emitted (x86 decoration); the CRT$XLB slot is one of the
// loader-invoked callback entries.
#pragma comment(linker, "/INCLUDE:__tls_used")
#pragma section(".CRT$XLB", long, read)
extern "C" __declspec(allocate(".CRT$XLB"))
    PIMAGE_TLS_CALLBACK g_b17_tls_cb = B17_TlsReserve;

int VideoCfgFirstRunWrite(IDirect3D9* d3d);   // Boot/VideoCfgFirstRun.cpp, MASHED_VIDEOCFG_WRITE (default ON, =0 opts out)
#include "Compat/D3d9Wrap.h"                  // [RWC-DEVICE] in-exe d3d9 wrapper (MASHED_RWC_DEVICE, knob path only)

namespace {

// Local boot state. Replaces MASHED's globals at 0x007e9584 / 0x00773918 / etc.
HWND               g_hwnd          = nullptr;
MSG                g_msg           = {};
bool               g_quit          = false;
bool               g_active        = true;

// D3D9 state. MASHED keeps its IDirect3DDevice9* somewhere inside the
// RenderWare driver struct (DAT_007d3ff8 vtable + offsets); we own ours
// directly.
IDirect3D9*        g_d3d           = nullptr;
IDirect3DDevice9*  g_device        = nullptr;
// [RWC-DEVICE] set only by PortTop_HandCreateDevice (the MASHED_ORIG_TOP path) when MASHED_RWC_DEVICE=1: InitD3D9 then
// takes its IDirect3D9 from the in-exe wrapper (Compat/D3d9Wrap.cpp). Never set on the default path.
bool               g_rwc_wrap      = false;
D3DPRESENT_PARAMETERS g_pp         = {};
bool               g_depth_disabled = false;  // set if device fell back to no auto-depth

// B11 — DirectInput8 keyboard state. MASHED stashes its DInput device inside
// FUN_004997b0 / FUN_004998a0 callchain; we own ours directly.
IDirectInput8A*       g_dinput        = nullptr;
IDirectInputDevice8A* g_kbd           = nullptr;
// Input slot types and the active-slot count, as the original derives them at
// boot (text3, re/analysis/negctl/session_20261012b/text3_RESULT.md):
//   J = attached game controllers whose CreateDevice succeeds: FUN_00496040
//       EnumDevices(4, FUN_00495ee0, &[0x00772fac], 1) (0x00496055..0x00496069),
//       callback increments at 0x00495fcb only past the CreateDevice test 0x00495f15.
//   slot i type ([0x007e95c0 + i*0x200 + 0x13c]), FUN_00498510: i < J -> 1
//       (0x0049861a), i == J -> 2 (0x0049865f), else 0 (0x004986cd).
//   [0x00772ffc] = number of slots 0..3 with type != 0, FUN_004967e0
//       (0x0049680d / 0x00496825 via FUN_00497450).
// Defaults to J = 0 until InitDirectInput runs.
int g_input_slot_type[4]   = {2, 0, 0, 0};
int g_input_active_slots   = 1;
bool g_input_slots_derived = false;   // DeriveInputSlots has run (D4-FU-SPANINIT-WRITERS)
unsigned char         g_keys[256]     = {};   // raw DInput key state, set 0x80 if held
unsigned char         g_keys_prev[256]= {};   // last frame, for edge detection

// Backbuffer/window size. 640x480 matches the ORIGINAL's render resolution 1:1.
// kVScale maps MASHED's 640x480 virtual coords onto the backbuffer; at 640x480
// it is 1.0 (1:1). Every menu draw uses virtual*kVScale, so this one knob
// rescales the whole frontend. RUNTIME (was constexpr) so env MASHED_HIRES=1
// switches the whole standalone to 1280x960 (2x) for high-res parity capture.
// Set once in main before InitD3D9.
//
// [CORRECTED 2026-08-27] This comment used to justify the 640x480 default with
// "the FGDC20 bitmap font (a ~27px atlas font) draws at its native size =
// pixel-crisp ... At 800x600 the same glyph is drawn at ~34px = a 1.25x upscale".
// **The ~27px figure is wrong.** MEASURED from the shipped asset
// (Font36.piz -> FGDC20.RWF, RW chunk 0x199, natural-height float at file
// offset 0x14): the cell height is **33.0**, which is also what
// MashedFont.h:59 carries as `m_height = 33.f`.
//
// So the arithmetic runs the other way. At 640x480 (kVScale 1.0) a 33px cell
// drawn at the header's scale 0.8 lands on ~26.4 device px and at the prompt
// rows' 0.6 on ~19.8 -- both DOWNSCALES of the atlas. At 800x600 (kVScale 1.25)
// scale 0.8 was ~33px, i.e. 1:1. The 2026-06-13 change therefore moved the
// header font FROM roughly native TO a ~0.8x downsample, on a premise that had
// the atlas 6px smaller than it is.
//
// This is NOT a claim that reverting fixes anything, and it must not be treated
// as one: the ORIGINAL also renders at 640x480 and its glyphs measure crisper
// than ours (verify/d1_camera... no -- see the 5x zoom in the 2026-08-27
// frontend review, re/analysis/frontend_feedback_20260827.md A1). If the
// original downsamples the same 33px atlas and stays crisp, resolution is not
// the differentiator and something else in the sampling is. Recorded here
// because the stated justification for this default is unsound, and because
// U-9045's "strongest lead" was written against the wrong number too.
int   kWidth         = 640;
int   kHeight        = 480;
float kVScale        = 1.0f;     // = kWidth/640
constexpr char  kClassName[]   = "MashedRE";
// Parity-capture background. 0 = black (default). env MASHED_PARITY_BG = an ARGB
// hex (e.g. ffffffff) overrides it, so dark elements (black text/bands/spade)
// that vanish on black read against a white field. Only used in MASHED_PARITY.
std::uint32_t g_parity_bg = 0xff000000u;
// ---- R10: deterministic capture clock -------------------------------------
// MASHED_DETERMINISTIC=1 replaces the wall clock with a frame counter, so a
// scripted capture run produces bit-reproducible output. Measured 2026-07-31:
// without this, two boots of a BYTE-IDENTICAL binary differed by up to 36.74
// mean-abs across the ten verify/librw_ref viewpoints -- noise that swamps any
// renderer delta and makes the E3' librw parity gate untestable. The seed was
// never the problem (spawn state is bit-identical run to run); the divergence
// came from frame-rate-dependent dt feeding the race sim, plus capture triggers
// firing on wall-clock t.
//
// Every DetTicks() call site in this file now goes through DetTicks(), so
// the demo drivers, splash/menu animation timers and the frame loop all advance
// on the same synthetic clock. GetTickCount64() (the CreateDevice watchdog) is
// deliberately NOT redirected -- it must measure real time or it cannot detect a
// real hang.
//
// OFF by default: the interactive game must keep running on the wall clock.
unsigned g_det_frame = 0;          // bumped once per rendered frame
bool     g_det_clock = false;      // latched from the env in WinMain
// MASHED_DET_FRAMES=N quits after N rendered frames. Without it a deterministic
// run still has to be stopped by a wall-clock kill from the harness, and since
// the synthetic clock decouples frame rate from real time, the kill lands at a
// different synthetic instant every run -- which reintroduced exactly the
// nondeterminism this mode exists to remove (measured: 6 of 10 shots still
// differed until the run length itself became a function of the frame index).
// 0 = run until something else quits.
unsigned g_det_frames_max = 0;
constexpr double kDetStep = 1.0 / 60.0;   // synthetic frame period (seconds)
inline DWORD DetTicks() {
    return g_det_clock
        ? static_cast<DWORD>(static_cast<unsigned long long>(g_det_frame) * 1000ull / 60ull)
        : GetTickCount();
}

// DAT_007f1010 analogue (seconds / 3, read by FUN_00473ee0 and FUN_0042e8b0).
// The clock starts on the first call, which is the chrome block's.
inline float FrontendWaveT() {
    static DWORD s_t0 = 0;
    const DWORD now = DetTicks();
    if (s_t0 == 0) s_t0 = now;
    return static_cast<float>(now - s_t0) * (1.0f / 3000.0f);
}

// Apply the MASHED_RES / MASHED_HIRES / MASHED_PARITY_BG envs (call before
// InitD3D9). MASHED_RES=WxH takes precedence over MASHED_HIRES, matching the
// d3d9 shim's ForcedBackBufInit precedence (d3d9_shim.cpp:67-81) so a single
// env var sizes both sides of a parity capture identically.
inline void ApplyResolutionEnv() {
    char v[32] = {};
    bool res_set = false;
    if (GetEnvironmentVariableA("MASHED_RES", v, sizeof(v)) > 0) {
        int w = 0, h = 0; const char* p = v;
        for (; *p >= '0' && *p <= '9'; ++p) w = w * 10 + (*p - '0');
        if (*p == 'x' || *p == 'X')
            for (++p; *p >= '0' && *p <= '9'; ++p) h = h * 10 + (*p - '0');
        // Same accepted range as the shim and mashed_qol.asi's ApplyRes(), so a
        // value that one side rejects is rejected by all three (a mismatched
        // backbuffer vs camera raster AVs at boot).
        if (w >= 320 && h >= 240 && w <= 7680 && h <= 4320) {
            kWidth = w; kHeight = h; res_set = true;
        }
    }
    v[0] = '\0';
    if (!res_set &&
        GetEnvironmentVariableA("MASHED_HIRES", v, sizeof(v)) > 0 && v[0] == '1') {
        kWidth = 1280; kHeight = 960;
    }
    kVScale = kWidth / 640.0f;
    char bg[16] = {};
    if (GetEnvironmentVariableA("MASHED_PARITY_BG", bg, sizeof(bg)) > 0)
        g_parity_bg = static_cast<std::uint32_t>(std::strtoul(bg, nullptr, 16));
}

// Path to one Mashed asset archive. Resolved relative to the exe's working
// directory (Mashed itself does the same — TOASTART/Common/* paths). For B1 we
// pick Frontend.piz because it's the menu's asset bundle; once Milestone B
// proper starts drawing menus we'll already have its blobs in hand.
constexpr char  kFrontendPiz[] = "original/TOASTART/Common/Frontend.piz";

// Log path next to the exe.
constexpr char  kLogPath[]     = "mashed_re.log";

// Window title is built dynamically once Piz load completes.
char            g_windowTitle[256] = "Mashed RE (Milestone B1 - loading...)";
mashed_re::Piz::Archive g_frontend_piz;

// B3 keeps the decoded TXD dictionary alive at file scope so its `Texture::Mip`
// pixel pointers (which reference bytes inside g_frontend_piz's loaded blob)
// remain valid for B4's upload step. Frontend.piz must therefore stay loaded
// for the lifetime of the program — which it does.
mashed_re::Txd::Dictionary g_txd;

// B4/B5 — D3D9 textured-quad renderer. Built after device init; uploads
// decoded TXD textures and draws them each frame. B5 fills slots 0..N-1 with
// every texture in g_txd.
mashed_re::D3d9Render::QuadRenderer g_quad_renderer;

// B5 — atlas layout constants. The 8 Frontend.piz textures fit into a 4x2
// grid in the 800x600 backbuffer. Cell pitch is 200 px horizontally and
// 270 px vertically; content is a square of kAtlasContentSize px regardless
// of source aspect, so all textures render at the same on-screen size for
// visual comparison.
//
// Cell center x: (col * 200) + 100        -> 100, 300, 500, 700
// Cell center y: 50 + (row * 270) + 100   -> 150, 420
//
// Row 0 content occupies y = 70..230 (160 px high, centered on 150),
// row 1 content occupies y = 340..500. Both fit comfortably in 0..600.
constexpr std::uint32_t kAtlasCols        = 4;
constexpr std::uint32_t kAtlasRows        = 2;
constexpr float         kAtlasCellPitchX  = 200.f;
constexpr float         kAtlasCellPitchY  = 270.f;
constexpr float         kAtlasOriginX     = 100.f;     // center of col 0
constexpr float         kAtlasOriginY     = 150.f;     // center of row 0
constexpr float         kAtlasContentSize = 160.f;

// B5 — uploaded slot count, set once at startup by UploadAllTexturesForAtlas().
std::uint32_t g_atlas_slot_count = 0;

// B6 — title-screen mode (Phase F gate). When true (default), render a single
// centered 'main' texture instead of the 4x2 atlas. Set to false to restore
// the B5 diagnostic atlas view.
constexpr bool kTitleMode = true;

// B6 — title-screen layout constants. 'main' is 256x256 PAL8; we render it
// at 512x512 centered, which is half the backbuffer height (600 - 512 = 88
// vertical headroom). On 800x600 this leaves a 144-pixel left/right border.
// Slot 0 is reserved for the title texture; atlas slots start at 1.
constexpr std::uint32_t kTitleSlotIndex   = 0;
constexpr float         kTitleQuadCenterX = 400.f;
constexpr float         kTitleQuadCenterY = 300.f;
constexpr float         kTitleQuadSize    = 512.f;

// B13 — currently-displayed atlas slot in title mode. PgUp/PgDn cycle through
// all uploaded textures (0..g_atlas_slot_count-1). Wraps around. Lets the user
// visually verify every Frontend.piz TEXTURES.TXD entry decodes + uploads
// cleanly, not just 'main'.
std::uint32_t g_titlePickedSlot = 0;
// Name of the texture to use as the title-screen logo. Picked because it's
// the only 256x256 PAL8 in Frontend.piz's TEXTURES.TXD — MASHED's menu code
// references this exact name at multiple call sites. Per the B3 log row 5.
constexpr const char    kTitleTexName[]   = "main";

// B7 — MASHED data-section emulation. MASHED.exe's .data starts shortly after
// our exe's image ends (we're loaded at 0x00400000 and end around 0x00470000
// for a 400KB exe). MASHED's data extends to ~0x008fffff. VirtualAlloc-map
// the gap so reimpls' deref of fixed RVAs (0x00500000+) succeed with zeroed
// memory rather than AV. Address range chosen to:
//   - skip our own image (0x00400000..~0x00470000 reserved by PE loader),
//   - cover MASHED's .data + .bss footprint,
//   - leave room for DLL imports the loader places between 0x70000000+.
constexpr std::uintptr_t kMashedDataBase  = 0x00500000u;
constexpr std::size_t    kMashedDataSize  = 0x00500000u; // 5 MB -> 0x00500000..0x009fffff
bool                     g_mashed_data_mapped = false;

// Distinctive teal clear color so we can confirm visually that D3D9 init
// worked. RGB(40, 80, 120) reads as a muted dark teal — clearly not the
// default desktop or window background.
constexpr D3DCOLOR kClearColor  = D3DCOLOR_XRGB(40, 80, 120);

// B15 — RW Im2D -> D3D9 bridge state. When the fake RW device is installed at
// *(0x007d3ff8), the frontend's C3 Im2D draw reimpls (HudIm2DQuad etc.) render
// through D3D9. The per-frame demo below calls HudIm2DQuad directly to prove the
// bridge end-to-end: one textured quad (the title texture, by handle) plus one
// untextured semi-transparent colored quad. Both are drawn BY MASHED's actual
// draw function, routed through our renderer.
bool             g_bridge_installed = false;
constexpr int    kBridgeTitleHandle = 1;    // handle we register slot 0's texture under
constexpr bool   kBridgeDemo        = false; // B15 proof quads (off; B16 chrome supersedes)

// B16 — set once MASHED's MenuChromeShellA can be driven in the standalone (its
// called RVAs are thunked to our reimpls and the scale constants are written).
bool             g_b16_chrome_ready = false;

// B19a — real menu background + logo (PNG assets decoded via WIC). The frontend's
// bg is Perm.piz/BACKGROUND.PNG; the logo is Font36.piz/MASHEDLOGO.PNG. They're
// uploaded into QuadRenderer slots above the 8 atlas slots and registered with
// the bridge under their own handles so HudIm2DQuad draws them through D3D9.
constexpr std::uint32_t kSlotMenuBg     = 8;
constexpr std::uint32_t kSlotMenuLogo   = 9;
constexpr int           kHandleMenuBg   = 2;   // 1 = title texture (B15 demo)
constexpr int           kHandleMenuLogo = 3;

// F2: track-preview crossfade (MenuChromeShellB 0x0042e5b0, verified reimpl):
// 24 named previews (slot table 0x005f79d8) from SFX.piz/TRACKIMAGES.TXD.
// Slots 20..43, bridge handles 10..33.
constexpr std::uint32_t kSlotPreview0   = 20;
constexpr int           kHandlePreview0 = 10;
bool g_previews_ready = false;
int  g_chrome_spriteA = 0;   // DAT_0067e848 analogue
int  g_chrome_spriteB = 1;   // DAT_0067f0b8 analogue (forced odd)
unsigned g_chrome_frame = 0; // FrameCounter analogue
// DAT_008990e0: the FUN_00473ee0 slide. FUN_0042e5b0 reads it as
// float(slide) + 512.0 and steps it -0x10, clamped to 0..0x200
// (0x0042e80f..0x0042e865). FUN_0042e8b0, the s18/s24 preview frame, adds 0x20
// per call (0x0042ebb9..0x0042ebc7), so on those screens it holds at 0x220.
int  g_chrome_slide = 0;
// FUN_0042e8b0's own crossfade slot counters (not the backdrop's pair):
int  g_pvframe_slotA = 0;    // DAT_0067ea58 (+2 at 0x0042e973)
int  g_pvframe_slotB = 0;    // DAT_0067f0bc (+2 at 0x0042e9a5, forced odd 0x0042e97f..0x0042e985)
bool             g_menu_bg_ready   = false;
mashed_re::D3d9Render::MpegVideoTexture g_menu_video;  // F1 video backdrop
bool             g_menu_logo_ready = false;
// F6 (frontend-faithful): the frontend PHASE (DAT_0067eca4 analogue, the
// FUN_0043c5b0 draw ladder gate): 1 = title (logo only, no items), 2..3 =
// menu screens (items draw). Title-confirm pushes screen 1 (the original's
// title -> main-menu flow).
// Phase 0 = boot legal/copyright splash (#2; FUN_004288a0 over FUN_00428a30,
// ~8s auto-advance or any key). 1 = title. 2..3 = menu screens.
int              g_frontend_phase  = 0;
DWORD            g_splash_start_ms  = 0;   // set on first splash frame
// #8/#18/#19 confirm-dialog modal (FUN_00433f40). Active when step != 0; alpha
// fades 0->0xff (DAT_0067eab8). Title 0x41 'MASHED', body = a USA.DAT(piz) id,
// buttons Yes/No or Continue. Multi-step flow (real text from Font36.piz/USA.DAT):
//   Load Game: 10 warn 0x215 (Yes/No) -> 11 'Load Successful.' 0x1bc (Continue)
//   Save Game: 20 overwrite? 0x1ca (Yes/No) -> 21 'Saving game data.' 0x233
//              (auto ~0.8s) -> 22 'Save successful.' 0x279 (Continue)
int              g_modal_ok_body    = 0;     // body id for modal step 52
int              g_modal_body_id    = 0;
int              g_modal_button_id  = 0;
int              g_modal_alpha      = 0;
int              g_modal_step       = 0;     // 0=none; 10/11 load; 20/21/22 save
bool             g_modal_yesno      = false; // true=Yes/No, false=single Continue
DWORD            g_modal_timer_ms   = 0;     // auto-advance timer for the saving step
bool             g_boot_loadsuccess = false; // true while the boot Loading->Load
                                             // Successful modal is up; its confirm
                                             // slides the menu in (#2)
bool             g_modal_fadeout    = false; // true while the current modal is
                                             // fading OUT before the next one fades
                                             // in (the brief Loading->Load
                                             // Successful transition; user 2026-06-14)
std::uint32_t    g_menu_logo_w     = 0;
std::uint32_t    g_menu_logo_h     = 0;

// B19b — real menu item text. The language .DAT (Font36.piz/USA.DAT) is loaded
// into g_msg_dat and kept for the program lifetime; a message id resolves to a
// [u16 len][UTF-16LE text] record via the offset table (faithful to MASHED's
// FUN_00427780: str = base + *(u32*)(base + id*4)). Each main-menu item string
// is GDI-rasterized to a texture (slots 10+) and drawn through the bridge.
std::uint8_t*    g_msg_dat       = nullptr;
std::uint32_t    g_msg_dat_len   = 0;
constexpr std::uint32_t kSlotMenuItem0 = 10;   // menu item textures: slots 10..14
constexpr int           kHandleMenuItem0 = 4;  // handles 4..8
constexpr std::uint32_t kMenuItemFontPx  = 30;
struct MenuItemTex { int handle; std::uint32_t w, h; bool ready; };
MenuItemTex      g_menu_items[8] = {};
std::uint32_t    g_menu_item_count = 0;
std::uint32_t    g_menu_selected   = 0;   // B19c: keyboard-driven selection index

// B19 faithful font — MASHED's actual FGDC20 glyphs (Font36.piz). When loaded,
// the menu items are drawn glyph-by-glyph in this font instead of the GDI/Arial
// fallback textures. The decoded menu-item strings are kept for per-frame draw.
mashed_re::D3d9Render::MashedFont g_font;
// Menu id->glyph-string table (the menu records' "sprite-atlas-by-id"). Faithful
// to FUN_00427780 (id->entry) + FUN_004277a0 (control-char->special-glyph remap);
// loaded from the language .DAT (FUN_004274e0 streams <lang>.dat). The draw-loop
// port resolves each record's primary/secondary id through this, then draws the
// resulting string via DrawMashedString (FGDC20).
// RE: re/analysis/standalone_menu_sm/sprite_atlas_by_id_spec.md
mashed_re::D3d9Render::MenuStringTable g_menu_str;
constexpr std::uint32_t kSlotMenuFont   = 15;
constexpr int           kHandleMenuFont = 9;

// R2-5 — badges.txd named-sprite chrome. MASHED's boot loader (FUN_0040bbb0,
// 0x0040bbb0) opens sfx.piz and loads "badges.txd" into the dictionary at
// DAT_0063b8fc; SpriteLookupC (FUN_0040bb50, 0x0040bb50 = FUN_004c5c00(dict,
// name)) resolves named textures from it ("Button"/"Arrow"/"SemiC"...). The
// menu draw loop's highlight branch looks up "Button" (string @0x005cda7c)
// and submits it via FUN_004739f0 with width 13.0 (0x41500000 @0x0043cbaa)
// at the bar's left edge (X bias 13.0 = _DAT_005cd8d8). The standalone
// decodes BADGES.TXD with Txd::Dictionary (same chunk-0x23/ver 0x1803ffff
// container as FGDC20.TXD) and uploads "Button" (16x32 PAL8).
constexpr std::uint32_t kSlotMenuBadge   = 16;
// Item 13 fix (2026-06-12): handle 10 COLLIDED with kHandlePreview0 (the 24
// track previews register bridge handles 10..33), so the badge's handle-10
// registration was clobbered by Training1 -> the selected-row cap drew a
// preview texture / nothing instead of the navy 'Button' semi-circle. Move it
// clear of the preview range (10..33).
constexpr int           kHandleMenuBadge = 34;
bool             g_menu_badge_ready = false;
// #17 (user review): the slider/toggle side arrows are the BADGES.TXD "Arrow"
// sprite (16x16), NOT the '<'/'>' text glyphs the standalone was drawing. Loaded
// from sfx.piz/BADGES.TXD alongside "Button"; left arrow = U-flipped, right =
// normal (FUN_004368e0/sound-screen draw uses a 16x16 sprite at x=356/484).
constexpr std::uint32_t kSlotMenuArrow   = 55;
constexpr int           kHandleMenuArrow = 46;
bool             g_menu_arrow_ready = false;

// --- #25 Player Color Select (nav screen 4 = kT4, title id 0x130) ------------
// RE map (pool0 decomp 2026-06-12): the screen-content body FUN_004368e0 draws
// per-active-player car-color previews when FUN_00430760()==0 (game-mode global
// DAT_0067e9fc NOT in {2,3,4,5,10}). Each preview = FUN_0042fab0(carIdx) which
// maps idx 0..9 -> a named sprite, then FUN_004739f0(sprite,x,y,w,h,argb,...,
// 1,flip) where (x,y)=top-left, (w,h)=size in 640x480 VIRTUAL units (param_11==1
// multiplies by screenDim*1/640 / 1/480 = our kVScale 1.25x). The sprite names
// (FUN_0042fab0 cases, MASHED 0x0042fab0 jump table) and the "vs" separator
// (&DAT_005cda30) are textures in SFX.piz/INTERFACE.TXD (the global frontend
// sprite dict DAT_0063b904 that FUN_0040bb90/FUN_004c5c00 resolve).
//   2-player layout (DAT_0067ea64==0, DAT_0067ea7c==0, the canonical case):
//     P1 car  @ virtual (40,292) 112x112   (FUN_004368e0 LAB_004375d5)
//     P2 car  @ virtual (196,292) 112x112
//     "vs"    @ virtual (132,300) 88x88     (drawn last, on top, between cars)
// carIdx -> INTERFACE.TXD texture name (0x0042fab0 case order):
static const char* kCarColorNames[10] = {
    "NFLRed", "NFLBluejay", "NFLMelon", "NFLGold", "NFLPink",
    "NFLShadow", "NFLCopter", "NFLBomb", "NFLFugitive", "NFLSurvival"};
constexpr std::uint32_t kSlotCar0     = 44;   // slots 44..53 (10 cars)
constexpr int           kHandleCar0   = 35;   // bridge handles 35..44
constexpr std::uint32_t kSlotVs       = 54;   // "vs" separator
constexpr int           kHandleVs     = 45;
bool             g_carsel_ready = false;
// Team Select (nav screen 16) player-setup state. g_team_balance caches the
// last MenuTeamBalance() verdict: 0x1000 = legal split, 1/2/3 = rejection
// codes, -1 = participant count outside 2..4, 0 = the 2-player unbalanced case
// (FUN_0042bb60 @0x0042bb60). The teams themselves live where the original
// keeps them, at 0x007f1a18 + slot*0x10.
int              g_team_balance = -1;
// Last CarSlotAssign() verdict on entering Team Select: 0x1000 = slots assigned,
// 1 = fewer than two participating profiles, 0 = two profiles picked the same.
int              g_team_assign  = -1;
extern "C" void          __cdecl MenuTeamSelectTick();  // 0x0042fa00, Frontend/MenuNav.cpp
extern "C" int           __cdecl MenuTeamBalance();     // 0x0042bb60, Frontend/MenuNav.cpp
extern "C" std::uint32_t __cdecl CarSlotAssign();       // 0x0042b9e0, Match/MatchS07_0042b9e0.cpp (matched body; MASHED_CARSLOT_ASSIGN_SLOTSTATE)
// Ability Select's per-frame input step -- the exact sibling of
// MenuTeamSelectTick. FUN_0043c000 calls it under the screen-15 panel flag:
//   0x0043c17d  mov eax, dword ptr [0x67e7d8]
//   0x0043c182  cmp eax, esi            ; esi = 1
//   0x0043c184  jne 0x43c1a9
//   0x0043c1a2  call 0x42f7b0           <-- here
// against the team arm's 0x0043c434..0x0043c44a call 0x42fa00, and
// FUN_00431f30 sets DAT_0067e7d8 = 1 for page id 0xf (screen 15) exactly as it
// sets DAT_0067e7e0 = 1 for 9 / 0x10 (screen 16). Already implemented and C3 as
// FrontendCursorUpdate; that TU is in BOTH build lists, so the exe calls the
// established copy and no second install is created (the U-9065 shape).
extern "C" void          __cdecl FrontendCursorUpdate();  // 0x0042f7b0, Match/MatchS07_0042f7b0.cpp (matched body)
// MATCH-S07-FU: the exe keeps the pre-swap step (Frontend/MenuHelpers.cpp, decrement guard `> 0`) unless
// MASHED_ABILITY_CURSOR_MATCHED is set, which calls the matched body (guard `!= 0`, the original's). Default OFF;
// PREREG verify/matchs07fu_20261101/PREREG_MATCH-S07-FU.md.
extern "C" void          __cdecl FrontendCursorUpdatePreSwap();
// [#1/#5] Player Colour Select (screen 4 / page 0x18) LEFT/RIGHT colour cursor —
// faithful case-0x18 arm of FUN_0043dfd0 (writes 0x0067ea98+p*4, then
// FUN_00431b80). Frontend/GameModeCarSelect.cpp.
extern "C" void          __cdecl CarSelectCycleColour(int player, int dir);  // 0x00440337
// Raw team-table pick (0 = none, 1 = team A, 2 = team B) for the profile
// occupying car slot n. This is the UNBIASED value FUN_0043aa30 uses for the
// row sprite's X and the roster stacks -- distinct from DAT_007f1a18's team id,
// which MenuTeamBalance derives as pick - 1.
// Player Colour of the car slot (its +0x08 field), clamped to the 10-entry
// NFL* sprite range. CarSlotAssign writes it as the profile's pick - 1.
static inline int SlotColour(int slot) {
    if (slot < 0 || slot >= 4) return 0;
    const std::int32_t c =
        *reinterpret_cast<const std::int32_t*>(0x007f1a1c + slot * 16);
    return (c < 0 || c > 9) ? 0 : static_cast<int>(c);
}
// Ability index (0..3) of the profile occupying car slot n, from the 12-entry
// stride-12 table at DAT_0067e850 that FUN_0043a610 walks. The entry into
// screens 15/16 sets every entry to 1 (Finding 26), so the cold default puts
// each player in ability column 1.
static inline int AbilityPick(int slot) {
    if (slot < 0 || slot >= 4) return 0;
    const std::int32_t prof =
        *reinterpret_cast<const std::int32_t*>(0x007f1a14 + slot * 16);
    if (prof < 0 || prof >= 12) return 0;
    const std::int32_t a =
        *reinterpret_cast<const std::int32_t*>(0x0067e850 + prof * 12);
    return (a < 0 || a > 3) ? 0 : static_cast<int>(a);
}
static inline int TeamPick(int slot) {
    if (slot < 0 || slot >= 4) return 0;
    const std::int32_t prof =
        *reinterpret_cast<const std::int32_t*>(0x007f1a14 + slot * 16);
    if (prof < 0 || prof >= 12) return 0;
    return *reinterpret_cast<const std::int32_t*>(0x0067e938 + prof * 12);
}
// Per-player chosen car index. The standalone has no multiplayer setup flow yet,
// so these default to a representative 2-player config (Red vs Bluejay); LEFT/
// RIGHT on screen 4 cycles player 1's car. [residual: the per-player selection
// cursor is FUN_00431b80 + the full setup flow that writes DAT_007f1a14..4c.]
int              g_csel_p1_car = 0;
int              g_csel_p2_car = 1;

// --- Loading-screen spinning disc (round-2 feedback) -------------------------
// The disc is the "loadicon" texture (a MASHED-in-a-ring logo) in MASHED.exe's
// embedded resource RWTEXDICTIONARY/404 (FUN_004921d0:
// FUN_004997b0(0x194,"RWTEXDICTIONARY") -> FUN_004c5c00(dict,"LoadIcon")).
// Same 0x23 TXD variant as FGDC20: 256x128 8bpp direct-intensity (all-zero
// palette), pixels @0x43c. Drawn by FUN_00428450 as a horizontal coin-flip:
// fsin(phase) drives width 80*sin (squash), UVs sample the left half (front)
// when sin>=0 and the right half U-flipped (back) when sin<0, center pinned at
// x=544 virtual; phase += 0.1/frame.
constexpr std::uint32_t kSlotLoadIcon  = 56;
constexpr int           kHandleLoadIcon = 47;
bool             g_loadicon_ready = false;
// The little Empire 'E' trademark icon (Font36.piz/BIGE.BMP) drawn inline on
// the copyright line "Empire, the [E] logo and Mashed are trademarks"
// (FUN_004288a0: 24x24 at virtual y=188 between strings 0x1e6 and 0x1e7).
constexpr std::uint32_t kSlotBigE      = 57;
constexpr int           kHandleBigE    = 48;
bool             g_bige_ready = false;

// #10 (2026-06-13): per-player input-device icons for Player Colour Select.
// RE'd: FUN_0042bcb0 reads the player's device state DAT_007e96fc[player*0x80]
// (==2 keyboard, ==1 joypad) and looks the sprite up BY NAME ("keyboard" /
// "joypad") in dict DAT_00636ac8 = FUN_004b3d80("toastart\\pc\\pc.txd") — a
// LOOSE TXD (not a piz), which is why earlier asset searches missed it.
// PC.TXD carries keyboard/keyboardi/joypad/joypadi.
constexpr std::uint32_t kSlotInputKbd  = 58;
constexpr int           kHandleInputKbd = 49;
constexpr std::uint32_t kSlotInputJoy  = 59;
constexpr int           kHandleInputJoy = 50;
bool             g_inputicons_ready = false;

// Challenge Select (s6/s7) gold "Star" sprite — the per-challenge lock/medal
// icon (original draws FUN_0040bb50("Star",...); the name lives in
// INTERFACE.TXD inside sfx.piz, confirmed 2026-06-14). Fresh-save layout: the
// first (unlocked) challenge row shows star + name on an orange bar; the locked
// rows below show a lone star.
constexpr std::uint32_t kSlotStar      = 60;
constexpr int           kHandleStar    = 51;
bool             g_star_ready = false;
// Challenge Select detail panel: the per-mode LOCK / CHECK icons. FUN_00439210
// draws FUN_0040bb50("lock" | "check", x, y, w, h, colour, 1) per row.
//
// RESOLVED 2026-09-05 (Finding 38) — the 2026-09-04 note here was wrong in two
// directions because it looked in the wrong dictionary. There are FOUR
// named-sprite dictionaries, each behind its own forwarder onto FUN_004c5c00.
// FUN_0040bbb0 opens sfx.piz and fills four contiguous heads:
//     0x0040bb30 -> DAT_0063b8f8  = sfx.piz :: FX.TXD          (world/effects)
//     0x0040bb50 -> DAT_0063b8fc  = sfx.piz :: BADGES.TXD      (23 textures)
//     0x0040bb70 -> DAT_0063b900  = sfx.piz :: TrackImages.txd
//     0x0040bb90 -> DAT_0063b904  = sfx.piz :: Interface.txd   (30 textures)
// (a fifth head, 0x0068b9ac, sits outside the array and serves FUN_00458630's
// powerup lookup). The two that matter here have a slot gate in front of each,
// with disjoint name sets:
//     0x0042ee00 -> bb50: 0 "lock" @0x005cd7b8, 1 "dot" @0x005cd7b4,
//                         2 "check" @0x005cd7ac
//     0x004391b0 -> bb90: 0 "Lock" @0x005cda44, 1/3 "Star" @0x005cd970,
//                         2 "tick" @0x005cda3c
// The checklist picks between the first pair and calls the BADGES forwarder --
// read off MASHED.exe.unpatched with capstone:
//     0x004395c6  mov  eax,[edx + 0x7f0a50]   ; the per-mode unlock flag
//     0x004395cc  test eax,eax
//     0x004395d1  je   0x4395e0
//     0x004395d9  push 0x5cd7ac               ; flag != 0 -> "check"
//     0x004395e6  push 0x5cd7b8               ; flag == 0 -> "lock"
//     0x004395eb  call 0x40bb50               ; BADGES, not INTERFACE
//     0x004395f4  call 0x473870               ; TextSpriteUVExplicit(tex, ...)
// (repeated at 0x0043966e/0x0043967b and 0x00439703/0x00439715).
// So an unlocked row draws a CHECK, and a locked row draws BADGES' 16x16 PAL4
// "lock" -- NOT INTERFACE's 32x32 PAL8 "Lock", which this port was uploading.
// "Tick" is a red herring: it lives only in INTERFACE and is reached by the
// OTHER gate as lowercase "tick"; FUN_004c5c00 folds case but is not
// prefix-tolerant (0x004c5c5a compares the two chars at the first NUL, so both
// strings must end together), and "check" can never reach it.
// VERIFIED LIVE at screen 6 (re/frida/chal_icon_probe.py, log/chal_icon_probe
// .json): walking DAT_0063b8fc yields exactly BADGES.TXD's 23 names, and the
// direct-call matrix gives check->badges hit / iface MISS, Tick->badges MISS /
// iface hit. The live read is load-bearing, not decorative: the lookup folds
// case, so "lock" alone would also have matched INTERFACE's "Lock".
constexpr std::uint32_t kSlotLock      = 93;   // was 61 — COLLIDED with kSlotVehPrev0 (61..68)
constexpr int           kHandleLock    = 84;   // was 52 — COLLIDED with kHandleVehPrev0 (52..59)
bool             g_lock_ready = false;
constexpr std::uint32_t kSlotCheck     = 94;
constexpr int           kHandleCheck   = 85;
bool             g_check_ready = false;
// Challenge-Select SELECTED-row category sprite (Finding 38). FUN_00439210
// draws it via the screen-dispatch gate 0x0042ee40, which on screen 6 returns
// "MultiPlayer" from INTERFACE.TXD. Measured: size-pulsing quad centred at
// (231, row-centre+4), size 44..68 (base 56). Slot 95 is the last kMaxSlots-1
// slot — recount kMaxSlots before adding another texture family here.
constexpr std::uint32_t kSlotCategoryMP = 95;
constexpr int           kHandleCategoryMP = 86;
bool             g_category_mp_ready = false;
// Challenge-Select NON-selected-row status glyph "dot" (BADGES.TXD 16x16 PAL4).
// The BADGES gate 0x0042ee00 (SpriteGate.cpp) maps cup-table column 3 to a name:
// 0->lock 1->dot 2->check 3->(none). The lock/check pair already loads in
// LoadMenuBadgeSprite; "dot" is the missing slot-1 arm. Slot 96 needs the
// QuadRenderer::kMaxSlots 96->97 bump made alongside this. See the row-icon draw
// below and re/analysis/chalsel_icon_dictionary_20260905.md (2nd addendum).
constexpr std::uint32_t kSlotDot       = 96;
constexpr int           kHandleDot     = 87;
bool             g_dot_ready = false;
// Challenge Select (screens 6/7) INTERFACE.TXD sprites (playtest 2026-11-22), all resolved by the original through
// FUN_0040bb90 (head 0x0063b904):
//   0x004391b0 (EAX = the cell 0x007f0a40[row*12 + v], loaded at 0x0043a184 / 0x0043a521):
//       0 "Lock" 0x005cda44, 1 and 3 "Star" 0x005cd970 (kHandleStar), 2 "tick" 0x005cda3c (only when
//       FUN_00430760() != 0 and the mode is not 10 or 2)
//   0x0042ee40 (capstone over 0x0042ee40..0x0042ef0c): mode 2 "TimeTrial" 0x005cd81c; modes 3/4/5 with
//       DAT_0067f17c > 9 "BronzeMedal"/"SilverMedal"/"GoldMedal" (0x005cd810/804/7f8) for 0/1/2, else (param
//       minus 1000 when above 999) "BronzeCup"/"SilverCup"/"GoldCup" (0x005cd7ec/7e0/7d8); modes 6..9 param 0
//       "MultiPlayer" 0x005cd7cc (kHandleCategoryMP); mode 10 "QuickRace" 0x005cd7c0
//   FUN_004368e0 "question" (0x00437319 area, the DAT_0067ea7c layouts)
// Slots 98..108 / handles 89..99 (QuadRenderer::kMaxSlots 109, RwIm2DBridge kMaxTexHandles 128).
enum ChalSprite : int {
    kChalLock = 0, kChalTick, kChalBronzeCup, kChalSilverCup, kChalGoldCup,
    kChalBronzeMedal, kChalSilverMedal, kChalGoldMedal, kChalQuickRace, kChalTimeTrial, kChalQuestion,
    kChalSpriteCount
};
constexpr const char*   kChalSpriteNames[kChalSpriteCount] = {
    "Lock", "tick", "BronzeCup", "SilverCup", "GoldCup",
    "BronzeMedal", "SilverMedal", "GoldMedal", "QuickRace", "TimeTrial", "question" };
constexpr std::uint32_t kSlotChal0   = 98;
constexpr int           kHandleChal0 = 89;
bool             g_chal_sprite_ready[kChalSpriteCount] = {};
// s18/s24 power-up frame: FUN_0043af10 draws FUN_0040bb90("Powerupshadow")
// (name 0x005cda04, pushed at 0x0043badb) behind each power-up icon, so it is
// INTERFACE.TXD's (0x0040bb90 -> head 0x0063b904). Slot 97 needs the
// QuadRenderer::kMaxSlots 97->98 bump made alongside this.
constexpr std::uint32_t kSlotPowerupShadow   = 97;
constexpr int           kHandlePowerupShadow = 88;
bool             g_pushadow_ready = false;
// The "vs" separator sprite (INTERFACE.TXD) was LOADED and registered to
// kHandleVs but had no ready flag and no draw call anywhere — so it never
// appeared. User-reported on s6/s18/s24 across two review rounds.
bool             g_vs_ready   = false;
bool             g_powerups_ready = false;
constexpr int    kPowerupIconCount = 11;
// Power-up ID -> icon index, transcribed from FUN_00458630's jump table.
//   0x00458630  mov eax,[esp+4] / add eax,-2 / cmp eax,0x14 / ja 0x0045873f
//   0x00458640  jmp [eax*4 + 0x458744]        ; 21 entries, ids 2..22
//   0x0045873f  xor eax,eax / ret             ; NULL -- NO fallback
// Seven IN-RANGE ids (3,4,5,8,14,15,20) point their table slot straight at the
// NULL case, and the original's draw loop skips a null sprite via its own
// "test edi,edi / je". The aliasing is deliberate, not a fallback: ids 6/12/13
// all share one case (mine) and 2/16 share flamethrower.
// -1 = no icon. Index is into kNames in POWERUPICONS.TXD dictionary order.
constexpr signed char kPowerupIdToIcon[23] = {
    -1, -1,  9, -1, -1, -1,  7,  6, -1,  8,  5,  4,
     7,  7, -1, -1,  9,  3,  2, 10, -1,  1,  0 };
// Per-player colour swatches (the s4 Player Colour Select row). Packed as the
// bridge expects: A | B<<16 | G<<8 | R, so [0] = device (152,58,61) red.
// Hoisted to file scope because the s15/s16 joypad icon is tinted with the
// player's colour too, not just the s4 swatch strip.
constexpr std::uint32_t kPlayerSwatch[6] = {
    0xff3d3a98u, 0xffae894eu, 0xff567661u,
    0xff62c3dbu, 0xffa7a7ebu, 0xff000000u };

// Game Mode (s18/s24) vehicle preview sprites "car1".."car8" — the selected
// vehicle's render (e.g. Hammerhead) shown center-right by FUN_0043af10's tail
// (FUN_0040bb70((&PTR_DAT_005f6710)[FUN_0042a980(slot)]); names car1..car8 read
// from 0x5f66a8, 2026-06-14). Sourced from SFX.piz/TRACKIMAGES.TXD.
constexpr std::uint32_t kSlotVehPrev0  = 61;   // slots 61..68
constexpr int           kHandleVehPrev0 = 52;  // handles 52..59
// s24/s18 power-up preview row (POWERUPICONS.TXD in POWERUPS/Powerups.piz).
// ALL 11 icons, so any id the original's table can name is drawable.
constexpr std::uint32_t kSlotPowerup0   = 69;   // slots 69..79 (11)
constexpr int           kHandlePowerup0 = 60;   // handles 60..70
bool             g_vehprev_ready = false;

// In-race standings/results overlay art. The original renders the "Current
// Standings" screen as ENDPOINTPANEL.DFF (24 coplanar RpAtomics) cloned per row
// on the RW pipeline device (0x0041c9a0, see re/analysis/race_hud_capture_
// 20260902.md Finding 14). The port draws the same 13 real textures through the
// Im2D screen-space primitive (HudIm2DQuad); for 24 flat quads this is
// pixel-equivalent to an ortho clump render, so no clump subsystem is added
// (approved 2026-09-02). PLACEMENT is the pixel-measured Finding 10 layout, NOT
// the DFF (the DFF carries only relative model coords; absolute placement lives
// in the RW screen camera). Slots 80..92, bridge handles 71..83.
//   TXD sources: NFL* car badges + shadow  -> SFX.piz :: INTERFACE.TXD (128^2)
//                New{Zero,Plus1,Plus2,Minus1,Minus2} circles -> Panel.piz :: ENDPOINTPANEL.TXD (64^2)
//                OrangeDisplay bar + NewPanelCrown -> Panel.piz :: PANEL.TXD
constexpr std::uint32_t kSlotStand0   = 80;   // slots 80..92 (13)
constexpr int           kHandleStand0 = 71;   // handles 71..83
enum {  // index within the standings texture block (slot/handle = base + this)
    kStandShadow = 0, kStandPink, kStandRed, kStandBluejay, kStandMelon,
    kStandGold, kStandZero, kStandPlusOne, kStandPlusTwo, kStandMinusOne,
    kStandMinusTwo, kStandBar, kStandCrown, kStandTexCount };
bool             g_standings_ready = false;

// R4 opener — track fly-through mode (env MASHED_TRACK_VIEW=<piz path or 1
// for Arctic>). Renders the cracked RW world (Track/TrackWorld) through the
// spike renderer (D3d9Render/TrackRenderer) with an auto-orbit camera.
bool                                  g_track_view = false;
mashed_re::D3d9Render::TrackRenderer  g_track;
// Campaign track index -> area .piz. Delegates to the real area table in
// GameFlow (Course_Id + area .piz cracked from each COURSE.LUA), so the
// selected track loads its correct area and TrackRenderer derives the matching
// Course_Id/LED. (Replaces the earlier sequential guess.)
const char* RaceTrackPizPath(int trackId, char* buf, int cap) {
    mashed_re::Race::Campaign_TrackPizPath(trackId, buf, cap);
    return buf;
}
constexpr float         kMenuTextHeight = 30.f;   // on-screen glyph height (px)
wchar_t          g_menu_msgs[8][64] = {};

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        return 0;

    case WM_DESTROY:
        g_quit = true;
        PostQuitMessage(0);
        return 0;

    case WM_ACTIVATE:
        g_active = (LOWORD(wp) != WA_INACTIVE);
        // Mute all audio when the window loses focus or is minimized (WA_INACTIVE
        // fires for both); restore the live voices on refocus. Safe before Audio::Init
        // (no-op until buffers exist). Preserves the user's Music/SFX slider settings.
        mashed_re::Audio::SetOutputActive(g_active);
        return 0;

    case WM_KEYDOWN:
        // ESC is no longer a hard quit here: the nav state machine consumes ESC
        // as a pop-back (and only quits via the DInput path when at the root).
        // Leaving a WM_KEYDOWN quit would defeat the pop-back demo.
        break;

    default:
        break;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

extern bool g_nav_demo; // defined below; gates the background-park behavior.

// Single-iteration message pump. Pattern lifted from WindowMsgPump
// (re/analysis/window_msgpump/00499690.md, reimpl Boot/Window.cpp at 0x00499690)
// but operating on local state. Returns true when the application should exit.
bool PumpOnce() {
    // [D2 precision probe 2026-10-10] The original runs its race loop at x87 PC_24 (D-11072 P2:
    // FUN_00408610 replays 11996/11996 only at PC_24). MASHED_LOG_CW logs this thread's live
    // precision-control bits.
    // [PORT-X87-PC24 2026-11-09] PC_24 (default ON since L-105, opt-out MASHED_NO_X87_PC24=1) is no longer forced PC_24 here from frame 0: InitD3D9 sets it
    // once, right after the device exists, where the original's thread becomes 0x007f (PREREG_X87PC24.md K1). Here, once
    // the knob was applied, a precision other than PC_24 counts one drift event and is reasserted (K2).
    {
        static const bool s_logcw = std::getenv("MASHED_LOG_CW") != nullptr;
        static unsigned s_pf = 0, s_drift = 0;
        if (mashed_re::X87::GameThreadPc24() && (_controlfp(0, 0) & _MCW_PC) != _PC_24) {
            ++s_drift;
            unsigned int t = 0; _controlfp_s(&t, _PC_24, _MCW_PC);
            if (s_logcw && s_drift <= 20u) {
                if (std::FILE* lf = std::fopen("mashed_re.log", "a")) {
                    std::fprintf(lf, "[x87] drift frame=%u n=%u reasserted PC_24\n", s_pf, s_drift);
                    std::fclose(lf);
                }
            }
        }
        if (s_logcw && (s_pf % 600u) == 0u && s_pf <= 6000u) {
            if (std::FILE* lf = std::fopen("mashed_re.log", "a")) {
                std::fprintf(lf, "[cw] frame=%u pc=0x%05x (_PC_24=0x%05x _PC_53=0x%05x) tid=%lu knob=%d drift=%u\n", s_pf,
                             _controlfp(0, 0) & _MCW_PC, _PC_24, _PC_53, GetCurrentThreadId(),
                             mashed_re::X87::GameThreadPc24() ? 1 : 0, s_drift);
                std::fclose(lf);
            }
        }
        ++s_pf;
    }
    if (PeekMessageA(&g_msg, nullptr, 0, 0, PM_REMOVE) != 0) {
        if (g_msg.message == WM_QUIT) {
            return true;
        }
        TranslateMessage(&g_msg);
        DispatchMessageA(&g_msg);
    }
    // Item 1 (user review): the menu must NOT freeze when the window loses
    // focus. The old WaitMessage() park blocked the whole render loop until a
    // message arrived, freezing the video/animations until re-focus. Keep
    // rendering when unfocused; throttle with a short sleep so a background
    // window doesn't peg a CPU core (the frontend animates at the original's
    // 50ms tick cadence anyway, so ~16ms is well under the visible rate).
    else if (!g_active && !g_nav_demo) {
        Sleep(15);
    }
    return g_quit;
}

// B11 — DirectInput8 keyboard init. Called after the window is created so we
// can set the cooperative level against g_hwnd. Background+NonExclusive lets
// us read keys without stealing focus, matching the title-screen UX. Failures
// are non-fatal — the frame loop still renders the title-screen quad, just
// without keyboard navigation.
// FUN_00495ee0's count: one per enumerated device whose CreateDevice returns
// >= 0 (0x00495f10..0x00495f15, inc [pvRef] at 0x00495fcb). Knob OFF: the
// device is not kept and no joystick is polled.
// [D3-CF-R7JOYPAD] MASHED_R7_INPUT=1 keeps device j (j < 4) in g_joy[j], as the
// original keeps it in its record 0x00771e88 + j*0x448 (CreateDevice target, FUN_00495ee0),
// with SetDataFormat(0x005d076c) (0x2c slot; the format there reads dwSize 0x18, dwObjSize
// 0x10, dwFlags 1, dwDataSize 0x50, dwNumObjs 0x2c = c_dfDIJoystick's header) and
// SetCooperativeLevel(hwnd, 5) (0x34 slot; 0x00495faf push 5, hwnd [0x00772fb0] stored by
// FUN_004960a0 at 0x004960a9). 5 = DISCL_EXCLUSIVE (1) | DISCL_FOREGROUND (4). Record 4 would
// start at 0x00772fa8, a separate global, so the original has room for 4.
// [D3-CF-PADCOOP-FLIP] The port passes the original's 5 (decision L-20, 2026-10-25). The old 0xa
// (DISCL_NONEXCLUSIVE | DISCL_BACKGROUND) and its MASHED_PAD_COOP_ORIG knob are deleted. With FOREGROUND
// the Acquire at 0x00495890 fails while the window is not foreground, GetDeviceState fails, and
// 0x004958bc keeps last frame's bits (PollJoypadButtons does the same).
IDirectInputDevice8A* g_joy[4] = {};
// Default ON since 2026-10-25 (Mariano, decision L-16, verify/r7joypad_20261025/RESULT_D3-CF-R7JOYPAD.md, flipped together with
// MASHED_R7_EXIT); MASHED_NO_R7_INPUT=1 opts out.
static bool R7InputOn() {
    static const bool s_on = [] { const char* e = std::getenv("MASHED_NO_R7_INPUT"); return !(e && e[0] && e[0] != '0'); }();
    return s_on;
}
// [PLAYTEST-JOYFILTER] Mariano 2026-11-27, playtest item 3: the default path counts only steering controllers
// (Input/JoyFilter.h). A deliberate departure from the original, not a parity fix (citations inside the body).
static bool JoyFilterOn() {
    // Departs ON PURPOSE from the original's callback 0x00495ee0, which counts every attached game controller that
    // opens (CreateDevice 0x00495f15, increment 0x00495fcb; enumerator 0x00496040, slot fill 0x00498510, colour
    // select rows 0x004332a0). MASHED_ALL_CONTROLLERS=1 restores the original's rule, MASHED_ORIG_TOP=1 never filters.
    static const bool s_on = [] {
        const char* a = std::getenv("MASHED_ALL_CONTROLLERS");
        const char* t = std::getenv("MASHED_ORIG_TOP");
        const bool all = a && a[0] && a[0] != '0';
        const bool top = t && t[0] && t[0] != '0';
        return !all && !top;
    }();
    return s_on;
}
static int s_joyfilter_seen = 0;   // devices EnumDevices reported in the last DeriveInputSlots
static BOOL CALLBACK CountGameCtrlCb(LPCDIDEVICEINSTANCEA inst, LPVOID ref) {
    ++s_joyfilter_seen;
    const bool keep = !JoyFilterOn() || mashed_re::Input::JoyFilter_TypeIsSteering(inst->dwDevType);
    if (std::FILE* log = std::fopen(kLogPath, "a")) {
        std::fprintf(log, "\ngame controller \"%s\" dwDevType 0x%08lx: %s%s\n", inst->tszProductName,
                     static_cast<unsigned long>(inst->dwDevType), keep ? "kept" : "skipped (not a joystick type)",
                     JoyFilterOn() ? "" : " [filter off]");
        std::fclose(log);
    }
    if (!keep) return DIENUM_CONTINUE;
    IDirectInputDevice8A* dev = nullptr;
    if (SUCCEEDED(g_dinput->CreateDevice(inst->guidInstance, &dev, nullptr)) && dev) {
        int& j = *static_cast<int*>(ref);
        if (R7InputOn() && j < 4) {
            dev->SetDataFormat(&c_dfDIJoystick);
            const DWORD level = DISCL_EXCLUSIVE | DISCL_FOREGROUND;   // 0x00495faf push 5
            const HRESULT hr = dev->SetCooperativeLevel(g_hwnd, level);
            if (std::FILE* log = std::fopen(kLogPath, "a")) {
                std::fprintf(log, "\npad coop: device %d level 0x%lx hr 0x%08lx\n", j,
                             static_cast<unsigned long>(level), static_cast<unsigned long>(hr));
                std::fclose(log);
            }
            g_joy[j] = dev;
        } else {
            dev->Release();
        }
        ++j;
    }
    return DIENUM_CONTINUE;   // 0x00495fd0: always 1
}

// [PORT-TOP-08] MASHED_ORIG_TOP only (set in WinMain before PortTop_WinMain): store the slot types where the original
// keeps them, dword 0x007e96fc + i*0x200 (= [0x007e96c8 + i*0x200 + 0x34]). 0x00498510 writes that word in its
// fill loop: 1 at 0x0049861a (i < pad count), 2 at 0x0049865f (i == pad count), 0 at 0x004986cd. Without it the
// matched pause arm 0x0042c220 sees 0x00497450(id) == 0 for the human slot, 0x0042c280 posts modal 0x27f /
// 0xff210000 through 0x0042bf30 (DAT_0067eab0 0 -> 1, 0x0043d7c0 steps it to 2) and 0x004929d0 case 3 goes to 7 on
// the first race frame (verify/porttop08_20261112/RESULT_PORT-TOP-08.md). MASHED_TOP08_NO_SLOTSTORE=1 opts out.
// The default path never writes it (unchanged).
static bool g_top08_slot_store = false;

// FUN_00498510's slot types (no contcfg<i>.bin override, see the note) and
// FUN_004967e0's active count.
static void DeriveInputSlots() {
    int j = 0;
    s_joyfilter_seen = 0;
    if (g_dinput)
        g_dinput->EnumDevices(DI8DEVCLASS_GAMECTRL, CountGameCtrlCb, &j,
                              DIEDFL_ATTACHEDONLY);
    int n = 0;
    for (int i = 0; i < 4; ++i) {
        g_input_slot_type[i] = (i < j) ? 1 : (i == j) ? 2 : 0;
        if (g_input_slot_type[i] != 0) ++n;
    }
    g_input_active_slots = n;
    g_input_slots_derived = true;
    if (g_top08_slot_store) {
        for (int i = 0; i < 4; ++i)   // 0x0049861a / 0x0049865f / 0x004986cd: [esi + 0x34], esi = 0x007e96c8 + i*0x200
            *reinterpret_cast<std::int32_t*>(0x007e96fcu + static_cast<std::uintptr_t>(i) * 0x200u) = g_input_slot_type[i];
    }
    if (std::FILE* log = std::fopen(kLogPath, "a")) {
        std::fprintf(log, "\ngame controllers enumerated %d, counted %d, joystick filter %s (PLAYTEST-JOYFILTER)\n",
                     s_joyfilter_seen, j, JoyFilterOn() ? "on" : "off");
        std::fprintf(log, "\ninput slots: game controllers %d, types %d %d %d %d, active %d%s\n",
                     j, g_input_slot_type[0], g_input_slot_type[1],
                     g_input_slot_type[2], g_input_slot_type[3], n,
                     g_top08_slot_store ? ", stored at 0x007e96fc (PORT-TOP-08)" : "");
        std::fclose(log);
    }
}

bool InitDirectInput(HINSTANCE hInstance) {
    HRESULT hr = DirectInput8Create(
        hInstance,
        DIRECTINPUT_VERSION,
        IID_IDirectInput8A,
        reinterpret_cast<void**>(&g_dinput),
        nullptr);
    if (FAILED(hr) || !g_dinput) {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                         "\nMilestone B11: DirectInput8Create FAILED hr=0x%08lX\n",
                         static_cast<unsigned long>(hr));
            std::fclose(log);
        }
        return false;
    }
    DeriveInputSlots();
    hr = g_dinput->CreateDevice(GUID_SysKeyboard, &g_kbd, nullptr);
    if (FAILED(hr) || !g_kbd) {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                         "\nMilestone B11: CreateDevice(SysKeyboard) FAILED hr=0x%08lX\n",
                         static_cast<unsigned long>(hr));
            std::fclose(log);
        }
        g_dinput->Release(); g_dinput = nullptr;
        return false;
    }
    g_kbd->SetDataFormat(&c_dfDIKeyboard);
    g_kbd->SetCooperativeLevel(g_hwnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE);
    g_kbd->Acquire();
    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log,
                     "\nMilestone B11: DirectInput8 + keyboard device acquired "
                     "(cooperative = background+nonexclusive)\n");
        std::fclose(log);
    }
    return true;
}

void ShutdownDirectInput() {
    for (IDirectInputDevice8A*& d : g_joy)
        if (d) { d->Unacquire(); d->Release(); d = nullptr; }
    if (g_kbd)    { g_kbd->Unacquire(); g_kbd->Release(); g_kbd = nullptr; }
    if (g_dinput) { g_dinput->Release(); g_dinput = nullptr; }
}

// [HB-GATE-FLAKE-GAMEFLOW] Ambient keyboard in a deterministic capture. The keyboard device is
// DISCL_BACKGROUND|DISCL_NONEXCLUSIVE (InitDirectInput), so it reports keys pressed in ANY window on the
// machine. The R7 cook (CookCtrlByteAFromKeyboard, DIK 0x1c) and the powerup fire read (DIK_SPACE) read g_keys
// with no focus or g_det_clock gate. On 2026-11-02 one Enter press at det_frame 5406 ended the G-CTRL arm's
// round-1 result screen (R7IN test=0) and moved all three G-CTRL hashes
// (verify/harness_20261102/RESULT_HB-GATE-FLAKE-GAMEFLOW.md).
//  - Witness (log only, every MASHED_DETERMINISTIC run): a `DET-AMBIENT-KEY` line per frame on which the device
//    reports a key down, capped at 64 lines. It never changes g_keys.
//  - MASHED_DET_NO_AMBIENT_KEYS=1 (default OFF): in a MASHED_DETERMINISTIC run, g_keys is zeroed after the device
//    read, the state a run with nobody at the keyboard reads. In-process injectors (nav demo, cfgedit, drive
//    hold) write g_keys after PollKeyboard returns, so they are not affected.
//  - MASHED_DET_TEST_KEY=<dik>@<det_frame>[+<frames>] (test only): reports <dik> down from the device for
//    <frames> (default 1) frames starting at <det_frame>, before the filter, so a run can reproduce an ambient
//    press without touching the real keyboard. Decimal or 0x hex.
static void DetAmbientKeys() {
    if (!g_det_clock) return;
    static const bool s_drop = [] { const char* e = std::getenv("MASHED_DET_NO_AMBIENT_KEYS"); return e && e[0] && e[0] != '0'; }();
    static int s_tk_dik = -1;
    static unsigned s_tk_at = 0, s_tk_n = 1;
    static const bool s_tk_parsed = [] {
        const char* e = std::getenv("MASHED_DET_TEST_KEY");
        if (!e || !e[0]) return true;
        char* p = nullptr;
        const long dik = std::strtol(e, &p, 0);
        if (!p || *p != '@' || dik < 0 || dik > 255) return true;
        char* q = nullptr;
        const unsigned long at = std::strtoul(p + 1, &q, 0);
        unsigned long n = 1;
        if (q && *q == '+') n = std::strtoul(q + 1, nullptr, 0);
        s_tk_dik = static_cast<int>(dik); s_tk_at = static_cast<unsigned>(at); s_tk_n = n ? static_cast<unsigned>(n) : 1u;
        return true;
    }();
    (void)s_tk_parsed;
    bool test = false;
    if (s_tk_dik >= 0 && g_det_frame >= s_tk_at && g_det_frame - s_tk_at < s_tk_n) {
        g_keys[s_tk_dik] = 0x80;
        test = true;
    }
    int first = -1, count = 0;
    for (int k = 0; k < 256; ++k)
        if (g_keys[k] & 0x80) { if (first < 0) first = k; ++count; }
    if (count == 0) return;
    static int s_lines = 0;
    if (s_lines < 64) {
        ++s_lines;
        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
            std::fprintf(lf, "DET-AMBIENT-KEY det_frame=%u dik=0x%02x keys_down=%d test=%d %s\n",
                         static_cast<unsigned>(g_det_frame), first, count, test ? 1 : 0, s_drop ? "dropped" : "LIVE");
            std::fclose(lf);
        }
    }
    if (s_drop) std::memset(g_keys, 0, sizeof(g_keys));
}

// B11 — single-shot keyboard poll. Saves prior state, fetches new state.
// Re-acquires on focus loss (DIERR_INPUTLOST / DIERR_NOTACQUIRED) so the
// next poll succeeds.
void PollKeyboard() {
    if (!g_kbd) return;
    std::memcpy(g_keys_prev, g_keys, sizeof(g_keys));
    HRESULT hr = g_kbd->GetDeviceState(sizeof(g_keys), g_keys);
    if (hr == DIERR_INPUTLOST || hr == DIERR_NOTACQUIRED) {
        g_kbd->Acquire();
        std::memset(g_keys, 0, sizeof(g_keys));
    } else if (FAILED(hr)) {
        std::memset(g_keys, 0, sizeof(g_keys));
    }
    DetAmbientKeys();
}

// --------------------------------------------------------------------------
// Scripted in-process nav demo (verification harness for the menu state machine).
//
// Enabled only when env var MASHED_NAV_DEMO is set. Drives the menu purely
// through the standalone's OWN in-process input path: it writes edge events
// directly into the g_keys / g_keys_prev buffers that PollKeyboard fills and
// UpdateMenuSelection reads — i.e. the exact same code path real keystrokes take,
// with NO OS-level input injection (no keybd_event / SendInput / SetForegroundWindow).
//
// At scripted frames it dumps the D3D9 backbuffer to a 24-bit BMP in verify/ so
// the push/pop/cursor-move transitions are captured without any screen-grab.
// --------------------------------------------------------------------------
bool g_nav_demo = false;
// Round-1 race-flow verification driver (env MASHED_RACE_DEMO=1). Like the nav
// demo, drives the REAL input path but launches a race from Challenge Select and
// captures the in-race 3D view. Defined below; also bypasses the focus gate.
bool g_race_demo = false;
// MASHED_PAUSE_DEMO=<nav|options|no|restart|quitrace|quitgame> (pair with MASHED_GOTO=6): scripted in-race pause-menu
// walk, captures under verify/pause/ (RunPauseDemoStep).
bool g_pause_demo = false;

// Dump the current backbuffer (post-Present is unavailable, so we grab the
// render target before Present, see RenderFrame) to a 24-bit BMP. Self-contained
// (no D3DX dependency). Returns true on success.
// ── D0.8: harness captures must not default into committed evidence dirs ─────
// Every verification driver below used to write straight into verify/race1/,
// verify/r4|r5|r6/ and verify/parity/ — 78 TRACKED files. A routine capture run
// therefore overwrote cited acceptance evidence silently; on 2026-08-15 a D0 run
// clobbered 16 of them, including the R6 exit stills D-11061 cites. They were
// recoverable only because they happened to be committed.
//
// VOut() reroutes every harness write under a per-run directory:
//     verify/run_<pid>/<relative path>
// Set MASHED_VERIFY_OUT to override the root. Passing MASHED_VERIFY_OUT=verify
// restores the old in-place behaviour, which is what you want when DELIBERATELY
// regenerating a cited artifact — the point is that it is now an explicit act.
const char* VOut(const char* rel) {
    static char root[MAX_PATH] = {};
    static bool init = false;
    if (!init) {
        init = true;
        char env[MAX_PATH] = {};
        if (GetEnvironmentVariableA("MASHED_VERIFY_OUT", env, sizeof(env)) > 0 && env[0])
            std::snprintf(root, sizeof(root), "%s", env);
        else
            std::snprintf(root, sizeof(root), "verify/run_%lu",
                          static_cast<unsigned long>(GetCurrentProcessId()));
    }
    // 4-slot rotation so a couple of live VOut() results can coexist in one call.
    static char buf[4][MAX_PATH];
    static int  slot = 0;
    char* out = buf[slot];
    slot = (slot + 1) & 3;
    std::snprintf(out, MAX_PATH, "%s/%s", root, rel);
    // Create the leading directories lazily; captures are rare so the cost is nil.
    for (char* p = out; *p; ++p) {
        if (*p == '/' || *p == '\\') {
            const char c = *p; *p = 0;
            CreateDirectoryA(out, nullptr);
            *p = c;
        }
    }
    return out;
}

// printf-style sibling of VOut: formats a RELATIVE path, then roots it. Keeps the
// format string a literal at every call site (VOut()'s return must never be used
// as a format string — it is a rotating buffer).
const char* VOut2(const char* fmt, ...) {
    char rel[MAX_PATH];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(rel, sizeof(rel), fmt, ap);
    va_end(ap);
    return VOut(rel);
}

// ── Dev window placement (MASHED_WIN_POS) ────────────────────────────────────
// Park the game window somewhere predictable so a test run does not land on top
// of whatever the user is doing. Values:
//
//   "left-bl"     bottom-left of the LEFTMOST monitor   (also -br / -tl / -tr)
//   "right-bl"    ... the RIGHTMOST monitor
//   "primary-bl"  ... the primary monitor
//   "s<N>-bl"     ... monitor N in EnumDisplayMonitors order, 1-based
//   "<x>,<y>"     absolute virtual-desktop coordinates
//
// Prefer the DIRECTIONAL selectors. Monitor "numbers" are ambiguous: Windows
// Display Settings numbering, EnumDisplayMonitors order and
// Screen.AllScreens order need not agree, and on this machine they do not --
// the physically-left monitor is AllScreens[3] / Enum index 3 while the user
// calls it "screen 2". "left" cannot be misread.
//
// Unset = leave the OS default. Never changes the window SIZE, only where it
// sits, so it cannot affect a capture: the backbuffer is dumped from the render
// target, not from the screen.
struct MonPick {
    int  mode;        // 0 = index, 1 = leftmost, 2 = rightmost, 3 = primary
    int  want;        // for mode 0
    int  idx;
    RECT work;
    bool got;
};

static BOOL CALLBACK PickMonitorCB(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
    MonPick* e = reinterpret_cast<MonPick*>(lp);
    ++e->idx;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoA(hm, &mi)) return TRUE;

    switch (e->mode) {
        case 0:
            if (e->idx == e->want) { e->work = mi.rcWork; e->got = true; return FALSE; }
            break;
        case 1:  // leftmost wins
            if (!e->got || mi.rcWork.left < e->work.left) { e->work = mi.rcWork; e->got = true; }
            break;
        case 2:  // rightmost wins
            if (!e->got || mi.rcWork.left > e->work.left) { e->work = mi.rcWork; e->got = true; }
            break;
        case 3:
            if (mi.dwFlags & MONITORINFOF_PRIMARY) { e->work = mi.rcWork; e->got = true; return FALSE; }
            break;
    }
    return TRUE;
}

void PlaceDevWindow(HWND hwnd) {
    char v[64] = {};
    if (!hwnd || GetEnvironmentVariableA("MASHED_WIN_POS", v, sizeof(v)) == 0 || !v[0])
        return;

    RECT wr{};
    if (!GetWindowRect(hwnd, &wr)) return;
    const int w = wr.right - wr.left, h = wr.bottom - wr.top;

    int x = 0, y = 0;
    int mode = -1, want = 0;
    const char* dash = std::strrchr(v, '-');

    if (dash && dash > v) {
        const std::size_t nlen = static_cast<std::size_t>(dash - v);
        if      (nlen == 4 && _strnicmp(v, "left",    4) == 0) mode = 1;
        else if (nlen == 5 && _strnicmp(v, "right",   5) == 0) mode = 2;
        else if (nlen == 7 && _strnicmp(v, "primary", 7) == 0) mode = 3;
        else if (v[0] == 's' && std::sscanf(v + 1, "%d", &want) == 1 && want >= 1) mode = 0;
    }

    if (mode >= 0) {
        MonPick e{mode, want, 0, {}, false};
        EnumDisplayMonitors(nullptr, nullptr, PickMonitorCB,
                            reinterpret_cast<LPARAM>(&e));
        if (!e.got) return;                       // no such monitor: leave it alone
        const char* c = dash + 1;                 // "bl" / "br" / "tl" / "tr"
        const bool bottom = (c[0] == 'b' || c[0] == 'B');
        const bool right  = (c[0] && (c[1] == 'r' || c[1] == 'R'));
        x = right  ? (e.work.right  - w) : e.work.left;
        y = bottom ? (e.work.bottom - h) : e.work.top;
    } else if (std::sscanf(v, "%d,%d", &x, &y) != 2) {
        return;                                   // unparseable: leave it alone
    }
    SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

bool DumpBackbufferBMP(const char* path) {
    if (!g_device) return false;
    IDirect3DSurface9* rt = nullptr;
    if (FAILED(g_device->GetRenderTarget(0, &rt)) || !rt) return false;
    D3DSURFACE_DESC d{};
    rt->GetDesc(&d);
    IDirect3DSurface9* sys = nullptr;
    bool ok = false;
    if (SUCCEEDED(g_device->CreateOffscreenPlainSurface(
            d.Width, d.Height, d.Format, D3DPOOL_SYSTEMMEM, &sys, nullptr)) && sys) {
        if (SUCCEEDED(g_device->GetRenderTargetData(rt, sys))) {
            D3DLOCKED_RECT lr{};
            if (SUCCEEDED(sys->LockRect(&lr, nullptr, D3DLOCK_READONLY))) {
                const int W = static_cast<int>(d.Width), H = static_cast<int>(d.Height);
                const int rowBytes = W * 3;
                const int pad = (4 - (rowBytes & 3)) & 3;
                const int imgSize = (rowBytes + pad) * H;
                const int fileSize = 54 + imgSize;
                std::FILE* f = std::fopen(path, "wb");
                if (f) {
                    unsigned char hdr[54] = {};
                    hdr[0]='B'; hdr[1]='M';
                    *reinterpret_cast<int*>(hdr+2)  = fileSize;
                    *reinterpret_cast<int*>(hdr+10) = 54;
                    *reinterpret_cast<int*>(hdr+14) = 40;
                    *reinterpret_cast<int*>(hdr+18) = W;
                    *reinterpret_cast<int*>(hdr+22) = H;   // bottom-up
                    *reinterpret_cast<short*>(hdr+26) = 1;
                    *reinterpret_cast<short*>(hdr+28) = 24;
                    *reinterpret_cast<int*>(hdr+34) = imgSize;
                    std::fwrite(hdr, 1, 54, f);
                    // Source is X8R8G8B8 (BGRA little-endian). Write bottom-up BGR.
                    const unsigned char* base = static_cast<const unsigned char*>(lr.pBits);
                    unsigned char* rowbuf = static_cast<unsigned char*>(std::malloc(rowBytes + pad));
                    if (rowbuf) {
                        for (int i = 0; i < pad; ++i) rowbuf[rowBytes + i] = 0;
                        for (int y = H - 1; y >= 0; --y) {
                            const unsigned char* src = base + y * lr.Pitch;
                            for (int x = 0; x < W; ++x) {
                                rowbuf[x*3+0] = src[x*4+0]; // B
                                rowbuf[x*3+1] = src[x*4+1]; // G
                                rowbuf[x*3+2] = src[x*4+2]; // R
                            }
                            std::fwrite(rowbuf, 1, rowBytes + pad, f);
                        }
                        std::free(rowbuf);
                        ok = true;
                    }
                    std::fclose(f);
                }
                sys->UnlockRect();
            }
        }
        sys->Release();
    }
    rt->Release();
    // Record the GameFlow state for EVERY capture, at the sink rather than at
    // each call site, so no driver can be forgotten. Parity comparisons need it:
    // TrackRenderer::Render does not run during Results (measured 2026-08-16,
    // verify/dsproof2/SETTLED.md), so a renderer A/B on a Results shot compares
    // two frames neither renderer drew. Classifying shots by FILENAME started
    // three wrong diagnoses; an unmeasured shot must be excludable by name.
    if (std::FILE* mf = std::fopen(kLogPath, "a")) {
        const char* mn = "?";
        switch (mashed_re::Race::GameFlow_Mode()) {
            case mashed_re::Race::GameMode::Frontend:    mn = "Frontend"; break;
            case mashed_re::Race::GameMode::LoadingRace: mn = "LoadingRace"; break;
            case mashed_re::Race::GameMode::InRace:      mn = "InRace"; break;
            case mashed_re::Race::GameMode::Results:     mn = "Results"; break;
        }
        const char* base = path;
        for (const char* p = path; *p; ++p)
            if (*p == '/' || *p == '\\') base = p + 1;
        std::fprintf(mf, "CAPMODE tag=%s mode=%s\n", base, mn);
        std::fclose(mf);
    }
    return ok;
}

// Inject a key edge (held this frame, released last frame) into the DInput state
// buffers so UpdateMenuSelection sees a rising edge. In-process only.
void NavDemoTap(unsigned char dik) {
    g_keys_prev[dik] = 0x00;   // was up last frame
    g_keys[dik]      = 0x80;   // held this frame -> rising edge
}

// Per-frame scripted driver. `phase` counts RenderFrame iterations after the
// menu is up. Returns true when the script has finished (caller quits).
// Screenshots are saved to verify/msm_*.bmp at the documented transitions.
void NavDemoLog(int phase, const char* what, bool ok) {
    std::FILE* lf = std::fopen(kLogPath, "a");
    if (lf) {
        std::fprintf(lf, "NAV_DEMO phase=%d %s ok=%d depth=%d screen=%d cur=%d nrec=%d\n",
                     phase, what, (int)ok, mashed_re::Frontend::Nav_Depth(),
                     mashed_re::Frontend::Nav_ScreenId(),
                     mashed_re::Frontend::Nav_Cursor(),
                     mashed_re::Frontend::Nav_RecordCount());
        std::fclose(lf);
    }
}

// State-driven interactive walk FROM THE BEGINNING (splash -> title ->
// press-button -> main menu -> the single-player setup chain -> back -> the
// Options branch). Drives the REAL input path (NavDemoTap injects key edges
// that UpdateMenuSelection consumes), so it proves end-to-end navigation, not
// just per-screen rendering. Captures verify/walk_*.bmp at each settled step
// and logs the live nav depth/screen/cursor. Step advances are gated on the
// observed frontend state (phase/modal) so they adapt to the variable
// splash/loading-modal timing.
bool RunNavDemoStep(int /*phase*/) {
    if (!g_nav_demo) return false;
    using namespace mashed_re::Frontend;
    static int step = 0, cool = 0;
    if (cool > 0) { --cool; return false; }
    const int ph = g_frontend_phase;
    const int modal = g_modal_step;
    auto cap = [&](const char* tag) {
        char path[160];
        std::snprintf(path, sizeof(path), "%s", VOut2("walk_%s.bmp", tag));
        NavDemoLog(step, tag, DumpBackbufferBMP(path));
    };
    switch (step) {
        // --- boot: wait for the title, then press the button ---
        case 0: if (ph >= 1) { cap("01_title"); step = 1; cool = 8; } return false;
        case 1: NavDemoTap(DIK_RETURN); step = 2; cool = 4; return false;   // press button
        case 2: { // wait for the loading modal to clear and the menu to be up
            // "Load Successful." (step 11) holds until confirm, as in the
            // original (FUN_0043d7c0 case 0xb), so the walk confirms it. The
            // confirm lands when the retired 1.1 s auto-dismiss fired (same
            // g_modal_timer_ms reference), so the walk_* captures keep their
            // timing. MASHED_NAV_DEMO_LS_HOLD_MS=<ms> holds it longer and
            // captures it again just before the confirm (02b, hold evidence).
            static const DWORD s_hold = [] {
                const char* e = std::getenv("MASHED_NAV_DEMO_LS_HOLD_MS");
                return (e && e[0]) ? static_cast<DWORD>(std::strtoul(e, nullptr, 0)) : 1100u;
            }();
            static int ls_shots = 0;
            if (ph == 3 && modal == 11 && g_boot_loadsuccess) {
                const DWORD el = DetTicks() - g_modal_timer_ms;
                if (ls_shots == 0 && g_modal_alpha >= 0xff && s_hold > 1100u) {
                    cap("02a_loadsuccess"); ls_shots = 1;
                }
                if (el > s_hold) {
                    if (s_hold > 1100u) cap("02b_loadsuccess_held");
                    ls_shots = 2;
                    NavDemoTap(DIK_RETURN);
                }
                return false;
            }
            if (ph == 3 && modal == 0) {
                NavDemoLog(step, ls_shots == 2 ? "loadsuccess_dismissed_by_confirm"
                                               : "loadsuccess_cleared_without_input", true);
                cap("02_mainmenu"); step = 3; cool = 6;
            }
            return false;
        }
        // --- main menu: Single Player (cursor starts at item 0) ---
        case 3: NavDemoTap(DIK_RETURN); step = 4; cool = 20; return false;  // -> Single Player (scr2)
        case 4: cap("03_singleplayer"); step = 5; cool = 6; return false;
        case 5: NavDemoTap(DIK_RETURN); step = 6; cool = 20; return false;  // Challenge Cup -> Colour (scr4)
        case 6: cap("04_colourselect"); step = 7; cool = 6; return false;
        case 7: NavDemoTap(DIK_RETURN); step = 8; cool = 20; return false;  // -> Ability Select (scr15)
        case 8: cap("05_abilityselect"); step = 9; cool = 6; return false;
        case 9: NavDemoTap(DIK_RETURN); step = 10; cool = 20; return false; // -> Challenge Select (scr6)
        case 10: cap("06_challengeselect"); step = 11; cool = 6; return false;
        // --- walk back out with ESC: depth 4 -> 0 needs FOUR pops ---
        case 11: NavDemoTap(DIK_ESCAPE); step = 12; cool = 18; return false;
        case 12: NavDemoTap(DIK_ESCAPE); step = 13; cool = 18; return false;
        case 13: NavDemoTap(DIK_ESCAPE); step = 14; cool = 18; return false;
        case 14: NavDemoTap(DIK_ESCAPE); step = 15; cool = 18; return false;
        case 15: cap("07_back_mainmenu"); step = 16; cool = 6; return false;  // expect depth 0 scr1
        // --- Options branch: DOWN x2 (Single->Multi->Options), ENTER ---
        case 16: NavDemoTap(DIK_DOWN); step = 17; cool = 8; return false;
        case 17: NavDemoTap(DIK_DOWN); step = 18; cool = 8; return false;
        case 18: cap("08_options_highlighted"); step = 19; cool = 6; return false;
        case 19: NavDemoTap(DIK_RETURN); step = 20; cool = 20; return false; // -> Options (scr8)
        case 20: cap("09_options"); step = 21; cool = 6; return false;
        case 21: NavDemoTap(DIK_RETURN); step = 22; cool = 20; return false; // Sound -> scr19
        case 22: cap("10_sound"); step = 23; cool = 6; return false;
        case 23: NavDemoTap(DIK_RIGHT); step = 24; cool = 8; return false;   // adjust slider
        case 24: cap("11_sound_adjusted"); step = 25; cool = 6; return false;
        case 25: NavDemoTap(DIK_ESCAPE); step = 26; cool = 18; return false; // pop to Options
        case 26: NavDemoTap(DIK_ESCAPE); step = 27; cool = 18; return false; // pop to main menu
        case 27: cap("12_back_mainmenu2"); step = 28; cool = 6; return false;
        case 28: NavDemoLog(step, "done", true); return true;
        default: return true;
    }
}

// Robust frontend parity-walk (env MASHED_PARITY=1). Single launch: visits every
// reachable non-race frontend screen via the nav SM and dumps a settled capture
// of each to verify/parity/re_s<scr>.bmp. The original-side counterpart
// (re/frida/frontend_parity.py) drives MASHED's FUN_0043d2a0 through the SAME
// screen list and dumps via the d3d9-shim on-demand req, so each screen is
// captured identically on both sides for a per-screen faithfulness diff. All
// menu items are visible per screen (the list shows them all), so a cursor-0
// settled shot exposes every option. Quits when the walk completes.
bool g_parity = false;
bool RunParityWalk(int phase) {
    using namespace mashed_re::Frontend;
    static const int kScr[] = { 1, 2, 3, 4, 6, 7, 8, 15, 16, 18,
                                19, 24, 29, 30, 31, 32, 33 };
    static const int kN = static_cast<int>(sizeof(kScr) / sizeof(kScr[0]));
    static int idx = -1;
    static DWORD goto_ms = 0;
    // Dwell on each screen by REAL TIME, not a frame counter — a fixed frame
    // count is shorter than the slide-in settle at high fps, so the old cool=14
    // captured mid-animation (user 2026-06-15). 1100ms lets the plate-grow/
    // slide finish AND is long enough to watch the walk.
    constexpr DWORD kDwellMs = 1100;
    if (g_frontend_phase < 3) { g_frontend_phase = 3; LogoOverlayFadeSet(0xff, -1); }
    if (idx == -1) {           // first: enter screen 0 of the list
        CreateDirectoryA("verify\\parity", nullptr);
        idx = 0; Nav_DevGoto(kScr[0]); goto_ms = DetTicks(); return false;
    }
    if (idx >= kN) return true;
    if (DetTicks() - goto_ms < kDwellMs) return false;   // wait for the animation to settle
    char path[128];
    std::snprintf(path, sizeof(path), "%s", VOut2("parity/re_s%d.bmp", kScr[idx]));
    DumpBackbufferBMP(path);
    NavDemoLog(phase, path, true);
    ++idx;
    if (idx >= kN) return true;
    Nav_DevGoto(kScr[idx]); goto_ms = DetTicks();
    return false;
}

// D-11057 config-edit verification driver (env MASHED_CFGEDIT_DEMO=1). Jumps
// straight to the game-setup screens (18/24) via Nav_DevGoto (in-process, no
// OS input needed — bypasses the g_active focus gate like the other demos),
// moves the cursor onto a config row with injected DOWN edges, then exercises
// RIGHT/LEFT through the REAL input path (UpdateMenuSelection's D-11057
// config-edit block), capturing a settled BMP after each edit. Pair with
// MASHED_DBG_CONFIGEDIT=1 to also get a text log line per applied edit
// (sid/cursor/all field values) in mashed_re.log. Captures land in
// verify/cfgedit_*.bmp. Returns true when finished (caller quits).
bool g_cfgedit_demo = false;
// MASHED_NAV_KEYS (U-9667 verification): a comma list of menu keys tapped one
// per MASHED_NAV_KEYS_GAP frames (default 30) once the menu is up (phase 3),
// e.g. MASHED_GOTO=1,2,4,6 MASHED_NAV_KEYS=d,u,e. Keys: u d l r e (enter)
// b (escape). Logs one NAV_KEYS line per frame from the first tap to the
// end of the script (depth, screen, slot cursor, challenge row, game mode,
// GameFlow mode) to the CWD-relative log, then quits. Feeds the same
// in-process edge injection as MASHED_NAV_DEMO, so it also bypasses the
// focus gate: do not type into the game window while it runs.
bool g_nav_keys = false;
static char g_nav_keys_list[128] = {};
static int  g_nav_keys_gap = 30;

bool RunNavKeysStep() {
    using namespace mashed_re::Frontend;
    static int frame = -1, idx = 0, wait = 0;
    static int nkeys = -1;
    static char keys[64];
    static int  holds[64];            // frames the key stays down after the press frame ("d*90")
    static int  holdLeft = 0;
    static unsigned char holdDik = 0;
    if (nkeys < 0) {
        nkeys = 0;
        for (const char* c = g_nav_keys_list; *c && nkeys < 64; ++c) {
            if (*c == ',' || *c == ' ') continue;
            keys[nkeys] = *c; holds[nkeys] = 0;
            if (c[1] == '*') { c += 2; while (*c >= '0' && *c <= '9') holds[nkeys] = holds[nkeys] * 10 + (*c++ - '0'); --c; }
            ++nkeys;
        }
    }
    if (holdLeft > 0) {               // keep the key down: held, not a new edge
        g_keys[holdDik] = 0x80; g_keys_prev[holdDik] = 0x80; --holdLeft;
    }
    if (frame < 0) {
        if (g_frontend_phase != 3 || g_modal_step != 0) return false;
        frame = 0;
        wait = g_nav_keys_gap;           // settle before the first tap
    }
    const char* tap = "-";
    if (wait > 0) {
        --wait;
    } else if (idx < nkeys) {
        const int hold = holds[idx];
        const char k = keys[idx++];
        unsigned char dik = 0;
        switch (k) {
            case 'u': dik = DIK_UP; break;     case 'd': dik = DIK_DOWN; break;
            case 'l': dik = DIK_LEFT; break;   case 'r': dik = DIK_RIGHT; break;
            case 'e': dik = DIK_RETURN; break; case 'b': dik = DIK_ESCAPE; break;
            default: break;
        }
        if (dik) NavDemoTap(dik);
        if (dik && hold > 0) { holdDik = dik; holdLeft = hold; }
        static char t[2]; t[0] = k; t[1] = 0; tap = t;
        wait = g_nav_keys_gap + hold;
    } else {
        return true;                     // script done, last gap elapsed
    }
    // rec= (PORT-STATE-03): FNV-1a 32 over menu records 0..29 (30 x 0x34 bytes, wherever MASHED_PORTSTATE_FRONTEND puts them).
    std::uint32_t recHash = 0x811c9dc5u;
    {
        const unsigned char* rb = reinterpret_cast<const unsigned char*>(Nav_Records());
        for (int i = 0; i < 30 * 0x34; ++i) { recHash ^= rb[i]; recHash *= 0x01000193u; }
    }
    std::FILE* lf = std::fopen(kLogPath, "a");
    if (lf) {
        std::fprintf(lf, "NAV_KEYS f=%d tap=%s depth=%d screen=%d cur=%d row=%d gm=%d sel=%d ea68=%d f1a4=%d flow=%d fph=%d opp=%d,%d,%d rec=%08x n=%d\n",
                     frame, tap, Nav_Depth(), Nav_ScreenId(), Nav_Cursor(),
                     Nav_ChallengeRow(), Nav_GameModeWord(),
                     Nav_GameState().sel_f184, Nav_GameState().ea68, Nav_NavFlagF1a4(),
                     static_cast<int>(mashed_re::Race::GameFlow_Mode()),
                     g_frontend_phase, Nav_GameState().ea98, Nav_GameState().ea9c, Nav_GameState().eaa0,
                     static_cast<unsigned>(recHash), Nav_RecordCount());
        std::fclose(lf);
    }
    ++frame;
    return false;
}
bool RunConfigEditDemo(int /*phase*/) {
    using namespace mashed_re::Frontend;
    static int step = 0, cool = 0;
    if (g_frontend_phase < 3) { g_frontend_phase = 3; LogoOverlayFadeSet(0xff, -1); }
    if (cool > 0) { --cool; return false; }
    auto cap = [&](const char* tag) {
        char path[160];
        std::snprintf(path, sizeof(path), "%s", VOut2("cfgedit_%s.bmp", tag));
        NavDemoLog(step, tag, DumpBackbufferBMP(path));
    };
    switch (step) {
        case 0: Nav_DevGoto(18); step = 1; cool = 10; return false;
        case 1: cap("s18_entry"); NavDemoTap(DIK_DOWN); step = 2; cool = 6; return false;    // cursor -> row1 (ea74)
        case 2: cap("s18_row1_before"); NavDemoTap(DIK_RIGHT); step = 3; cool = 6; return false;
        case 3: NavDemoTap(DIK_RIGHT); step = 4; cool = 6; return false;
        case 4: cap("s18_row1_after2right"); NavDemoTap(DIK_LEFT); step = 5; cool = 6; return false;
        case 5: cap("s18_row1_after1left"); NavDemoTap(DIK_DOWN); step = 6; cool = 6; return false; // cursor -> row2 (ea80)
        case 6: cap("s18_row2_before"); NavDemoTap(DIK_RIGHT); step = 7; cool = 6; return false;
        case 7: cap("s18_row2_afterright"); Nav_DevGoto(24); step = 8; cool = 10; return false;
        case 8: cap("s24_entry"); NavDemoTap(DIK_DOWN); step = 9; cool = 6; return false;    // cursor -> row1 (ea74)
        case 9: NavDemoTap(DIK_DOWN); step = 10; cool = 6; return false;                     // cursor -> row2 (ea90)
        case 10: cap("s24_row2_before"); NavDemoTap(DIK_RIGHT); step = 11; cool = 6; return false;
        case 11: cap("s24_row2_afterright"); NavDemoTap(DIK_LEFT); step = 12; cool = 6; return false;
        case 12: cap("s24_row2_after1left"); NavDemoLog(step, "done", true); return true;
        default: return true;
    }
}

// ROUND-1 race-flow verification driver (env MASHED_RACE_DEMO=1, paired with
// MASHED_GOTO=6 so we start parked on the Challenge Select screen). This proves
// the goal end-to-end through the REAL code paths: it injects an Enter edge
// (consumed by UpdateMenuSelection's sid==6 handler -> RaceTrackPizPath +
// g_track.Load + GameFlow_RequestRace), waits for the GameFlow LoadingRace->
// InRace gate, captures the in-race 3D track view, then injects an Esc edge
// (GameFlow_RequestExit -> Frontend) and captures the menu again. Captures land
// in verify/race1/. Returns true when finished (caller quits).
bool RunRaceDemoStep(int /*phase*/) {
    if (!g_race_demo) return false;
    static int step = 0, cool = 0;
    static DWORD t_ms = 0, res_ms = 0;
    static bool s_cap[3] = {};
    static const bool s_result_demo =
        GetEnvironmentVariableA("MASHED_RESULT_DEMO", nullptr, 0) > 0;
    static const bool s_drive_hold =
        GetEnvironmentVariableA("MASHED_DRIVE_HOLD", nullptr, 0) > 0;   // G2: hold InRace for sustained-drive calibration
    static const bool s_playthrough =
        GetEnvironmentVariableA("MASHED_PLAYTHROUGH", nullptr, 0) > 0;  // G4: wait for the REAL match to finish
    // G4: championship CUP — race MASHED_CUP rounds back-to-back, each a full natural race ->
    // results -> progression (autosave/unlock) -> re-enter the next round. Default 1 (single race).
    static int  cupRound = 0;
    static const int s_cup_n = [] {
        char b[8]; DWORD n = GetEnvironmentVariableA("MASHED_CUP", b, sizeof b);
        int v = (n > 0 && n < sizeof b) ? std::atoi(b) : 1;
        return v < 1 ? 1 : v;
    }();
    if (cool > 0) { --cool; return false; }
    const bool inrace = (mashed_re::Race::GameFlow_Mode() ==
                         mashed_re::Race::GameMode::InRace);
    const bool frontend = (mashed_re::Race::GameFlow_Mode() ==
                           mashed_re::Race::GameMode::Frontend);
    const bool results = (mashed_re::Race::GameFlow_Mode() ==
                          mashed_re::Race::GameMode::Results);
    auto cap = [&](const char* tag) {
        char path[160];
        std::snprintf(path, sizeof(path), "%s", VOut2("race1/%s.bmp", tag));
        NavDemoLog(step, tag, DumpBackbufferBMP(path));
        // Pickup acceptance (stage 1, rule P3): write the pickup draw's own
        // screen-space projection for the frame just captured, beside the BMP.
        // The acceptance mask is built from THESE discs, i.e. from geometry the
        // renderer projected through the matrices it drew with, never from a
        // colour class. No-op unless MASHED_DBG_PICKUPDUMP is set.
        mashed_re::D3d9Render::PickupField_WriteProjDump(path);
        // (GameFlow mode is logged for every capture inside DumpBackbufferBMP, so
        // no per-driver logging is needed here.)
        // WS-E lighting acceptance: log the player heading at capture time so
        // standalone shots can be heading-matched against original-side shots.
        // Standalone forward = {cos(yaw),0,sin(yaw)} (VehiclePhysicsRun adapter),
        // original heading = atan2(fwd +0x9dc, fwd +0x9d4) — same convention, so
        // wrapped car_yaw() compares directly with capture_relight_parity.py.
        if (inrace && g_track.car_ready()) {
            const float y = std::atan2(std::sin(g_track.car_yaw()),
                                       std::cos(g_track.car_yaw()));
            if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                std::fprintf(lf, "RELIGHT_CAP tag=%s heading=%.5f\n", tag, y);
                std::fclose(lf);
            }
        }
        // R10b diagnostic: dump the SIMULATION state at each capture as raw bit
        // patterns, so a rebuild-to-rebuild comparison can say whether the
        // divergence is in the sim or only in the pixels. %.5f would hide a
        // sub-epsilon split, which is exactly how an uninitialised-read drift
        // starts, so these are printed as hex u32 of the float bits.
        if (std::FILE* lf = std::fopen("log/r10b_sim.txt", "a")) {
            auto B = [](float f) { std::uint32_t u; std::memcpy(&u, &f, 4); return u; };
            float p[3] = {0, 0, 0};
            if (g_track.car_ready()) g_track.car_pos(p);
            std::fprintf(lf,
                "tag=%-20s frame=%-6u inrace=%d pos=%08X,%08X,%08X "
                "yaw=%08X spd=%08X t=%08X",
                tag, g_det_frame, inrace ? 1 : 0,
                B(p[0]), B(p[1]), B(p[2]),
                B(g_track.car_yaw()), B(g_track.car_speed()),
                B(g_track.race_time()));
            // (AI-car fields omitted while the E2'c A/B runs: ai_cars_ is
            // private in the pre-refactor header and this trace must compile
            // on BOTH sides of that comparison.)
            std::fputc('\n', lf);
            std::fclose(lf);
        }
    };
    switch (step) {
        case 0:  // settle on Challenge Select for ~0.6s, snapshot it, then Enter
            CreateDirectoryA("verify\\race1", nullptr);
            if (g_frontend_phase < 3 || g_modal_step != 0) return false;
            // [D-11059(a)] a cup round's results-dismissal now lands on the
            // cup-standings screen (kT5). Capture it (screen-5 reachability
            // evidence), then re-park on Challenge Select for the next round.
            if (frontend && mashed_re::Frontend::Nav_ScreenId() == 5) {
                if (t_ms == 0) { t_ms = DetTicks(); return false; }
                if (DetTicks() - t_ms < 600) return false;
                char sn[24];
                std::snprintf(sn, sizeof sn, "%02d_cupstandings", cupRound);
                cap(sn);
                mashed_re::Frontend::Nav_DevGoto(6);
                t_ms = 0; cool = 20; return false;
            }
            if (t_ms == 0) { t_ms = DetTicks(); return false; }
            if (DetTicks() - t_ms < 600) return false;
            cap("00_challengeselect");
            NavDemoTap(DIK_RETURN);   // -> sid==6 handler launches the race
            step = 1; t_ms = 0; return false;
        case 1:  // LoadingRace -> InRace; capture a few moments (start grid +
                 // mid-race) so at least one frames the track/cars well, then Esc.
            if (inrace) {
                if (t_ms == 0) t_ms = DetTicks();
                const DWORD el = DetTicks() - t_ms;
                // WS-E vehicle lighting: MASHED_DEMO_DRIVE=1 holds accel with
                // an oscillating steer so the player car actually TURNS —
                // required to see world-fixed (vs body-fixed) sun shading.
                // Pair with MASHED_DRIVE_HOLD; captures 01_turned_a/b below.
                static const bool s_demo_drive =
                    GetEnvironmentVariableA("MASHED_DEMO_DRIVE", nullptr, 0) > 0;
                static bool s_capt[2] = {};
                if (s_demo_drive) {
                    // donut: heading sweeps 360 deg in place, car stays in the
                    // open grid area. WS-E acceptance: capture when the wrapped
                    // yaw first enters each target window — the targets are the
                    // ORIGINAL-side shot headings (capture_relight_parity.py
                    // shots.json: orig_donut_01 = 0.00428, orig_donut_14 =
                    // -0.21650) so the pair is heading-matched, not time-matched.
                    g_keys[DIK_UP]   |= 0x80;            // held accel
                    g_keys[DIK_LEFT] |= 0x80;            // held steer
                    const float yw = std::atan2(std::sin(g_track.car_yaw()),
                                                std::cos(g_track.car_yaw()));
                    if (el >= 3000 && !s_capt[0] &&
                        std::fabs(yw - 0.00428f) < 0.05f) {
                        s_capt[0] = true; cap("01_turned_a");
                    }
                    if (el >= 3000 && !s_capt[1] &&
                        std::fabs(yw - (-0.21650f)) < 0.05f) {
                        s_capt[1] = true; cap("01_turned_b");
                    }
                }
                if (el >= 1800 && !s_cap[0]) { s_cap[0] = true; cap("01_grid");   }
                if (el >= 4200 && !s_cap[1]) { s_cap[1] = true; cap("01_inrace_track"); }
                if (el >= 6600 && !s_cap[2]) {
                    s_cap[2] = true; cap("01_action");
                    if (s_result_demo) {
                        // wait for the match-end -> results screen (don't Esc yet)
                        step = 4; t_ms = DetTicks();
                    } else if (!s_drive_hold) {
                        NavDemoTap(DIK_ESCAPE);   // RequestExit -> Frontend
                        step = 2; cool = 10;
                    }
                    // s_drive_hold: stay InRace, keep driving + logging (G2 calibration)
                }
                // [D3-SUBSTATE-SETTLE-ORDER] MASHED_DRIVE_HOLD_MS (harness only, default 30000 = unchanged): under
                // MASHED_SUBSTATE phase 3 holds ~776 frames before GO inside this window, so a D2 arm logs ~920 rows, not ~1630.
                static const int s_driveHoldMs = [] { const char* e = std::getenv("MASHED_DRIVE_HOLD_MS");
                                                      const int v = (e && e[0]) ? std::atoi(e) : 0;
                                                      return v > 0 ? v : 30000; }();
                if (s_drive_hold && s_cap[2] && el >= s_driveHoldMs) {
                    NavDemoTap(DIK_ESCAPE);   // held ~30s for calibration -> exit cleanly
                    step = 2; cool = 10;
                }
            } else if (results) {
                step = 4; t_ms = DetTicks();   // already in results
            } else if (frontend && t_ms != 0) {
                // safety: race ended before we captured -> don't hang. Capture
                // whatever's on screen and finish.
                cap("01_inrace_track");
                step = 3; cool = 4;
            }
            return false;
        case 2:  // confirm we returned to the menu after Esc
            if (frontend) { cap("02_back_to_menu"); step = 3; cool = 4; }
            return false;
        case 3:
            NavDemoLog(step, "race-demo done", true); return true;
        case 4:  // wait for the results screen, let it render, capture, then Esc
            if (results) {
                // capture grabs the *already-rendered* backbuffer, so settle a
                // few frames after entering Results so the overlay is on-screen.
                if (res_ms == 0) { res_ms = DetTicks(); return false; }
                if (DetTicks() - res_ms < 500) return false;
                { char cn[16]; std::snprintf(cn, sizeof cn, "%02d_results", cupRound); cap(cn); }
                NavDemoTap(DIK_ESCAPE);   // RequestExit -> Frontend
                NavDemoLog(step, "cup round done (results+progression)", true);
                if (cupRound + 1 < s_cup_n) {       // G4 CUP: more rounds -> race the next
                    ++cupRound;
                    s_cap[0] = s_cap[1] = s_cap[2] = false; t_ms = 0; res_ms = 0;
                    step = 0; cool = 30;            // back to Challenge Select -> re-enter
                } else {
                    step = 2; cool = 10;            // cup complete -> finish
                }
            } else if (DetTicks() - t_ms > (s_playthrough ? 300000u : 9000u)) {
                NavDemoTap(DIK_ESCAPE); step = 2; cool = 10;   // safety (G4: allow a full race)
            }
            return false;
        default: return true;
    }
}

// Window title = what this run is testing (2026-09-29, user request; replaces
// the B11/B13 held-key/slot debug title). Format:
//   Mashed RE | <label> | <game state>
// <label> is MASHED_TITLE when set (a harness or session names its test
// explicitly, e.g. "D3 U-D3-DRIVE bisect c5bcf71c"); otherwise every MASHED_*
// variable in this process's environment as NAME=value, which is exactly the
// run's test configuration (MASHED_MUTE and MASHED_TITLE are left out). No
// variables = "manual play". The environment is fixed for the process, so the
// label is built once. <game state> is the GameFlow mode, plus the frame index
// under MASHED_DETERMINISTIC (refreshed every 30 frames). SetWindowTextA runs
// only when the text changes.
void UpdateWindowTitle() {
    if (!g_hwnd) return;
    static char s_label[192] = {};
    static bool s_label_built = false;
    if (!s_label_built) {
        s_label_built = true;
        DWORD n = GetEnvironmentVariableA("MASHED_TITLE", s_label, sizeof s_label);
        if (n == 0 || n >= sizeof s_label) {
            s_label[0] = '\0';
            size_t len = 0;
            if (LPCH env = GetEnvironmentStringsA()) {
                for (LPCH p = env; *p; p += std::strlen(p) + 1) {
                    if (std::strncmp(p, "MASHED_", 7) != 0) continue;
                    if (std::strncmp(p, "MASHED_MUTE=", 12) == 0) continue;
                    if (std::strncmp(p, "MASHED_TITLE=", 13) == 0) continue;
                    const char* item = p + 7;             // drop the MASHED_ prefix
                    const size_t il = std::strlen(item);
                    const size_t need = il + (len ? 1 : 0);
                    if (len + need + 4 >= sizeof s_label) {
                        std::strcpy(s_label + len, " ...");
                        break;
                    }
                    if (len) s_label[len++] = ' ';
                    std::memcpy(s_label + len, item, il);
                    len += il;
                    s_label[len] = '\0';
                }
                FreeEnvironmentStringsA(env);
            }
            if (len == 0) std::strcpy(s_label, "manual play");
        }
    }
    const char* state = "menu";
    switch (mashed_re::Race::GameFlow_Mode()) {
        case mashed_re::Race::GameMode::Frontend:    state = "menu"; break;
        case mashed_re::Race::GameMode::LoadingRace: state = "loading race"; break;
        case mashed_re::Race::GameMode::InRace:
            state = mashed_re::Race::GameFlow_IsPaused() ? "race (paused)" : "race";
            break;
        case mashed_re::Race::GameMode::Results:     state = "results"; break;
    }
    char buf[256];
    if (g_det_clock) {
        std::snprintf(buf, sizeof buf, "Mashed RE | %s | %s | frame %u",
                      s_label, state, (g_det_frame / 30u) * 30u);
    } else {
        std::snprintf(buf, sizeof buf, "Mashed RE | %s | %s", s_label, state);
    }
    static char s_last[256] = {};
    if (std::strcmp(buf, s_last) == 0) return;
    std::memcpy(s_last, buf, sizeof s_last);
    SetWindowTextA(g_hwnd, buf);
}

// B13 — PgUp / PgDn cycle through uploaded atlas slots (the 8 Frontend.piz
// textures). Wraps. Reacts on rising edge only (otherwise a held key would
// blow through all 8 in two frames). Home key resets to slot 0.
void UpdateTitleSlotFromKeyboard() {
    if (!g_kbd || g_atlas_slot_count == 0) return;
    const bool pgup_now      = (g_keys[DIK_PGUP]      & 0x80) != 0;
    const bool pgup_prev     = (g_keys_prev[DIK_PGUP] & 0x80) != 0;
    const bool pgdn_now      = (g_keys[DIK_PGDN]      & 0x80) != 0;
    const bool pgdn_prev     = (g_keys_prev[DIK_PGDN] & 0x80) != 0;
    const bool home_now      = (g_keys[DIK_HOME]      & 0x80) != 0;
    const bool home_prev     = (g_keys_prev[DIK_HOME] & 0x80) != 0;
    if (pgdn_now && !pgdn_prev) {
        g_titlePickedSlot = (g_titlePickedSlot + 1u) % g_atlas_slot_count;
    }
    if (pgup_now && !pgup_prev) {
        g_titlePickedSlot = (g_titlePickedSlot + g_atlas_slot_count - 1u) % g_atlas_slot_count;
    }
    if (home_now && !home_prev) {
        g_titlePickedSlot = 0u;
    }
}

// Menu navigation, now driven by the ported state machine (Frontend/MenuNavSM,
// a port of MASHED's FUN_0043d2a0 + the kv-iterator FUN_0042ad90). Up/Down move
// the per-screen cursor over the REAL descriptor-table items (rising-edge);
// Enter pushes the highlighted item's child screen; Esc/Backspace pops one level.
// Replaces the old hand-rolled g_menu_selected clamp. Input arrives ONLY through
// this in-process DirectInput path (no global input injection).
//
// Returns true if Esc was pressed AT THE ROOT (caller should quit the app);
// otherwise Esc was consumed as a pop-back.
// R2-close — persisted menu settings (Sound screen, id 19). The original's
// Sound screen renders value widgets (Music/SFX/Insults Volume sliders 0..10
// plus an Insults Off/On toggle, adjusted LEFT/RIGHT — see the parity capture
// verify/parity/orig_sound.png) and persists through the save path. The
// standalone keeps a settings model persisted to its OWN file (never touches
// original/): mashed_re_settings.bin = 'MRES' magic + 4 int32 values.
struct MenuSettings {
    // Boot defaults pinned to the original's clean baselines (all-zero
    // gamesave): scr19 fills w=70/70/70 -> volumes 7, scr30 fill w=30 ->
    // gamma 3 (verify/parity_caps/orig_scr19_*/orig_scr30_*).
    std::int32_t music   = 7;   // 0..10
    std::int32_t sfx     = 7;   // 0..10
    std::int32_t insults = 7;   // 0..10
    std::int32_t insults_on = 2;  // tri-state 0=Off 1=Auto 2=Manual; the
                                  // original BOOTS at Manual (clean scr19
                                  // baseline shows "<- Manual ->")
    std::int32_t gamma = 3;     // 0..10 (screen 30 slider, user review #22)
    std::int32_t autosave = 1;  // 0=Off 1=On (screen 32 toggle, user review #23)
};
MenuSettings g_settings;
constexpr char kSettingsPath[] = "mashed_re_settings.bin";
// #16 (user review): the slider bar must move CONTINUOUSLY, not snap between the
// 11 discrete 0..10 steps. Keep the faithful 0..10 model but animate the drawn
// fill: g_sliderDisp lerps toward the target value each frame (music/sfx/insults/
// gamma) so the orange bar slides smoothly.
float g_sliderDisp[4] = { 7.f, 7.f, 7.f, 3.f };
// Real per-frame wall-clock seconds (for constant-speed display animations
// like the slider fill); updated once per RenderFrame, clamped to 0.1s.
float g_wall_dt = 0.016f;
// Set true once the frontend assets finish loading; gates the boot loading
// screen's auto-advance (so its duration tracks load time, with a min dwell).
bool  g_assets_loaded = false;

// Parity knob: MASHED_SETTINGS_DEFAULTS=1 ignores mashed_re_settings.bin and
// keeps the compiled defaults above (7/7/7/Manual = the original's clean
// baseline) except autosave, which it sets to Off (see LoadMenuSettings),
// so value-dependent rows (slider fills, insults text and its
// right arrow) are comparable in a draw-list diff. It also suppresses the
// save, so a run with the knob on never rewrites the user's file. Default OFF.
static bool SettingsDefaultsKnob() {
    static const bool s_on = [] {
        const char* e = std::getenv("MASHED_SETTINGS_DEFAULTS");
        return e && e[0] == '1';
    }();
    return s_on;
}

void SaveMenuSettings() {
    if (SettingsDefaultsKnob()) return;
    if (std::FILE* f = std::fopen(kSettingsPath, "wb")) {
        std::fwrite("MRES", 1, 4, f);
        std::fwrite(&g_settings, sizeof(g_settings), 1, f);
        std::fclose(f);
    }
}
void LoadMenuSettings() {
    if (SettingsDefaultsKnob()) {
        // The compiled autosave default (1, user review #23) is NOT the
        // original's baseline. FUN_00431240 picks its value id from
        // FUN_0040ad20 = [0x008a95ac] (0x004313f5), which reads 0 at screen 32
        // (scr32_fix/orig_measure_probe32.json; text trace id 0x59 "Off").
        // Writers of 0x008a95ac: 0x004098c6 / 0x004098eb store 0,
        // 0x00404ec1 copies [0x00828254], 0x0040ad34 is the setter. Under the
        // knob only, pin Off so the toggle row is comparable.
        g_settings.autosave = 0;
        return;
    }
    if (std::FILE* f = std::fopen(kSettingsPath, "rb")) {
        char magic[4] = {};
        MenuSettings s;
        if (std::fread(magic, 1, 4, f) == 4 && std::memcmp(magic, "MRES", 4) == 0 &&
            std::fread(&s, sizeof(s), 1, f) == 1) {
            g_settings = s;
        }
        std::fclose(f);
    }
}

// [WS-G4] Push the persisted option settings into the live subsystems they
// actually control: the Music/SFX volume sliders -> AudioEngine master volumes
// (0..10 -> 0..1); the Autosave toggle -> the campaign auto-save gate. Called at
// boot (after LoadMenuSettings) and after every Sound-screen change so the
// options aren't merely displayed but take real effect.
void ApplyOptionSettings() {
    mashed_re::Audio::SetMasterMusicVolume(g_settings.music / 10.0f);
    mashed_re::Audio::SetMasterSfxVolume(g_settings.sfx / 10.0f);
    mashed_re::Race::Campaign_SetAutosave(g_settings.autosave != 0);
}

// LEFT/RIGHT on the Sound screen adjusts the highlighted value and persists
// immediately (autosave-style). Rows: 0..2 = volumes (0..10), 3 = toggle.
void AdjustSoundSetting(int row, int dir) {
    auto clamp10 = [](int v) { return v < 0 ? 0 : (v > 10 ? 10 : v); };
    switch (row) {
        case 0: g_settings.music   = clamp10(g_settings.music   + dir); break;
        case 1: g_settings.sfx     = clamp10(g_settings.sfx     + dir); break;
        case 2: g_settings.insults = clamp10(g_settings.insults + dir); break;
        case 3: { // tri-state Off/Auto/Manual, dir-aware wrap (user review #21)
            int m = g_settings.insults_on + (dir >= 0 ? 1 : -1);
            g_settings.insults_on = (m < 0) ? 2 : (m > 2 ? 0 : m);
            break;
        }
        case 100: g_settings.gamma = clamp10(g_settings.gamma + dir); break; // gamma slider (#22)
        case 101: g_settings.autosave = (dir != 0) ? (g_settings.autosave ? 0 : 1)
                                                   : g_settings.autosave; break; // autosave toggle (#23)
        default: return;
    }
    SaveMenuSettings();
    ApplyOptionSettings();    // make the change take real effect immediately
}

// #18/#19: drive the Load/Save modal flow. step 0 dismisses; other steps set
// the body text id (Font36.piz/USA.DAT) + button mode. Keeps the current fade
// alpha so flow transitions don't re-fade.
void ModalGo(int step) {
    if (std::FILE* lf = std::fopen(kLogPath, "a")) { std::fprintf(lf, "MODAL step=%d ok_body=0x%x\n", step, g_modal_ok_body); std::fclose(lf); }
    g_modal_step     = step;
    g_modal_timer_ms = 0;
    g_modal_button_id = 0x2d;            // "Continue" (default)
    switch (step) {
        case 10: g_modal_body_id = 0x215; g_modal_yesno = true;  break; // load warn
        case 11: g_modal_body_id = 0x1bc; g_modal_yesno = false; break; // "Load Successful."
        case 20: g_modal_body_id = 0x1ca; g_modal_yesno = true;  break; // overwrite?
        case 21: g_modal_body_id = 0x233; g_modal_yesno = false;        // "Saving game data."
                 g_modal_timer_ms = DetTicks();              break; // auto-advance
        case 22: g_modal_body_id = 0x279; g_modal_yesno = false; break; // "Save successful."
        // Round-3: brief LOADING modal after press-button (auto-dismiss, no
        // buttons); the boot loading message is "Loading saved game data."
        // (0x231, NOT the bare "Loading" 0x222 — user 2026-06-14); and the
        // Exit-To-Windows quit confirm (body 0x34).
        case 30: g_modal_body_id = 0x231; g_modal_yesno = false;     // "Loading saved game data."
                 g_modal_button_id = -1;                                 // no button
                 g_modal_timer_ms = DetTicks();              break; // auto-advance
        case 40: g_modal_body_id = 0x34;  g_modal_yesno = true;  break; // quit-game confirm
        // [D-11057] continue-cup confirmation (FUN_0043dfd0 0xff240000 arm).
        // 50 = single-confirm (body 0x135, 1 button 0x2d "Continue"); 51 =
        // two-choice (body 0x136, buttons 0x2e/0x2f -> Yes/No). Both advance the
        // cup on confirm (Nav_ContinueCupConfirm -> push screen 7 + e9fc=3 when
        // ed6c==2). [residual: the 0x2e/0x2f button glyphs render as the standard
        // Yes/No; exact glyph parity is a FABLE HAND-OFF item.]
        case 50: g_modal_body_id = 0x135; g_modal_yesno = false;
                 g_modal_button_id = 0x2d;                       break; // single Continue
        case 51: g_modal_body_id = 0x136; g_modal_yesno = true;  break; // two-choice Yes/No
        // 52 = single-OK refusal popup, body id in g_modal_ok_body (FUN_0042bf30(id,0,1,0x2d,0,0)):
        // 0x24f no opponents (0xff420000, harvest L954-L964), 0xd6..0xd9 team composition (0xff3c0000).
        case 52: g_modal_body_id = g_modal_ok_body; g_modal_yesno = false;
                 g_modal_button_id = 0x2d;
                 break;                                              // single OK
        // Pause-menu confirms, 0x0043dfd0 select arms: FUN_0042bf30(0x32, 0xff1e0000, 2, 0x2e, 0x2f, 0) Restart Race,
        // (0x33, 0xff1f0000, ...) Quit Race, (0x34, 0xff200000, ...) Quit Game. Kind 2 = Yes/No (0x0043d7c0 case 2:
        // FUN_0042ae10 -> DAT_0067eac4 Yes, FUN_0042aeb0 -> DAT_0067eac5 No). Yes -> PauseConfirmYes.
        case 60: g_modal_body_id = 0x32;  g_modal_yesno = true;  break; // "Are you sure you want to restart the race?"
        case 61: g_modal_body_id = 0x33;  g_modal_yesno = true;  break; // "Are you sure you want to quit the race?"
        case 62: g_modal_body_id = 0x34;  g_modal_yesno = true;  break; // "Are you sure you want to quit the game?"
        default: g_modal_body_id = 0; g_modal_step = 0; g_modal_yesno = false; break;
    }
}
static void PauseConfirmYes(int step);   // defined after MenuLaunchRace

// [MATCH-T13-SEED-WRITER] Race/AiDifficultyReset.cpp, MASHED_DIFF360_LIVE (default OFF).
extern "C" bool __cdecl RaceDiff360Live_Enabled();
extern "C" void __cdecl RaceDiff360Live_TableInit(const char* site);

// Race launch shared by the two menu launch points (U-9667, 2026-10-12):
// FUN_0043dfd0 action 0xff260000 on Challenge Select (screens 6/7) for game
// modes 2..5 (LAB_0043f371, FUN_0043d2a0(0,2) + DAT_0067e914=1), and action
// 0xff420000 on screens 18/24 (harvest L954-1035, the same reload + e914=1).
// Was inline in the screen-6/7 confirm; moved out unchanged so screens 18/24
// reach it too. Track = Campaign_SelectedTrack(), set by the caller.
// PORT-STATE-01: the two exe call sites of the byte-matched 0x00430830 / 0x004309b0 outside MenuNavSM.cpp. Both
// bodies read DAT_0067e9fc; the bridge (Frontend/PortStateFrontend.h) puts the caller's value there for the call.
// s24 row 3 draws its arrows only when FUN_00430830(1) != 0 (0x0043b186..0x0043b199, 0x0043b35f..0x0043b388).
static bool SplitScreenArrowsLocked() {
    using namespace mashed_re::Frontend;
    const ModeWordScope bridge(kSite00430830Arrows, Nav_GameModeWord());
    const int ret = static_cast<int>(SplitScreenTrackAssignment(1));
    bridge.Result(ret);
    return ret == 0;
}
// The challenge launch gate's column, FUN_004309b0 on launchMode (the game mode with the standalone's 0 -> 3 default,
// or MASHED_GAME_MODE), as the hand core was called before.
static int FrontendModeIndexGate(int launchMode) {
    using namespace mashed_re::Frontend;
    const ModeWordScope bridge(kSite004309b0Gate, launchMode);
    const int ret = FrontendModeIndex();
    bridge.Result(ret);
    return ret;
}

// [PORT-COLOURSEL-OPPCOL 2026-11-10, U-9672] FUN_00413f90's table (0x00413f90: return &DAT_005f2b10), .data
// 0x005f2b10..0x005f2d7f of original/MASHED.exe.unpatched (only xref FUN_00413f90). Row = DAT_0067f17c * 0x30, tier
// +0x10 for mode 4 / +0x20 for mode 5, entry {count, c1, c2, c3}. Baked: the exe's image pad does not hold it
// (Compat/PortStateSeed.inc has no 0x005f2b10 entry).
static const std::int32_t kOppColourTable[13][3][4] = {
    {{1, 0, -1, -1}, {3, 2, 3, 4}, {2, 5, 1, 2}},     // 0x005f2b10
    {{2, 2, 3, -1}, {2, 3, 1, -1}, {3, 3, 4, 5}},     // 0x005f2b40
    {{3, 4, 1, 0}, {1, 5, -1, -1}, {1, 0, 1, 2}},     // 0x005f2b70
    {{3, 0, 3, 5}, {2, 1, 0, -1}, {3, 0, 1, 2}},      // 0x005f2ba0
    {{2, 0, 1, -1}, {3, 2, 3, 1}, {1, 3, 4, 2}},      // 0x005f2bd0
    {{2, 4, 5, -1}, {3, 3, 1, 4}, {3, 0, 1, 2}},      // 0x005f2c00
    {{3, 2, 3, 5}, {3, 4, 5, 1}, {3, 2, 4, 1}},       // 0x005f2c30
    {{3, 0, 2, 1}, {3, 1, 3, 5}, {3, 0, 1, 2}},       // 0x005f2c60
    {{3, 3, 5, 1}, {3, 5, 0, 2}, {3, 1, 0, 4}},       // 0x005f2c90
    {{2, 0, 1, 2}, {2, 3, 4, 5}, {1, 0, 1, 2}},       // 0x005f2cc0
    {{3, 1, 3, 5}, {1, 2, 4, 5}, {3, 2, 4, 5}},       // 0x005f2cf0
    {{3, 1, 2, 5}, {3, 3, 2, 5}, {3, 0, 1, 2}},       // 0x005f2d20
    {{3, 1, 0, 4}, {3, 0, 2, 3}, {3, 0, 1, 2}},       // 0x005f2d50
};

// The challenge launch's opponent colour loop (action 0xff260000, DAT_0067e9fc 3/4/5), one copy per event arm in the
// original: 0x80000 0x0043eb4a..0x0043ebb9, 0x50000 0x0043ec6d.., 0x20000/0x30000/0xb0000/0x60000 0x0043edfa..,
// 0x00000/0x10000/0xc0000 0x0043ef4f.., 0x90000/0xa0000 0x0043f080..; events 0x70000 / 0x40000 run none. For i = 1..count:
// c = c_i (0x0043eb74); if c == DAT_007f1a1c (read 0x0043eb76 / 0x0043ec98 / 0x0043ee26 / 0x0043ef7a / 0x0043f0ab), the
// first k in 0..5 with k != DAT_007f1a1c, k != c1, k != c2, k != c3 replaces it (0x0043eb86..0x0043eba2), none keeps c;
// stored at 0x007f1a2c + (i-1)*0x10 (0x0043eba4 / 0x0043eccc / 0x0043ee60 / 0x0043efac / 0x0043f0dc). Only the colour
// stores are ported (slot +0 / +4 and FUN_0040e480(i,2) are not). Returns the count written (0 = no loop).
static int ChallengeLaunchOpponentColours(int mode, int row) {
    const int ev = mashed_re::Race::RaceModes::EventType(mode, row);   // DAT_005f65c8 high word, -1 off the table
    if (ev < 0 || ev == 0x7 || ev == 0x4) return 0;
    if (row < 0 || row >= 13) return 0;
    const std::int32_t* e = kOppColourTable[row][mode - 3];
    const std::int32_t pc = *reinterpret_cast<const std::int32_t*>(0x007f1a1cu);
    int n = e[0];
    if (n > 3) n = 3;
    for (int i = 1; i <= n; ++i) {
        std::int32_t c = e[i];
        if (c == pc) {
            for (std::int32_t k = 0; k < 6; ++k) {
                if (k != pc && k != e[1] && k != e[2] && k != e[3]) { c = k; break; }
            }
        }
        *reinterpret_cast<std::int32_t*>(0x007f1a2cu + static_cast<std::uint32_t>(i - 1) * 0x10u) = c;
    }
    return n;
}

static int g_last_launch_mode = 3;   // the launchMode of the last MenuLaunchRace (pause-menu Restart Race reuses it)
static void MenuLaunchRace(int launchMode) {
    g_last_launch_mode = launchMode;
    char piz[160];
    RaceTrackPizPath(mashed_re::Race::Campaign_SelectedTrack(), piz, sizeof(piz));
    // [MATCH-PORTSTATE-GAMEFLOW] knob ON: the mode word is written before the course load, as the original's
    // frontend does (0x0043dfd0), and the phase word leaves the frontend (0x004929d0 case 1 -> 2).
    mashed_re::Race::GameModeState_PreLoad(launchMode);
    mashed_re::Race::GameModeState_SetPhase(2);
    if (g_track.Load(g_device, piz, kLogPath)) {
        mashed_re::Race::RaceConfig cfg;
        cfg.trackId  = mashed_re::Race::Campaign_SelectedTrack();
        cfg.gameMode = launchMode;
        // [brecipe] the launch mode is also the live game mode word DAT_0067e9fc, which the AI host's FUN_0042f6a0
        // then reads (TrackRenderer.cpp aib_round_type). MASHED_MODE_LIVE was deleted by D5-KNOBS-E4-MODE-REG.
        *reinterpret_cast<std::int32_t*>(0x0067e9fcu) = launchMode;
        // [MATCH-T13-SEED-WRITER] MASHED_DIFF360_LIVE=1: FUN_00413fa0 indexes the difficulty table by FUN_00430790
        // (= DAT_0067f17c). The exe keeps that row in Nav_ChallengeRow() (U-9667) and never stored it at 0x0067f17c, so
        // the knob binds it here, next to the game mode word. Default OFF.
        if (RaceDiff360Live_Enabled())
            *reinterpret_cast<std::int32_t*>(0x0067f17cu) = mashed_re::Frontend::Nav_ChallengeRow();
        // [#5 2026-09-07] 0x0067ea98 is the port's player-0 COLOUR cursor
        // (moved by CarSelectCycleColour -> FUN_00431b80), NOT the car
        // index — the old comment conflated the two. Drive cfg.cars[0].colour
        // from it so the RACE livery + voice bank show the picked colour
        // (RaceSession reads m_cfg.cars[].colour at spawn,
        // RaceSession.cpp:123/175). Cursor is 0..6 (0 = grey/no-selection
        // -> colour 0; 1..6 -> colour 0..5).
        // [2026-09-09 Ghidra, Mashed_pool14] In the ORIGINAL the committed
        // colour is the per-profile CHOICE field 0x0067eaf0 + 12*profile:
        // FUN_004332a0 (0x004332a0) moves it IN PLACE on L/R (clamped 0..6)
        // while DAT_007f1a0c == 0x1000, and FUN_004335f0 (0x004335f0) reads
        // it for the icon tint. There is no ea98 -> eaf0 copy in the
        // original; the port's ea98 cursor is a port-side construct, so
        // the confirm block below synthesises eaf0 from it. [SCOPED]
        const std::int32_t colcur =
            *reinterpret_cast<const std::int32_t*>(0x0067ea98u);
        cfg.cars[0].colour = (colcur >= 1 && colcur <= 6) ? colcur - 1 : 0;
        // [PORT-COLOURSEL-COMMIT, U-9672] MASHED_COLOURSEL_ICON in the cup flow (FUN_00430760's mode set): the
        // original's livery is slot 0's DAT_007f1a1c (FUN_0040d110, TrackRenderer.cpp ResolveCarLiveries), which the
        // colour-select confirm commits from the choice 0x0067f0c0 (0x0043e56c..0x0043e57e, MenuNavSM
        // ApplyActionGameMode). The 0..5 range guard is the port's colour table bound.
        if (mashed_re::Frontend::ColourSelIcon_On() &&
            (launchMode == 2 || launchMode == 10 || (launchMode >= 3 && launchMode <= 5))) {
            const std::int32_t slotcol = *reinterpret_cast<const std::int32_t*>(0x007f1a1cu);
            cfg.cars[0].colour = (slotcol >= 0 && slotcol <= 5) ? slotcol : 0;
        }
        // [PORT-COLOURSEL-OPPCOL, U-9672] ICON on, cup modes 3/4/5: the opponents' colours of the challenge launch
        // (ChallengeLaunchOpponentColours, row = DAT_0067f17c = Nav_ChallengeRow()), which the livery reads per slot as
        // slot 0's (FUN_0040d110). Slots past the entry's count keep the old value (0). PREREG
        // verify/portstate_20261109/PREREG_COLOURSEL_OPPCOL.md.
        if (mashed_re::Frontend::ColourSelIcon_On() && launchMode >= 3 && launchMode <= 5) {
            const int nopp = ChallengeLaunchOpponentColours(launchMode, mashed_re::Frontend::Nav_ChallengeRow());
            for (int i = 1; i <= nopp; ++i) {
                const std::int32_t oc = *reinterpret_cast<const std::int32_t*>(0x007f1a1cu + static_cast<std::uint32_t>(i) * 0x10u);
                cfg.cars[i].colour = (oc >= 0 && oc <= 5) ? oc : 0;
            }
        }
        char cc[8] = {};
        if (GetEnvironmentVariableA("MASHED_CAR_COLOUR", cc, sizeof(cc)) > 0)
            cfg.cars[0].colour = std::atoi(cc);
        // Car index is a SEPARATE selection (not yet an interactive screen);
        // default car 0 (Advantage), MASHED_CAR_SEL overrides for dev.
        int carSel = 0;
        char cs[8] = {};
        if (GetEnvironmentVariableA("MASHED_CAR_SEL", cs, sizeof(cs)) > 0)
            carSel = std::atoi(cs);
        if (carSel < 0) carSel = 0;
        cfg.cars[0].carIndex = carSel;
        // [WS-G1] Real per-mode race rule (replaces the old
        // MASHED_RACE_MODE/MASHED_LAPS env scaffold). Derive the
        // original's race rule (DAT_007f0fd0, 0..10) from the real game
        // mode + track via the cup event-type table, then collapse it
        // onto the standalone's two objectives via the proximity-
        // elimination split proven in FUN_00410d10 (elimination runs
        // for every rule except {5,7}). The default (mode 3, track 0)
        // -> event 0x9 -> rule 0 -> elimination (unchanged demo default).
        // RE map: re/analysis/game_mode_rules_REmap_20260616.md.
        cfg.raceRule = mashed_re::Race::RaceModes::RaceRule(cfg.gameMode,
                                                            cfg.trackId);
        // [D-11053] MP/quick-race rule dispatch (race-launch action
        // 0xff420000, FUN_0043dfd0; byte-verified 0x0043f792..0x0043f7cf:
        // MOV EAX,[0x0067ea88]; length 0 -> rule 0 @0x0043f7a7, 1 ->
        // rule 1 @0x0043f7b8, 2 -> rule 2 @0x0043f7c5 + team flag
        // DAT_0067ea64=1 @0x0043f7ca — teams are a standalone residual).
        // Applies to the MP family (modes 6..9); mode 10 (quick race)
        // leaves rule 0 (its 0xff420000 branch writes no rule). Game
        // length = nav ea88 (DAT_0067ea88), MASHED_GAME_LENGTH overrides;
        // MASHED_MP_RULES=0 reverts to the championship-path rule.
        {
            static const bool s_mprules = [] {
                const char* e = std::getenv("MASHED_MP_RULES");
                return !(e && e[0] == '0');
            }();
            if (s_mprules && cfg.gameMode >= 6 && cfg.gameMode <= 9) {
                int glen = mashed_re::Frontend::Nav_GameState().ea88;
                char gl[8] = {};
                if (GetEnvironmentVariableA("MASHED_GAME_LENGTH", gl,
                                            sizeof(gl)) > 0)
                    glen = std::atoi(gl);
                cfg.raceRule =
                    mashed_re::Race::RaceModes::RaceRuleFromGameLength(glen);
            }
        }
        cfg.raceMode = mashed_re::Race::RaceModes::RaceModeForObjective(
                           cfg.raceRule);
        // Dev overrides (verification only), applied after the real
        // derivation: MASHED_RACE_MODE forces elim/laps, MASHED_LAPS the
        // lap target.
        char rm[8] = {};
        if (GetEnvironmentVariableA("MASHED_RACE_MODE", rm, sizeof(rm)) > 0)
            cfg.raceMode = (rm[0] == 'l' || rm[0] == 'L' || rm[0] == '1') ? 1 : 0;
        char lp[8] = {};
        if (GetEnvironmentVariableA("MASHED_LAPS", lp, sizeof(lp)) > 0) {
            int nl = std::atoi(lp); if (nl > 0) cfg.laps = nl;
        }
        // Hand the engine + device to GameFlow so RaceSession::Begin can
        // spawn the cars + start the match (activates the real sim).
        mashed_re::Race::GameFlow_RequestRace(cfg, &g_track, g_device);
    }
}

// ---------------------------------------------------------------------------
// In-race PAUSE MENU (playtest 2026-11-22, "pause menu is completely different"). Replaces the hand-written
// "PAUSED / [ESC] Resume / [ENTER] Quit to Menu" stand-in. The original's pause is frontend screen 0 drawn as a
// full frontend frame, reached through a fade through black:
//   - In 0x004929d0 case 3: FUN_0042f6a0() (DAT_0067e9fc) != 0xb and FUN_0040e350() (DAT_0063ba8c) != 0xb, != 9,
//     then FUN_00432080(FUN_005c9d00()) != 0 -> mode 5. 0x00432080 needs DAT_0067eca4 == 0 and the pause action
//     edge (pad byte +9, 0x007f1041 / 0x007f1501), then sets DAT_0067eca4 = 1, clears the nav stack and stores
//     DAT_0067ecac = 0 (0x005c9d00 returns 0).
//   - The tick 0x0043dfd0 ramps DAT_0067eca8 (the alpha of 0x0042aae0's full-screen black quad) per DAT_0067eca4:
//     1: += (int)(dt * 1000) [0x005cc9fc], at >= 0xff -> 2 and FUN_0043d2a0(DAT_0067ecac, 0) (push screen 0);
//     2: += (int)(dt * -500) [0x005cda88], below 0 -> 3 (menu takes input); 4: += (int)(dt * 1000), at >= 0xff and
//     once FUN_004325c0 reports the records settled -> 5; 5: += (int)(dt * -800) [0x005cd8f8], at <= 0 -> 0.
//     dt = DAT_007f1004 = 0x32 * (1/3000) [0x005cc948] every frame (0x00493390 stores 0x32 at 0x004933d5).
//   - Modes in 0x004929d0: mode 5 -> 4 when DAT_0067eca4 == 2, 4 -> 6 when == 5, 6 -> 3 when == 0. 0x00492d30 runs the race
//     tick FUN_004111c0 only in modes 3 and 6, so the sim stays frozen through DAT_0067eca4 1..4.
//   - Render 0x00492e90: mode 5 = race + FUN_0043c5b0 (eca4 == 1: the black quad only); mode 4 = 0x00492e60 +
//     FUN_0043c5b0 (chrome while eca4 < 5, records while eca4 < 4, quad between them) + 0x00433f40 modal; mode 6 =
//     race + quad, or nothing (black) while DAT_007719c8 = (DAT_0067eca8 >= 200).
//   - Screen 0 (kT0) flag run: ff0b/ff0c (up/down), ff10 (select), ff12. No ff11, so Back does nothing there, and the
//     pause key is only read in mode 3, so ESC does nothing on the pause menu.
//   - Select arms in 0x0043dfd0: 0xff150000 Continue = FUN_0043d2a0(0, 2) + DAT_0067e914 = 1 (eca4 -> 4);
//     0xff500000 Options = push 8; 0xff1e0000 / 0xff1f0000 / 0xff200000 = FUN_0042bf30(0x32 / 0x33 / 0x34, code, 2,
//     0x2e, 0x2f, 0), whose Yes runs 0x0043d7c0's case -0xe20000 / -0xe10000 / -0xe00000 (see PauseConfirmYes).
// ---------------------------------------------------------------------------
struct PauseMenuState {
    int phase = 0;     // DAT_0067eca4 analogue while a race is live (0 = closed)
    int alpha = 0;     // DAT_0067eca8 analogue (0x0042aae0 quad alpha)
    bool restarting = false;   // standalone: hold eca4 4 -> 5 until the relaunch reaches InRace
};
static PauseMenuState g_pause;
static bool g_menu_anim_settled = true;   // last Nav_AnimTick() result (FUN_004325c0 return)
constexpr float kPauseDt = 50.0f * 3.3333333e-4f;   // DAT_007f1004 with DAT_007f1000 = 0x32 (0x0049351f, 0x004933d5)

static bool PauseRaceLive() {
    const auto m = mashed_re::Race::GameFlow_Mode();
    return m == mashed_re::Race::GameMode::InRace || m == mashed_re::Race::GameMode::LoadingRace;
}
// Mode 4 frames (eca4 2..4): the frontend frame is drawn instead of the race.
static bool PauseShowsFrontend() { return g_pause.phase >= 2 && g_pause.phase <= 4 && PauseRaceLive(); }
// The draw 0x0043c5b0 draws the records only while DAT_0067eca4 < 4.
static bool PauseHidesRecords()  { return g_pause.phase >= 4 && PauseRaceLive(); }
// The 0x004929d0 case 3 gate in front of FUN_00432080, plus its own DAT_0067eca4 == 0 test.
static bool PauseAllowed() {
    if (g_pause.phase != 0) return false;
    if (mashed_re::Race::GameFlow_Mode() != mashed_re::Race::GameMode::InRace) return false;
    if (mashed_re::Frontend::Nav_GameModeWord() == 0xb) return false;          // FUN_0042f6a0 = DAT_0067e9fc
    const int ba8c = *reinterpret_cast<const int*>(0x0063ba8cu);               // FUN_0040e350 = DAT_0063ba8c
    return ba8c != 0xb && ba8c != 9;
}
static void PauseOpen() {
    g_pause.phase = 1;                                   // 0x00432080: DAT_0067eca4 = 1
    g_pause.alpha = 0;
    g_pause.restarting = false;
    mashed_re::Frontend::Nav_PauseSnapshotSave();        // standalone flow, see MenuNavSM.h
    mashed_re::Race::GameFlow_SetPaused(true);           // mode 5: no race tick
    if (std::FILE* lf = std::fopen(kLogPath, "a")) { std::fprintf(lf, "PAUSE open\n"); std::fclose(lf); }
}
// DAT_0067e914 = 1: the next 0x0043dfd0 frame sets DAT_0067eca4 = 4.
static void PauseClose() { g_pause.phase = 4; }

// One 0x0043dfd0 frame of the fade word, see the block comment.
static void PauseTick() {
    if (g_pause.phase == 0) return;
    if (!PauseRaceLive()) { g_pause = PauseMenuState{}; return; }   // the race ended under the menu
    switch (g_pause.phase) {
        case 1:
            g_pause.alpha += static_cast<int>(kPauseDt * 1000.0f);    // [0x005cc9fc]
            if (g_pause.alpha >= 0xff) {
                g_pause.alpha = 0xff;
                g_pause.phase = 2;
                mashed_re::Frontend::Nav_PauseEnter(0);              // FUN_0043d2a0(DAT_0067ecac = 0, 0)
            }
            break;
        case 2:
            g_pause.alpha += static_cast<int>(kPauseDt * -500.0f);    // [0x005cda88]
            if (g_pause.alpha < 0) { g_pause.alpha = 0; g_pause.phase = 3; }
            break;
        case 4:
            // At 0x00440a0c the eca4 4 arm calls FUN_004325c0 itself (the records are not drawn in this phase, so
            // RenderFrame's anim tick does not run).
            g_menu_anim_settled = mashed_re::Frontend::Nav_AnimTick();
            g_pause.alpha += static_cast<int>(kPauseDt * 1000.0f);    // [0x005cc9fc]
            if (g_pause.alpha < 0xff) break;
            g_pause.alpha = 0xff;
            if (!g_menu_anim_settled) break;                          // FUN_004325c0 == 0
            if (g_pause.restarting &&
                mashed_re::Race::GameFlow_Mode() != mashed_re::Race::GameMode::InRace) break;
            g_pause.phase = 5;                                        // mode 4 -> 6: the race tick runs again
            mashed_re::Frontend::Nav_PauseSnapshotRestore();
            mashed_re::Race::GameFlow_SetPaused(false);
            break;
        case 5:
            g_pause.alpha += static_cast<int>(kPauseDt * -800.0f);    // [0x005cd8f8]
            if (g_pause.alpha <= 0) g_pause = PauseMenuState{};       // mode 6 -> 3
            break;
        default: break;
    }
}

// The fade 0x0042aae0: full-screen quad, colour (DAT_0067eca8 << 24), src alpha / inv src alpha, drawn when the word != 0.
static void PauseDrawFade() {
    if (g_pause.phase == 0 || g_pause.alpha == 0 || !g_bridge_installed) return;
    std::uint32_t uvf[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};
    // Mode 6 with DAT_007719c8 = (DAT_0067eca8 >= 200): 0x00492e90 draws nothing over the black clear.
    const std::uint32_t a = (g_pause.phase == 5 && g_pause.alpha >= 200)
        ? 0xff000000u : (static_cast<std::uint32_t>(g_pause.alpha & 0xff) << 24);
    HudIm2DQuad(0, 0.f, 0.f, 640.f * kVScale, 480.f * kVScale, a, uvf);
}

// Yes on the three pause confirms, 0x0043d7c0 after the modal fades out (DAT_0067eac4 = Yes).
static void PauseConfirmYes(int step) {
    using namespace mashed_re::Frontend;
    if (step == 60 && !PauseRaceLive()) {
        // Screen 0 reached in the frontend (Back from 7 after Quit Race): no race to restart. The original's arm
        // still calls FUN_0040de10 and sets DAT_0067e914 = 1 there; what the frontend then shows is not observed
        // [UNCERTAIN U-9804]. Here it only reloads the screen.
        Nav(0, kNavReload);
    } else if (step == 60) {
        // case -0xe20000: FUN_0043d2a0(0, 2); FUN_0040de10 (race re-init); DAT_0067e914 = 1; FUN_004298c0.
        // Standalone: the race is relaunched with the same configuration through the launch path; the original
        // re-inits in place (0x0040de10 -> 0x0040ddb0 / 0x00411750, DAT_0063ba8c = 1, 0x00405420) without reloading
        // the course piz. FUN_004298c0 zeroes DAT_0067d99c / d994 / d98c / 008991bc, which have no reader here.
        Nav(0, kNavReload);
        mashed_re::Race::GameFlow_EndRaceForRestart();
        Nav_PauseSnapshotRestore();      // MenuLaunchRace reads the frontend's launch state
        MenuLaunchRace(g_last_launch_mode);
        Nav_PauseSnapshotSave();         // keep it for the 4 -> 5 restore
        g_pause.restarting = true;
        PauseClose();
    } else if (step == 61 || step == 62) {
        // case -0xe10000 (Quit Race): FUN_00493570 (DAT_0077196c = 1: 0x004929d0 mode 4 -> 1), DAT_0067f1a8 = 0,
        // FUN_0043d2a0(7, 0), FUN_0040de10, DAT_0067e9fc = 3 when DAT_0067ed6c != 0.
        // case -0xe00000 (Quit Game): FUN_00493580 (DAT_00771970 = 1: mode 4 -> 1), FUN_0042b950
        // (DAT_007f1a0c = 0x1000), FUN_0043d2a0(1, 0), FUN_0040de10.
        // DAT_0067eca4 stays 3: the frontend continues on the pushed screen with no fade. The push lands on the
        // pause stack [cleared slot, 0], as in the original. DAT_0067f1a8 and DAT_007f1a0c have no reader here.
        const bool inRace = PauseRaceLive();
        g_pause = PauseMenuState{};
        Nav_PauseSnapshotDrop();
        if (inRace) mashed_re::Race::GameFlow_RequestExit();
        if (step == 61) {
            Nav(7, kNavPush);
            if (Nav_GameState().flag_ed6c != 0) Nav_GameModeWord() = 3;
        } else {
            Nav(1, kNavPush);
        }
    }
    ModalGo(0);
}

// MASHED_PAUSE_DEMO driver (capture aid, pair with MASHED_GOTO=6): launches the race from Challenge Select, opens the
// pause menu with PauseOpen() 600 frames in, then runs one scenario script. Frame-counted (no wall-clock waits), so a
// rerun with MASHED_DBG_DRAWSTREAM=N:M lands on the frames the log names (ds=). Captures: verify/pause/<tag>.bmp,
// log lines "PAUSE_DEMO tag=..." in the standalone log.
static bool RunPauseDemoStep() {
    using namespace mashed_re::Frontend;
    struct Op { char op; int arg; const char* tag; };
    static const Op kOpen[] = {
        {'C',0,"race_before"}, {'O',0,nullptr}, {'W',6,nullptr}, {'C',0,"fade_in"}, {'P',2,nullptr}, {'W',2,nullptr},
        {'C',0,"reveal"}, {'P',3,nullptr}, {'W',60,nullptr}, {'C',0,"cur0"}, {'S',0,nullptr} };
    static const Op kNav[] = {
        {'D',0,nullptr}, {'W',20,nullptr}, {'C',0,"cur1"}, {'D',0,nullptr}, {'W',20,nullptr}, {'C',0,"cur2"},
        {'D',0,nullptr}, {'W',20,nullptr}, {'C',0,"cur3"}, {'D',0,nullptr}, {'W',20,nullptr}, {'C',0,"cur4"},
        {'U',0,nullptr}, {'W',8,nullptr}, {'U',0,nullptr}, {'W',8,nullptr}, {'U',0,nullptr}, {'W',8,nullptr},
        {'U',0,nullptr}, {'W',8,nullptr}, {'C',0,"cur0_again"}, {'X',0,nullptr}, {'W',20,nullptr}, {'C',0,"esc_noop"},
        {'B',0,nullptr}, {'W',20,nullptr}, {'L',0,"bks_noop"}, {'E',0,nullptr}, {'W',4,nullptr}, {'C',0,"close_fade"},
        {'P',5,nullptr}, {'C',0,"close_reveal"}, {'P',0,nullptr}, {'W',60,nullptr}, {'C',0,"resumed"}, {'Q',0,nullptr} };
    static const Op kOptions[] = {
        {'D',0,nullptr}, {'W',20,nullptr}, {'E',0,nullptr}, {'W',40,nullptr}, {'C',0,"options"}, {'X',0,nullptr},
        {'W',40,nullptr}, {'C',0,"options_back"}, {'U',0,nullptr}, {'W',10,nullptr}, {'E',0,nullptr}, {'P',0,nullptr},
        {'W',30,nullptr}, {'L',0,"resumed"}, {'Q',0,nullptr} };
    static const Op kNo[] = {
        {'D',0,nullptr}, {'D',0,nullptr}, {'D',0,nullptr}, {'W',20,nullptr}, {'E',0,nullptr}, {'W',40,nullptr},
        {'C',0,"quitrace_modal"}, {'X',0,nullptr}, {'W',30,nullptr}, {'C',0,"modal_no"}, {'U',0,nullptr},
        {'U',0,nullptr}, {'U',0,nullptr}, {'W',10,nullptr}, {'E',0,nullptr}, {'P',0,nullptr}, {'L',0,"resumed"},
        {'Q',0,nullptr} };
    static const Op kRestart[] = {
        {'D',0,nullptr}, {'D',0,nullptr}, {'W',20,nullptr}, {'E',0,nullptr}, {'W',40,nullptr}, {'C',0,"restart_modal"},
        {'E',0,nullptr}, {'W',2,nullptr}, {'L',0,"restart_yes"}, {'P',0,nullptr}, {'W',60,nullptr},
        {'C',0,"restarted"}, {'Q',0,nullptr} };
    static const Op kQuitRace[] = {
        {'D',0,nullptr}, {'D',0,nullptr}, {'D',0,nullptr}, {'W',20,nullptr}, {'E',0,nullptr}, {'W',40,nullptr},
        {'C',0,"quitrace_modal"}, {'E',0,nullptr}, {'W',40,nullptr}, {'C',0,"quitrace_done"}, {'X',0,nullptr},
        {'W',40,nullptr}, {'C',0,"quitrace_back"}, {'Q',0,nullptr} };
    static const Op kQuitGame[] = {
        {'D',0,nullptr}, {'D',0,nullptr}, {'D',0,nullptr}, {'D',0,nullptr}, {'W',20,nullptr}, {'E',0,nullptr},
        {'W',40,nullptr}, {'C',0,"quitgame_modal"}, {'E',0,nullptr}, {'W',40,nullptr}, {'C',0,"quitgame_done"},
        {'X',0,nullptr}, {'W',20,nullptr}, {'L',0,"quitgame_esc_noop"}, {'Q',0,nullptr} };
    static int stage = 0, pc = 0, wait = 0, guard = 0;
    static const Op* script = nullptr;
    if (!script) {
        char sc[16] = {};
        GetEnvironmentVariableA("MASHED_PAUSE_DEMO", sc, sizeof sc);
        script = !std::strcmp(sc, "options") ? kOptions : !std::strcmp(sc, "no") ? kNo
               : !std::strcmp(sc, "restart") ? kRestart : !std::strcmp(sc, "quitrace") ? kQuitRace
               : !std::strcmp(sc, "quitgame") ? kQuitGame : kNav;
        CreateDirectoryA("verify", nullptr);
        CreateDirectoryA("verify\\pause", nullptr);
    }
    const auto mode = mashed_re::Race::GameFlow_Mode();
    auto log = [&](const char* tag) {
        for (const char* path : {kLogPath, VOut("pause/pause_demo.txt")})
        if (std::FILE* lf = std::fopen(path, "a")) {
            std::fprintf(lf, "PAUSE_DEMO tag=%s ds=%d phase=%d alpha=%d mode=%d paused=%d sid=%d depth=%d cur=%d "
                             "modal=%d race_t=%.3f cd=%.3f\n", tag, mashed_re::D3d9Render::DrawStreamDump_FrameIndex(),
                         g_pause.phase, g_pause.alpha, static_cast<int>(mode),
                         static_cast<int>(mashed_re::Race::GameFlow_IsPaused()), Nav_ScreenId(), Nav_Depth(),
                         Nav_Cursor(), g_modal_step, g_track.car_ready() ? g_track.race_time() : -1.0f, g_track.car_ready() ? g_track.countdown() : -1.0f);
            std::fclose(lf);
        }
    };
    if (++guard > 60 * 180) { log("timeout"); return true; }
    if (wait > 0) { --wait; return false; }
    if (stage == 0) {                       // Challenge Select up -> launch
        if (g_frontend_phase < 3 || g_modal_step != 0 || Nav_ScreenId() != 6) return false;
        // 200 frames on the menu first: the arc-wash fade pair steps 2 per frame (0x00473f87..0x00473fc2) and is
        // frozen through the race, so a launch right after boot would carry a part-raised wash into the pause screen.
        stage = 4; wait = 200; return false;
    }
    if (stage == 4) { log("launch"); NavDemoTap(DIK_RETURN); stage = 1; wait = 2; return false; }
    if (stage == 1) {                       // InRace, 600 frames in
        if (mode != mashed_re::Race::GameMode::InRace) return false;
        stage = 2; wait = 600; return false;   // past the intro camera and the countdown
    }
    const Op* ops = (stage == 2) ? kOpen : script;
    const Op& o = ops[pc];
    switch (o.op) {
        case 'O': PauseOpen(); break;
        case 'W': wait = o.arg; break;
        case 'C': {
            char p[160];
            std::snprintf(p, sizeof p, "%s", VOut2("pause/%s.bmp", o.tag));
            DumpBackbufferBMP(p);
            log(o.tag);
            break;
        }
        case 'L': log(o.tag); break;
        case 'P': if (g_pause.phase != o.arg) return false; break;
        case 'D': NavDemoTap(DIK_DOWN); break;
        case 'U': NavDemoTap(DIK_UP); break;
        case 'E': NavDemoTap(DIK_RETURN); break;
        case 'X': NavDemoTap(DIK_ESCAPE); break;
        case 'B': NavDemoTap(DIK_BACK); break;
        case 'S': stage = 3; pc = 0; return false;
        case 'Q': log("done"); return true;
        default: break;
    }
    ++pc;
    if (o.op == 'D' || o.op == 'U' || o.op == 'E' || o.op == 'X' || o.op == 'B') wait = 1;   // one edge per frame
    return false;
}

bool UpdateMenuSelection() {
    using namespace mashed_re::Frontend;
    Nav_FrameInputBegin();   // FUN_0043dfd0 per-frame resets (harvest L59-L61)
    PauseTick();             // FUN_0043dfd0's DAT_0067eca4 / DAT_0067eca8 ramp (in-race pause menu)
    if (!g_kbd) return false;
    // #1 (user review): DirectInput is DISCL_BACKGROUND|NONEXCLUSIVE, so g_kbd
    // reads GLOBAL key state even when our window isn't focused — meaning keys
    // pressed in another app were driving the menu. Gate all input on window
    // focus (g_active, set by WM_ACTIVATE); the nav-demo driver bypasses this.
    if (!g_active && !g_nav_demo && !g_race_demo && !g_cfgedit_demo && !g_nav_keys && !g_pause_demo) return false;
    const bool up_now    = (g_keys[DIK_UP]        & 0x80) != 0;
    const bool up_prev   = (g_keys_prev[DIK_UP]   & 0x80) != 0;
    const bool down_now  = (g_keys[DIK_DOWN]      & 0x80) != 0;
    const bool down_prev = (g_keys_prev[DIK_DOWN] & 0x80) != 0;
    const bool ent_now   = (g_keys[DIK_RETURN]    & 0x80) != 0;
    const bool ent_prev  = (g_keys_prev[DIK_RETURN]& 0x80) != 0;
    const bool esc_now   = (g_keys[DIK_ESCAPE]    & 0x80) != 0;
    const bool esc_prev  = (g_keys_prev[DIK_ESCAPE]& 0x80) != 0;
    // ROUND 1: while in a race OR on the results screen the menu is hidden —
    // swallow all other menu input. Results: Esc exits back to the frontend.
    // InRace: Esc PAUSES (faithful mode 3<->7), it does NOT exit — see below.
    {
        const mashed_re::Race::GameMode gm = mashed_re::Race::GameFlow_Mode();
        if (g_pause.phase != 0 && g_pause.phase != 3) return false;   // pause fades (incl. a Restart's LoadingRace)
        if (gm == mashed_re::Race::GameMode::InRace) {
            // [#3 playtest, 2026-09-06] FAITHFUL in-race pause. In the original the
            // pause button freezes the sim and shows the pause menu (master mode
            // machine FUN_004929d0 0x004929d0: driving mode 3 -> paused mode 7);
            // it does NOT tear the race down to the frontend. Exit-to-menu is an
            // OPTION *inside* the pause menu. Full RVA map: Race/GameFlow.h.
            //
            // Capture/demo drivers inject ESC to *exit* a race (RunRaceDemo taps,
            // e.g. "RequestExit -> Frontend" ~:1596 below). Keep that exit for them
            // so headless parity captures are unchanged; only interactive play
            // pauses. g_det_clock (deterministic capture) also keeps exit-on-ESC.
            // The pause menu (see the PauseMenuState block): while it is up the menu input below runs on its
            // screens. DAT_0067eca4 3 is the only phase 0x0043dfd0 reads input in (1 and 2 return early,
            // 4 and 5 jump past the input to LAB_00440a0c). This sits before the demo test so a capture driver
            // that opened the menu with PauseOpen() can drive it.
            const bool pauseUp = (g_pause.phase != 0);
            if (pauseUp && g_pause.phase != 3) return false;
            if (!pauseUp) {
                const bool demo = g_nav_demo || g_race_demo || g_cfgedit_demo ||
                                  g_det_clock || g_pause_demo;
                if (demo) {
                    if (esc_now && !esc_prev && !g_pause_demo)
                        mashed_re::Race::GameFlow_RequestExit();
                    return false;
                }
                // Pause key (contcfg action 6, ESC here): 0x004929d0 case 3 -> FUN_00432080.
                if (esc_now && !esc_prev && PauseAllowed()) PauseOpen();
                return false;
            }
            // pauseUp, phase 3: fall through to the menu input (modal, cursor, select).
        } else
        if (gm == mashed_re::Race::GameMode::Results) {
            if (esc_now && !esc_prev) {
                // [D-11059(a)] Dismissing the RESULTS of a completed cup race
                // (championship 3 / tier cups 4/5 — the D-11054 mode->column
                // family) lands on the cup-standings screen (kT5) so the
                // verbatim continue-cup chain (0xff240000 ->
                // Nav_ContinueCupBegin) is reachable in a live playthrough.
                // Results is only entered via the match-winner path
                // (GameFlow_RequestResults), so a mid-race Esc (gm==InRace)
                // still exits straight to the menu — no push on aborts.
                // Launch mode is read from the session config (survives into
                // Results; Nav_GameModeWord() can be mutated by the
                // continue-cup confirm itself). MASHED_CUP_STANDINGS=0 reverts.
                static const bool s_cupstandings = [] {
                    const char* e = std::getenv("MASHED_CUP_STANDINGS");
                    return !(e && e[0] == '0');
                }();
                const int raceMode =
                    mashed_re::Race::GameFlow_Session().config().gameMode;
                const bool cupResults =
                    s_cupstandings &&
                    gm == mashed_re::Race::GameMode::Results &&
                    (raceMode == 3 || raceMode == 4 || raceMode == 5);
                // [D-11059(c)] feed the finished race to the live
                // ElapsedVsThresholdCheck port (FUN_004307a0) BEFORE the exit
                // tears the session down, so Q_CupContinueVariant selects the
                // faithful modal variant when the Continue chain needs one.
                if (cupResults)
                    mashed_re::Frontend::Nav_SetCupContinueRace(
                        mashed_re::Race::GameFlow_Session().config().trackId,
                        g_track.race_time());
                mashed_re::Race::GameFlow_RequestExit();
                if (cupResults) mashed_re::Frontend::Nav_PushContinueCup();
            }
            return false;
        }
    }
    const bool bks_now   = (g_keys[DIK_BACK]      & 0x80) != 0;
    const bool bks_prev  = (g_keys_prev[DIK_BACK] & 0x80) != 0;
    const bool lft_now   = (g_keys[DIK_LEFT]      & 0x80) != 0;
    const bool lft_prev  = (g_keys_prev[DIK_LEFT] & 0x80) != 0;
    const bool rgt_now   = (g_keys[DIK_RIGHT]     & 0x80) != 0;
    const bool rgt_prev  = (g_keys_prev[DIK_RIGHT]& 0x80) != 0;

    // Phase 0 = boot legal splash (#2): any key advances to the title (the
    // original auto-advances after 24000000/3MHz = 8s OR on input via
    // DAT_0067d960; the 8s timeout is handled in RenderFrame).
    if (g_frontend_phase == 0) {
        const bool any = ent_now || esc_now || (g_keys[DIK_SPACE] & 0x80) ||
                         down_now || up_now;
        if (any) g_frontend_phase = 1;
        return false;
    }
    // F6: title phase (DAT_0067eca4 == 1): no item nav; confirm advances the
    // phase and pushes screen 1 (the original's title-confirm flow — the same
    // push the nav demo driver replicates at phase 180).
    if (g_frontend_phase < 2) {
        if (ent_now && !ent_prev) {
            // #12 (user review): the frontend nav is ALREADY rooted at the real
            // main menu (screen 1 = kT1 "Game Type Select": Single Player/Multi
            // Player/Options) by Nav_Init — see the root-cause note there. The
            // old code pushed screen 1 ONTO screen 0 (the in-race PAUSE menu
            // kT0: Continue/Restart/Quit), so backing out of any submenu
            // revealed the pause menu. Just reveal the menu; do NOT push.
            // Round-3 ("disc screen after press-button is a mistake; should be
            // the loading MODAL"): go straight to the menu (phase 3) and show a
            // brief centered "Loading" modal over it (~0.8s) — NOT the full
            // copyright/disc screen. Raise the arc-wash fade pair so the menu's
            // permanent haze is up.
            g_frontend_phase = 3;
            LogoOverlayFadeSet(0xff, -1);
            ModalGo(30); g_modal_alpha = 0;   // brief Loading modal; the menu
                                              // slides in when it dismisses
        }
        if (esc_now && !esc_prev) return true;          // quit from title
        return false;
    }
    // #8/#18/#19 confirm-dialog modal: while shown it swallows all nav input
    // (FUN_00433f40 is modal). Yes/No steps: Enter=Yes (advance), Esc=No
    // (dismiss). Continue steps: Enter/Esc dismiss. The 'Saving...' step (21)
    // auto-advances (handled in RenderFrame); ignore input there.
    if (g_modal_step != 0) {
        const bool yes = (ent_now && !ent_prev);
        const bool no  = (esc_now && !esc_prev);
        if (g_modal_step == 21 || g_modal_step == 30) return false;  // auto-advancing
        // "Load Successful." (0x1bc) holds until CONFIRM, at boot and from the
        // Load Game menu alike. The original opens it as
        // FUN_0042bfb0(0x1bc,0xff460000,0xb,0x2d,0,0) (boot load state 5 and the
        // menu-load case 0xf of FUN_0040acd0); FUN_0043d7c0's case 0xb leaves
        // state 2 only when FUN_0042ae10(0) reports a confirm press edge (now
        // 0x007f1042+n*0x4c set, previous 0x007f1502+n*0x4c clear). It does not
        // test back (FUN_0042aeb0) and nothing closes it on a timer.
        if (g_modal_step == 11) {
            if (yes) {
                ModalGo(0);
                if (g_boot_loadsuccess) {          // boot flow: menu slides in on dismiss
                    g_boot_loadsuccess = false;
                    mashed_re::Frontend::Nav_AnimateIn();
                }
            }
            return false;
        }
        if (g_modal_yesno) {
            if (g_modal_step == 40) {                // quit-to-Windows confirm
                if (yes)      return true;           // Yes -> quit
                else if (no)  ModalGo(0);            // No -> dismiss
            } else if (g_modal_step == 51) {         // [D-11057] continue-cup two-choice
                if (yes)      { mashed_re::Frontend::Nav_ContinueCupConfirm(); ModalGo(0); }
                else if (no)  ModalGo(0);            // No -> dismiss (stay)
            } else if (g_modal_step >= 60 && g_modal_step <= 62) {   // pause-menu confirms
                if (yes)      PauseConfirmYes(g_modal_step);         // 0x0043d7c0, DAT_0067eac4 != 0
                else if (no)  ModalGo(0);                             // DAT_0067eac5: no dispatch
            } else if (yes) {
                // [WS-G4/G5] perform the real save/load at the confirm, then
                // advance the modal: Load (10) re-reads the real gamesave ->
                // "Load Successful" (11); Save (20) writes it -> "Saving" (21).
                if (g_modal_step == 10) {
                    mashed_re::Race::Campaign_ReloadFromSave();
                    ModalGo(11);
                } else {
                    mashed_re::Race::Campaign_SaveNow();
                    ModalGo(21);
                }
            }
            else if (no)  ModalGo(0);                            // No: dismiss
        } else {
            if (yes || no) {
                // [D-11057] continue-cup single-confirm (step 50): Continue
                // advances the cup (push screen 7); other single-Continue modals
                // just dismiss.
                if (g_modal_step == 50) mashed_re::Frontend::Nav_ContinueCupConfirm();
                ModalGo(0);                                      // Continue/dismiss
            }
        }
        return false;
    }
    // Key repeat on hold, screens 6 and 7 only: FUN_0042aff0 (UP, 0x0042aff0) and FUN_0042b180 (DOWN,
    // 0x0042b180) add the frame time [0x007f1004] to a per-direction timer ([0x0067f1b0] / [0x0067f1b4]) while
    // the direction is held and the slot's screen id is 6 or 7 (0x0042b0ab.., 0x0042b25b..); above [0x005ccac0]
    // = 0.4 (0x3ecccccd) the timer is set to 0.2 and the call returns 1, so the first repeat comes 0.4 s after
    // the press and later ones every 0.2 s. With the direction released the timer is zeroed (0x0042b0b7 /
    // 0x0042b247). The first move is the press edge, as on every other screen.
    static DWORD s_repT = 0;
    static float s_repUp = 0.f, s_repDn = 0.f;
    const DWORD repNow = DetTicks();
    const float repDt = s_repT ? static_cast<float>(repNow - s_repT) * 0.001f : 0.f;
    s_repT = repNow;
    const int repSid = Nav_ScreenId();
    auto holdRepeat = [&](bool held, float& t) -> bool {
        if (!held) { t = 0.f; return false; }
        if (repSid < 6 || repSid > 7) return false;
        t += repDt;
        if (t > 0.4f) {
            t = 0.2f;
            if (g_nav_keys) if (std::FILE* lf = std::fopen(kLogPath, "a")) { std::fprintf(lf, "REPEAT ms=%lu dt=%.4f\n", static_cast<unsigned long>(repNow), repDt); std::fclose(lf); }
            return true;
        }
        return false;
    };
    const bool repDown = holdRepeat(down_now, s_repDn);
    const bool repUp   = holdRepeat(up_now,   s_repUp);
    if ((down_now && !down_prev) || repDown) { Nav_MoveCursor(+1); mashed_re::Audio::SfxPlay("menu navigation", 0.7f); }
    if ((up_now   && !up_prev)   || repUp)   { Nav_MoveCursor(-1); mashed_re::Audio::SfxPlay("menu navigation", 0.7f); }
    // [D-11054] Cup-tier selection on the challenge screens (sid 6/7):
    // LEFT/RIGHT cycles the mode selection through the ring sel 1<->2<->5,
    // i.e. game mode 3<->4<->5 via FUN_0042f6b0 — the verbatim screen-6/7
    // LEFT/RIGHT handlers of FUN_0043dfd0 (harvest FUN_0043dfd0.c L1370-1400
    // LEFT: 5->2, 2->1, 1 stops; L1605-1645 RIGHT: 1->2, 2->5, 5 stops; the
    // ring moves are UNGATED — the unlock cell gates the LAUNCH, harvest
    // L406-407 + FUN_004309b0 mode->column map). MASHED_CUP_TIERS=0 reverts.
    {
        static const bool s_tiers = [] {
            const char* e = std::getenv("MASHED_CUP_TIERS");
            return !(e && e[0] == '0');
        }();
        const int tsid = Nav_ScreenId();
        if (s_tiers && (tsid == 6 || tsid == 7)) {
            int& gm = mashed_re::Frontend::Nav_GameModeWord();
            const int cur_gm = (gm == 0) ? 3 : gm;   // unset -> mode 3 (this
                                                     // screen's launch default)
            if (cur_gm >= 3 && cur_gm <= 5) {
                int next = cur_gm;
                if (rgt_now && !rgt_prev) {          // sel 1->2, 2->5
                    if (cur_gm == 3) next = 4; else if (cur_gm == 4) next = 5;
                }
                if (lft_now && !lft_prev) {          // sel 5->2, 2->1
                    if (cur_gm == 5) next = 4; else if (cur_gm == 4) next = 3;
                }
                if (next != cur_gm) {
                    gm = next;
                    // The original moves DAT_0067f184 (1/2/5) and derives the
                    // mode from it (FUN_0042f6b0: 1->3, 2->4, 5->5). Keep the
                    // selection in step: the row movers walk it.
                    mashed_re::Frontend::Nav_GameState().sel_f184 =
                        (next == 3) ? 1 : (next == 4) ? 2 : 5;
                    mashed_re::Audio::SfxPlay("menu navigation", 0.7f);
                }
            }
        }
    }
    if (ent_now  && !ent_prev) {
        mashed_re::Audio::SfxPlay("menu selection", 0.8f);   // real menu SFX
        // Load Game / Save Game (Options screen 8, rows 2/3) open the real
        // confirm flow (#18/#19): Load -> warning 0x215 (Yes/No); Save ->
        // overwrite? 0x1ca (Yes/No) -> saving -> success. Other items nav.
        const int sid = Nav_ScreenId(), cur = Nav_Cursor();
        // Resolve the selected item's string id (the item record whose
        // row_index == cursor) to detect "Exit To Windows" (id 0x261).
        int sel_prim = -1;
        {
            const MenuRecord* recs = Nav_Records();
            const int nrec = Nav_RecordCount();
            for (int i = 0; i < nrec; ++i) {
                if (static_cast<std::uint32_t>(recs[i].tag) == 0xff040000u &&
                    recs[i].row_index == cur) { sel_prim = recs[i].prim_id; break; }
            }
        }
        // Screen 0 (the pause menu, kT0) select arms of 0x0043dfd0. 0xff500000 (Options) is the generic push 8
        // through Nav_Select below.
        const std::uint32_t act0 = (sid == 0) ? Nav_SelectAction() : 0u;
        if (act0 == 0xff150000u) {               // Continue: FUN_0043d2a0(0, 2); DAT_0067e914 = 1
            Nav(0, kNavReload);
            if (PauseRaceLive() && g_pause.phase == 3) PauseClose();
        } else if (act0 == 0xff1e0000u) {        // Restart Race: FUN_0042bf30(0x32, 0xff1e0000, 2, 0x2e, 0x2f, 0)
            ModalGo(60); g_modal_alpha = 0;
        } else if (act0 == 0xff1f0000u) {        // Quit Race:    FUN_0042bf30(0x33, 0xff1f0000, 2, 0x2e, 0x2f, 0)
            ModalGo(61); g_modal_alpha = 0;
        } else if (act0 == 0xff200000u) {        // Quit Game:    FUN_0042bf30(0x34, 0xff200000, 2, 0x2e, 0x2f, 0)
            ModalGo(62); g_modal_alpha = 0;
        } else if (sel_prim == 0x261) {          // Exit To Windows -> quit confirm
            ModalGo(40); g_modal_alpha = 0;
        } else if (sid == 8 && cur == 2) {       // Load Game
            ModalGo(10); g_modal_alpha = 0;
        } else if (sid == 8 && cur == 3) { // Save Game
            ModalGo(20); g_modal_alpha = 0;
        } else if (sid == 6 || sid == 7) {
            // ROUND 1 (race flow): Challenge Select -> launch the race. Load the
            // selected cup track's .piz into the track renderer, then enter the
            // InRace state (GameFlow). RenderFrame draws the 3D track while
            // InRace; Esc returns to the menu.
            // Selected track = the challenge-select cursor row (the cup tracks
            // are the rows). MASHED_TRACK_SEL overrides for dev/verification.
            // U-9667: the row is DAT_0067f17c's analogue (Nav_ChallengeRow), NOT
            // the slot cursor; on screens 6/7 the slot cursor is -1 after any
            // UP/DOWN, exactly as in the original (FUN_0042aa00, count 0).
            int trackSel = Nav_ChallengeRow();
            {
                const int rows = mashed_re::Race::Campaign_CurrentCup().trackCount;
                if (trackSel >= rows) trackSel = rows - 1;
                if (trackSel < 0) trackSel = 0;
            }
            char ts[8] = {};
            const bool trackOverride =
                GetEnvironmentVariableA("MASHED_TRACK_SEL", ts, sizeof(ts)) > 0;
            if (trackOverride) trackSel = std::atoi(ts);
            // The override addresses the FULL kAreas[] table, not just the 8 cup
            // tracks: parity capture has to reach Training (kAreas[12]), which is
            // where the original's Quick Battle always races. Gameplay keeps the
            // cup clamp. Without this, MASHED_TRACK_SEL=12 silently clamped to 7
            // (SuperG) and a "same-track" comparison quietly compared two
            // different tracks.
            if (trackOverride)
                mashed_re::Race::Campaign_SetSelectedTrackDev(trackSel);
            else
                mashed_re::Race::Campaign_SetSelectedTrack(trackSel);
            // [item 4 / WS-G2] real frontend game mode (DAT_0067e9fc via the
            // menu game-state) drives the race. The Single-/Multi-Player mode
            // items now SET game_mode on select (MenuNavSM ApplyActionGameMode,
            // faithful to FUN_0043dfd0): Challenge Cup->3, Quick Race->10,
            // Time Attack->2, Top Dog/Team Game->6. 0/unset (e.g. a dev jump
            // straight to challenge-select) -> 3 (Championship/Challenge Cup,
            // this screen's mode). MASHED_GAME_MODE forces a specific mode for
            // verification (each real mode launches with its own rule below).
            // (Resolved BEFORE the track load so the tier launch gate below
            // can refuse without switching the loaded world.)
            int launchMode = mashed_re::Frontend::Nav_GameModeWord();
            if (launchMode == 0) launchMode = 3;
            bool modeForced = false;           // dev override bypasses the gate
            char gm[8] = {};
            if (GetEnvironmentVariableA("MASHED_GAME_MODE", gm, sizeof(gm)) > 0) {
                int g = std::atoi(gm);
                if (g >= 2 && g <= 10) { launchMode = g; modeForced = true; }
            }
            // Challenge LAUNCH gate, as the original has it (2026-10-12,
            // row-movers; user decision U-9672 item 2: match the original).
            // FUN_0043dfd0's 0xff260000 arm opens with (harvest L405-409)
            //   iVar8 = FUN_004309b0();
            //   if ((&DAT_007f0a40)[iVar8 + DAT_0067f17c * 0xc] == 0) {
            //     _DAT_0067e840 = 0.0; goto LAB_0043f6d4; }   // no launch, no push
            // FUN_004309b0 (0x004309b0) maps the game mode to the column:
            // 2->0, 3->1, 4->2, 5->5, 6..9->3, 10->0xb. One test for every mode,
            // on the raw row (no clamp). The mode is launchMode, i.e. the game
            // mode with the standalone's 0->3 default: mode 0 on screen 6 exists
            // only on dev routes that jump there (MASHED_GOTO=6, the race-demo
            // capture recipe in re/tools/ab_report.py); the original reaches
            // screen 6 only after a mode pick. On every reachable state
            // launchMode == DAT_0067e9fc's analogue. It
            // replaces two stand-ins: the [D-11054] tier gate (modes 4/5 only,
            // MASHED_CUP_TIERS=0 to disable) and the [Bug #2 / 2026-09-06]
            // guard (mode 3, Campaign unlock = column 4 OR the sidecar
            // progression), which existed because the directive let the row
            // rest on a locked track. The gate still matters under the movers:
            // they test FUN_00430830's column, which equals this one only for
            // modes 3/4/5/6 (modes 2 and 10 test column 1, modes 7/8/9 test
            // 8/9/0xa; 0x00430848..0x004308da), they leave the row on 0 or -1
            // when nothing is available, and LEFT/RIGHT changes the mode
            // without moving the row.
            // MASHED_TRACK_SEL / MASHED_GAME_MODE overrides still bypass it.
            // [UNCERTAIN] _DAT_0067e840 = 0.0 is not ported, and the refusal
            // keeps the standalone's "menu navigation" SFX; what the original
            // plays at LAB_0043f6d4 on this path is not captured.
            if (!trackOverride && !modeForced &&
                Nav_SelectAction() == 0xff260000u) {
                const int gateRow = Nav_ChallengeRow();                    // DAT_0067f17c
                const int gateCol = FrontendModeIndexGate(launchMode);     // FUN_004309b0
                const std::int32_t* const tbl =
                    reinterpret_cast<const std::int32_t*>(0x007f0a40);
                if (tbl[gateCol + gateRow * 0xc] == 0) {
                    mashed_re::Audio::SfxPlay("menu navigation", 0.5f);
                    return false;                // locked cell: no launch
                }
            }
            // U-9667: the original's select calls 0x0042ac90 with the slot
            // cursor, -1 included (no cursor test before 0x0043e4ca). On kT6/kT7
            // it returns 0xff260000 at -1 and at 0, and the 0xff260000 arm of
            // FUN_0043dfd0 branches on the game mode AFTER the unlock test above
            // (harvest L402-L815): mode 10 pushes screen 0x18, modes 2..5 launch
            // (LAB_0043f371), any other mode pushes screen 0x12. A forced
            // MASHED_GAME_MODE keeps the direct launch (dev/verification).
            if (!modeForced && Nav_SelectAction() == 0xff260000u &&
                Nav_ChallengeArm(launchMode) == kChallengePushed)
                return false;
            MenuLaunchRace(launchMode);
        } else if ((sid == 18 || sid == 24) && Nav_SelectAction() == 0xff420000u) {
            // U-9667: action 0xff420000 (item 0 of kT18/kT24) is the race launch
            // the 0xff260000 arm hands over to (screen 0x18 for mode 10, 0x12
            // for the rest). Harvest L954-1035: mode 10 first counts the three
            // opponent fields DAT_0067ea98/ea9c/eaa0 and opens modal 0x24f when
            // all are 0 (no launch); every mode then does FUN_0043d2a0(0,2) +
            // DAT_0067e914=1, the launch. The modal itself is not ported: a zero
            // count refuses the launch silently. The per-slot AI assignment in
            // that arm is not ported either; MenuLaunchRace builds its own config.
            int launchMode = Nav_GameModeWord();
            if (launchMode == 0) launchMode = 3;
            const MenuGameState& gs = Nav_GameState();
            const int opponents = (gs.ea98 != 0) + (gs.ea9c != 0) + (gs.eaa0 != 0);
            if (launchMode == 10 && opponents == 0) {
                // 0x0043f792.. harvest L954-L964: mode 10 with DAT_0067ea98 / ea9c / eaa0 all 0 opens
                // FUN_0042bf30(0x24f, 0, 1, 0x2d, 0, 0) and does not launch.
                g_modal_ok_body = 0x24f; ModalGo(52); g_modal_alpha = 0;
                return false;
            }
            MenuLaunchRace(launchMode);
        } else {
            Nav_Select();                  // push child screen
            // [D-11057] the continue-cup action (0xff240000, e.g. the cup-
            // standings "Continue" item) may have armed a confirmation modal
            // instead of navigating. Open the standalone modal for it.
            switch (mashed_re::Frontend::Nav_TakePendingCupModal()) {
                case mashed_re::Frontend::kCupModalSingle:
                    ModalGo(50); g_modal_alpha = 0; break;
                case mashed_re::Frontend::kCupModalTwoChoice:
                    ModalGo(51); g_modal_alpha = 0; break;
                default: {
                    const int okId = mashed_re::Frontend::Nav_TakePendingOkModal();
                    if (okId != 0) { g_modal_ok_body = okId; ModalGo(52); g_modal_alpha = 0; }
                    break;
                }
                // kCupModalRestart38/A9 (ecdc!=0 restart-race confirm) are not
                // opened here yet — see FABLE HAND-OFF (needs the restart flow).
            }
        }
    }
    // Dev screen-cycle (PageUp/PageDown): jump to prev/next screen id so every
    // screen — including the gameplay/network ones unreachable in a
    // frontend-only build — can be navigated/inspected. Gated behind these
    // keys so it never interferes with normal nav.
    {
        const bool pgup_now = (g_keys[DIK_PRIOR] & 0x80) != 0;
        const bool pgup_prev= (g_keys_prev[DIK_PRIOR] & 0x80) != 0;
        const bool pgdn_now = (g_keys[DIK_NEXT] & 0x80) != 0;
        const bool pgdn_prev= (g_keys_prev[DIK_NEXT] & 0x80) != 0;
        if (g_pause.phase == 0) {   // the dev jump would replace the pause stack
            if (pgdn_now && !pgdn_prev) { Nav_DevGoto(Nav_DevScreen() + 1); return false; }
            if (pgup_now && !pgup_prev) { Nav_DevGoto(Nav_DevScreen() - 1); return false; }
        }
    }
    // Screens 0 and 1 carry no 0xff110000 in their flag run (kT0 / kT1), so 0x0043dfd0's Back arm (bVar2,
    // FUN_0042aeb0) never runs there. Screen 1 sat at the root until now; the pause menu's Quit Game pushes it
    // above screen 0, so the pop is gated on these two to keep Back from revealing the pause screen.
    const bool backless = (Nav_ScreenId() == 0 || Nav_ScreenId() == 1);
    if ((bks_now && !bks_prev) && !backless) Nav_Back();   // Backspace = pop
    if (esc_now  && !esc_prev && !backless) {
        // Round-2 feedback: ESC at the main-menu ROOT does NOTHING (it must
        // not return to the title/press-button screen). In a submenu it pops
        // one level. Exit is via the "Exit To Windows" item only.
        Nav_Back();
    }
    // Sound screen (19): LEFT/RIGHT adjusts the highlighted value (persisted).
    // Item 20 (user review): the volume sliders ramp CONTINUOUSLY while a key
    // is held (not one step per press). Rows 0..2 (volumes) ramp on key-HELD
    // with a short initial delay + repeat cadence; row 3 (Insults tri-state)
    // stays edge-triggered (discrete cycle).
    {
        const int sid = Nav_ScreenId();
        const int cur = Nav_Cursor();
        static int s_holdL = 0, s_holdR = 0;
        // ramp: act on the first frame, then EVERY frame after a short initial
        // hold so the value climbs continuously while held (#16) — paired with
        // the lerped bar fill, the slider slides smoothly instead of stepping.
        // Round-2 feedback: the old every-frame-after-6 ramp was far too
        // sensitive (0->10 in ~a quarter second). Initial step, ~0.3s hold
        // delay, then ~20 steps/s.
        auto ramp = [](int& hold, bool down) -> bool {
            if (!down) { hold = 0; return false; }
            const int h = hold++;
            return h == 0 || (h >= 18 && (h % 3) == 0);
        };
        if (sid == 19 && cur >= 0) {              // Sound
            if (cur == 3) {                       // insults tri-state: discrete
                if (rgt_now && !rgt_prev) AdjustSoundSetting(3, +1);
                if (lft_now && !lft_prev) AdjustSoundSetting(3, -1);
            } else {                              // volumes: continuous ramp
                if (ramp(s_holdR, rgt_now)) AdjustSoundSetting(cur, +1);
                if (ramp(s_holdL, lft_now)) AdjustSoundSetting(cur, -1);
            }
        } else if (sid == 30 && cur == 0) {       // Gamma: continuous ramp (#22)
            if (ramp(s_holdR, rgt_now)) AdjustSoundSetting(100, +1);
            if (ramp(s_holdL, lft_now)) AdjustSoundSetting(100, -1);
        } else if (sid == 32 && cur == 0) {       // Autosave: discrete toggle (#23)
            if (rgt_now && !rgt_prev) AdjustSoundSetting(101, +1);
            if (lft_now && !lft_prev) AdjustSoundSetting(101, -1);
        } else if (sid == 4) {                     // Player Colour Select (#25)
            // [#1/#5 2026-09-06] Faithful screen-4 (page id 0x18) LEFT/RIGHT:
            // drive the REAL per-player colour cursor + FUN_00431b80, exactly
            // as the original's case-0x18 arm of FUN_0043dfd0 — LEFT
            // (0x00440337, ebp=-1): dec [0x0067ea98 + p*4], wrap <0 -> 6, then
            // FUN_00431b80(EAX=p, ESI=-1); RIGHT twin: inc, wrap >6 -> 0,
            // FUN_00431b80(EAX=p, ESI=+1). The port's screen 4 is the
            // single-player colour screen (see the s4 content renderer note,
            // ~line 4786), so this drives player 0 (0x0067ea98). Modelled on
            // the sid 6/7 arm above (edge-triggered, one step per press, nav
            // SFX on change). The OLD handler only cycled the port-local
            // g_csel_p1_car — which the render void's (selCol at ~line 4950) —
            // so the real colour globals never moved and every car stayed red
            // (#5). CarSelectCycleColour reuses GameModeCarSelect.cpp's
            // FUN_00431b80 wrapper (non-standard EAX/ESI, U-1655) — declared
            // at file scope near the other Frontend externs.
            // [residual/uncertain] SlotColour reads 0x007f1a1c (exe_main:705),
            // which CarSlotAssign (0x0042b9e0) writes from the car-choice array
            // 0x0067eaf0 — NOT ea98 — so the downstream livery/badge picks up
            // the choice only once the confirm path runs CarSlotAssign; the
            // ea98 colour cursor itself now cycles faithfully.
            int csel_dir = 0;
            if (rgt_now && !rgt_prev)      csel_dir = +1;
            else if (lft_now && !lft_prev) csel_dir = -1;
            if (csel_dir != 0) {
                // [PORT-COLOURSEL-LEFTRIGHT] MASHED_COLOURSEL_ICON: the original's cup-flow left/right moves the
                // choice 0x0067f0c0, floor 1 / ceiling 6 (0x00433486 dec, 0x004334bb inc), which the icon reads.
                if (mashed_re::Frontend::ColourSelIcon_On()) {
                    std::int32_t& ch = *reinterpret_cast<std::int32_t*>(0x0067f0c0u);
                    if (csel_dir < 0 && ch > 1) --ch;
                    else if (csel_dir > 0 && ch < 6) ++ch;
                }
                CarSelectCycleColour(0, csel_dir);
                // mirror the port-local render index to the live cursor
                const int v = *reinterpret_cast<const std::int32_t*>(0x0067ea98u);
                g_csel_p1_car = (v < 0) ? 0 : (v > 5 ? 5 : v);
                mashed_re::Audio::SfxPlay("menu navigation", 0.7f);
            }
        }
    }
    // [D-11057] Game-setup config screens (sid 18/24): LEFT/RIGHT edits the
    // highlighted row via Nav_ConfigEditWrap, mirroring the confirmed
    // FUN_0043dfd0 decrement/increment handler (0x00440283+; full dec+inc
    // decode 2026-07-04, Mashed_pool15). Cursor position IS the row selector —
    // CONFIRMED (not assumed): the draw-side row renderer FUN_0043af10 has two
    // per-screen computed-jump row tables (screen18 @0x0043b3f4: ea74,ea80,
    // ea7c,ea94,ea78,ea88; screen24 @0x0043b217: ea74,ea90,ea94,ea98,ea9c,
    // eaa0,eaac) whose 0-based order matches the edit-side 1-based selector
    // order exactly (row N draws the same global sel==N+1 edits) — same
    // sequence, no separate row->selector lookup exists in the original.
    // kT18's kv item list has exactly 6 config rows (msgids 0x56/0x24c/0x103/
    // 0xfe/0xdb/0x24d, cursor 1..6) and kT24 has 7 (0x56/0xfd/0xfe/0x100/0x101/
    // 0x102/0x24d, cursor 1..7) — both match their draw/edit table sizes
    // exactly, so every selector is cursor-reachable on both screens.
    // Behaviorally confirmed 2026-07-04 (RunConfigEditDemo, MASHED_CFGEDIT_DEMO):
    // real DOWN/RIGHT/LEFT edges through this exact code path produced ea74
    // 1->2->0 (wrap) ->2 (wrap back), ea80 0->1, and ea90 1->2->1 on the
    // correct screen — see mashed_re.log NAV_DEMO/[DBG cfgedit] lines.
    // Edge-triggered (one step per press), matching the original's per-input
    // dispatch. MASHED_CONFIG_EDIT=0 reverts (dev/verification).
    {
        static const bool s_cfgedit = [] {
            const char* e = std::getenv("MASHED_CONFIG_EDIT");
            return !(e && e[0] == '0');
        }();
        const int sid = mashed_re::Frontend::Nav_ScreenId();
        const int cur = mashed_re::Frontend::Nav_Cursor();
        if (s_cfgedit && (sid == 18 || sid == 24) && cur >= 0) {
            bool changed = false;
            if (rgt_now && !rgt_prev) changed = mashed_re::Frontend::Nav_ConfigEditWrap(sid, cur, +1);
            if (lft_now && !lft_prev) changed = mashed_re::Frontend::Nav_ConfigEditWrap(sid, cur, -1) || changed;
            if (changed) mashed_re::Audio::SfxPlay("menu navigation", 0.7f);
            // DEBUG (MASHED_DBG_CONFIGEDIT): log every applied edit so the D-11057
            // selector tables can be verified from a live run without pixel-reading
            // the (not yet faithfully rendered) row values.
            if (changed && GetEnvironmentVariableA("MASHED_DBG_CONFIGEDIT", nullptr, 0)) {
                if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                    const auto& gs = mashed_re::Frontend::Nav_GameState();
                    std::fprintf(lf,
                        "[DBG cfgedit] sid=%d cur=%d ea74=%d ea80=%d ea7c=%d ea90=%d ea94=%d "
                        "ea78=%d ea88=%d ea98=%d ea9c=%d eaa0=%d eaac=%d\n",
                        sid, cur, gs.ea74, gs.ea80, gs.ea7c, gs.ea90, gs.ea94,
                        gs.ea78, gs.ea88, gs.ea98, gs.ea9c, gs.eaa0, gs.eaac);
                    std::fclose(lf);
                }
            }
        }
    }
    // Mirror the nav cursor into the legacy global for any code still reading it.
    if (Nav_Cursor() >= 0) g_menu_selected = static_cast<std::uint32_t>(Nav_Cursor());
    return false;
}

// B14 — write DirectInput key state into MASHED's per-player input-byte
// globals at 0x007f1044 (active) / 0x007f1504 (processed). Layout per
// re/analysis (also documented in Frontend/MenuButtonDetect.cpp):
//
//   active byte:    0x007f1044 + col + player * 0x4c   (6 cols, 4 players)
//   processed byte: 0x007f1504 + col + player * 0x4c
//
// Per MenuButtonDetectA/B the menu code reads:
//   `active != 0 && processed == 0`  => "newly pressed, ready to consume"
//   After consuming, MASHED sets processed = active so the same press
//   isn't acted on twice.
//
// Provisional column-to-key mapping (player 0 only, on keyboard):
//   col 0 = UP arrow
//   col 1 = DOWN arrow
//   col 2 = LEFT arrow
//   col 3 = RIGHT arrow
//   col 4 = ENTER (select)
//   col 5 = ESCAPE (back)
//
// These are best-guesses — once we run actual frontend nav code we can
// observe which col the menu reads and remap. Wedge granule for
// 0x007f0000 must be live for these writes; if not, SEH catches the
// AV and the standalone keeps running (just with no input visible to
// future frontend code).
void WriteMashedInputGlobalsFromKeyboard() {
    if (!g_kbd) return;
    constexpr std::uintptr_t kActiveBase    = 0x007f1044u;
    constexpr std::uintptr_t kProcessedBase = 0x007f1504u;
    // Player 0 stride * 0 = 0. We only write for player 0 — multi-player
    // menus aren't supported in standalone yet.
    struct ColKey { std::uint32_t col; std::uint8_t dik; };
    constexpr ColKey kMap[] = {
        { 0u, DIK_UP     },
        { 1u, DIK_DOWN   },
        { 2u, DIK_LEFT   },
        { 3u, DIK_RIGHT  },
        { 4u, DIK_RETURN },
        { 5u, DIK_ESCAPE },
    };
    __try {
        for (const auto& m : kMap) {
            const bool down      = (g_keys[m.dik]      & 0x80) != 0;
            const bool down_prev = (g_keys_prev[m.dik] & 0x80) != 0;
            volatile std::uint8_t* active =
                reinterpret_cast<std::uint8_t*>(kActiveBase    + m.col);
            volatile std::uint8_t* processed =
                reinterpret_cast<std::uint8_t*>(kProcessedBase + m.col);
            if (down) {
                *active = 1u;
                // Rising edge: re-arm processed so menu sees a fresh press.
                if (!down_prev) *processed = 0u;
            } else {
                *active = 0u;
                *processed = 0u;
            }
        }
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        // 0x007f0000 granule not in wedge. Silent — caller doesn't need
        // to know; the standalone keeps running without input wiring.
    }
}

// [D3-CF-R7INPUT] MASHED_R7_INPUT (default ON since 2026-10-25, L-16; MASHED_NO_R7_INPUT=1 opts out), verify/r7input_20261025/PREREG_D3-CF-R7INPUT.md.
// The ctrl-block byte 0xa store of the per-frame input cook FUN_00496530, which FUN_004967e0 runs for
// every slot i in 0..3 with FUN_00497450(i) != 0 (0x00497450: [0x007e96fc + i*0x200] != 0), EBX = i:
//   0x004965ac push 4 / push ebx / call 0x00497310, 0x004965b7 mov [ebp + 0x7f1042], al (ebp = i*0x4c, 0x00496536)
// FUN_00497310 type-2 branch (0x004973fd cmp ecx,2): code = [cfg + 0x108 + 4*4] (0x00497406, cfg =
// 0x007e95c0 + i*0x200), result 0xff if bit `code` of the 32-byte bitmap 0x0077313c is set, else 0
// (0x0049740d..0x00497428). FUN_004972b0 rebuilds that bitmap each cook from FUN_00496100, which sets bit k
// when byte k of the 256-byte keyboard GetDeviceState buffer is negative (0x004961c0..0x004961d8).
// Default binding for action 4 on a type-2 slot: 0x1c (0x00498698, FUN_00498510). No contcfg%d.bin
// exists in original\, so the original on this install runs on that default too (FUN_004971b0 override not
// ported). Ported here: byte 0xa only, for the type-2 (keyboard) slots and, since D3-CF-R7JOYPAD, the
// type-1 (joypad) slots. Not ported: the rest of the cook's block (zeroing 0x00496568, shadow copy
// 0x00496552 to 0x007f14f8), the joypad axes. Knob OFF: nothing written, no joystick kept or polled.
// MASHED_R7_INPUT_PRESS=<n> (arm test only): adds a one-frame press of the bound key on the n-th cook
// frame with the MASHED_ROUND_END7 / MASHED_R7_EXIT flag up; it feeds the same lookup, g_keys is not touched.
// MASHED_R7_INPUT_PAD_PRESS=<n> (arm test only): the same for button 0 of joypad 0 (bit 0 of its cooked
// bitmap, after the poll), so the type-1 lookup runs on a press with no hand on the pad.
//
// [D3-CF-R7JOYPAD] The joypad branch. Each frame FUN_004967e0 calls, in order, FUN_00495fe0 (poll),
// FUN_004972b0 (snapshot), then FUN_00496530 per active slot (the store above).
//   FUN_00495fe0: for d in 0..[0x00772fac)-1, FUN_00495870 with ESI = 0x00771e88 + d*0x448
//     (0x00495fed, 0x00495ffd).
//   FUN_00495870 (device = [ESI]): Poll (vtbl +0x64, 0x00495886); if < 0, Acquire (+0x1c, 0x00495890)
//     and again while it returns 0x8007001e (DIERR_INPUTLOST, 0x00495893..0x004958ab).
//     GetDeviceState(0x50, buf) (+0x24, 0x004958b4..0x004958b7); if < 0, return (0x004958bc), so the
//     button bits keep last frame's value. Else zero the 0x20-byte bitmap at ESI + 0x408
//     (0x00495908..0x0049592f) and set bit k for each k in 0..15 with buf[0x30 + k] negative
//     (0x00495970.., loop bound EDI < 0x11 step 8 at 0x00495af3; buf + 0x30 = DIJOYSTATE.rgbButtons).
//   FUN_004972b0: for d < [0x00772fac], FUN_004957a0(d, 0, 0x0077311c + d*8, 0, 0x007730d4 + d*4)
//     copies the dword at 0x00772290 + d*0x448 (= record + 0x408, 0x00495819) to 0x007730d4 + d*4.
//   FUN_00497310 type-1 branch (0x00497323 cmp ecx,1): code = [cfg + 0x108 + 4*4] (0x00497330),
//     device = [cfg + 0x140] (0x00497337). Action 4 is outside the 9..0xc jump table (0x00497344..
//     0x00497359), so 0x004973da..0x004973f6: 0xff if bit (code & 7) of byte
//     [0x007730d4 + device*4 + (code >> 3)] is set, else 0.
//   FUN_00498510 for slot i < J: type 1 (0x0049861a), device = i ([esi + 0x38] = EDI, 0x0049861d),
//     action-4 binding 0 (0x00498640 mov [esi+0x10], 0) = button 0.
static void StoreCtrlByteA(int i, std::uint8_t val) {   // own frame: __try needs no unwinding (C2712)
    __try {
        *reinterpret_cast<volatile std::uint8_t*>(0x007f1042u + static_cast<std::uintptr_t>(i) * 0x4cu) = val;
    } __except(EXCEPTION_EXECUTE_HANDLER) {}
}
static std::uint32_t s_joy_btn[4] = {};   // 0x007730d4 + d*4 (BSS, 0 before the first poll)
static void PollJoypadButtons() {         // FUN_00495fe0 -> FUN_00495870 (buttons only) -> FUN_004972b0
    for (int d = 0; d < 4; ++d) {
        IDirectInputDevice8A* dev = g_joy[d];
        if (!dev) continue;
        if (FAILED(dev->Poll())) {                                 // 0x00495886
            HRESULT hr = dev->Acquire();                           // 0x00495890
            while (hr == DIERR_INPUTLOST) hr = dev->Acquire();     // 0x00495893..0x004958ab
        }
        DIJOYSTATE js = {};
        const HRESULT gs = dev->GetDeviceState(sizeof(js), &js);    // 0x004958b4
        static HRESULT s_last_gs[4] = {1, 1, 1, 1};                 // log each change of result (D3-CF-PADCOOP)
        if (gs != s_last_gs[d]) {
            s_last_gs[d] = gs;
            if (std::FILE* log = std::fopen(kLogPath, "a")) {
                std::fprintf(log, "\npad state: device %d GetDeviceState hr 0x%08lx\n", d, static_cast<unsigned long>(gs));
                std::fclose(log);
            }
        }
        if (FAILED(gs)) continue;                                  // 0x004958bc keeps the bits
        std::uint32_t bits = 0;                                    // 0x0049592f
        for (int k = 0; k < 16; ++k)                               // 0x00495970..0x00495afe
            if (js.rgbButtons[k] & 0x80) bits |= 1u << k;
        s_joy_btn[d] = bits;                                       // 0x00495819 -> 0x007730d4 + d*4
    }
}
void CookCtrlByteAFromKeyboard() {
    if (!R7InputOn()) return;
    static const int s_press_at = [] { const char* e = std::getenv("MASHED_R7_INPUT_PRESS"); return e ? std::atoi(e) : 0; }();
    static const int s_pad_press_at = [] { const char* e = std::getenv("MASHED_R7_INPUT_PAD_PRESS"); return e ? std::atoi(e) : 0; }();
    static int s_r7_frame = 0;
    s_r7_frame = g_track.RoundEnd7ExitActive() ? s_r7_frame + 1 : 0;
    // [D4-DC-77b0-MATCHEND-SUBSTATE] MASHED_MATCHEND_PRESS=<n> (arm test only): the same one-frame press on the n-th cook
    // frame with 0x0063ba8c == 0xb (written only under MASHED_MATCHEND_SUBSTATE).
    static const int s_me_press_at = [] { const char* e = std::getenv("MASHED_MATCHEND_PRESS"); return e ? std::atoi(e) : 0; }();
    static int s_me_frame = 0;
    s_me_frame = (*reinterpret_cast<const int*>(0x0063ba8cu) == 0xb) ? s_me_frame + 1 : 0;
    PollJoypadButtons();
    const bool test_press = (s_press_at > 0 && s_r7_frame == s_press_at) ||
                            (s_me_press_at > 0 && s_me_frame == s_me_press_at);
    const bool pad_test_press = s_pad_press_at > 0 && s_r7_frame == s_pad_press_at;
    constexpr std::uint32_t kBindAction4 = 0x1cu;                  // 0x00498698 mov [esi+0x10], 0x1c
    constexpr std::uint32_t kPadBindAction4 = 0u;                  // 0x00498640 mov [esi+0x10], 0
    const bool held = (g_kbd && (g_keys[kBindAction4] & 0x80) != 0) || test_press;
    for (int i = 0; i < 4; ++i) {
        const int type = g_input_slot_type[i];                     // [cfg + 0x13c]; 0 = inactive (0x00497450)
        std::uint8_t val;
        bool test = false;
        if (type == 2) {                                           // 0x004973fd
            val = held ? 0xffu : 0x00u;                            // 0x00497422..0x00497428
            test = test_press;
        } else if (type == 1) {                                    // 0x00497323
            std::uint32_t bits = s_joy_btn[i];                     // device = i (0x0049861d, read 0x00497337)
            if (i == 0 && pad_test_press) { bits |= 1u; test = true; }
            const std::uint8_t b = static_cast<std::uint8_t>(bits >> ((kPadBindAction4 >> 3) * 8));
            val = (b & (1u << (kPadBindAction4 & 7))) ? 0xffu : 0x00u;   // 0x004973da..0x004973f6
        } else {
            continue;
        }
        StoreCtrlByteA(i, val);                                    // 0x004965b7
        if (val) {
            if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                std::fprintf(lf, "R7IN byte0xa slot=%d val=0x%02x r7frame=%d test=%d det_frame=%u type=%d\n", i, val,
                             s_r7_frame, test ? 1 : 0, static_cast<unsigned>(g_det_frame), type);
                std::fclose(lf);
            }
        }
    }
}

// [D5-INTROMOVIES] always (default ON since L-63; D-11062, L-45; MASHED_INTRO_MOVIES and its opt-out deleted by
// D5-KNOBS-E5-REST),
// verify/intromovies_20261028/PREREG_D5-INTROMOVIES.md. The boot movies of FUN_00402750:
// 0x00402838 call FUN_00495350 (four logo movies), then 0x0040283f call FUN_00494c80 (small.mpg).
// FUN_00495350: local_18 = {1,2,3,4}; FUN_00494a80(0, idx, 0) -> FUN_004944c0(idx) opens the path
//   [0x006147c4 + idx*4]: 0 frontend, 1 empire, 2 supersonic, 3 renderware, 4 intro. Each frame:
//   FUN_00492d20 -> FUN_004967e0 (input cook); FUN_00494480 -> FUN_004942b0 (event poll, EC_COMPLETE
//   clears the running flag DAT_00771a04); skip scan over 4 slots: held byte 0x007f1042 + k*0x4c != 0
//   and previous-frame byte 0x007f1502 + k*0x4c == 0 (bound 0x007f1632); FUN_004c1bb0 clears the
//   camera image to RwRGBA {0x00,0x80,0x80,0xff}; FUN_004c1a00 begin; FUN_00493fd0 draws one Im2D quad
//   over the whole camera raster, colour default white, u in [0, DAT_007719ec/DAT_007719f4] and v in
//   [0, DAT_007719f0/DAT_007719f8] (video size over texture size: the two ratio floats pushed for
//   FUN_00493fc0 at 0x0049545a/0x0049545b are never popped and become FUN_00493fd0's param_6/param_7,
//   call 0x0049546f); FUN_004c19f0 end; FUN_004c1be0 show raster; Sleep(5); then when the flag is 0 or
//   the scan hit, FUN_00494460 closes the movie and the next index opens; return after the 4th.
//   Texture rows: the original keeps the DIB bottom-up and puts v = max at the top vertex; MpegVideoTexture
//   flips rows on upload, so here v = 0 is the top vertex. Same image either way.
//   Port choices: the quad uses the standalone's -0.5 pixel-centre convention and linear filtering, as the
//   frontend backdrop does (the RW texture-filter state at 0x00495350 entry is not read). A movie whose
//   graph fails to open is logged and skipped (the original shows a FUN_00493f00 message box and its
//   running flag never clears, so it waits for the skip press).
// FUN_00494c80: builds a graph for toastart/pc/movies/small.mpg (PTR 0x006147e0) and never runs it. The
//   only other code references to its IMediaControl DAT_00771a48 are teardown FUN_00494bc0 and the static
//   init/exit thunks 0x005ca780 / 0x005ca890. Ported as build-only, released at exit.
// Arm-test knobs: MASHED_INTRO_PRESS=<n> adds a one-frame press of the bound key (slot 0 type 2, 0x1c)
// on frame n of every movie; MASHED_INTRO_SHOT=<n> writes intro_shot_<idx>.bmp on frame n of every movie.
mashed_re::D3d9Render::MpegVideoTexture g_small_mpg;   // FUN_00494c80's graph, held to exit
static int IntroEnvInt(const char* name) {
    char b[16] = {};
    return GetEnvironmentVariableA(name, b, sizeof(b)) > 0 ? std::atoi(b) : 0;
}
void RunBootIntroMovies() {
    if (!g_device) return;
    static const char* const kMoviePath[5] = {      // 0x006147c4 table
        "original/toastart/pc/movies/frontend.mpg",
        "original/toastart/pc/movies/empire.mpg",
        "original/toastart/pc/movies/supersonic.mpg",
        "original/toastart/pc/movies/renderware.mpg",
        "original/toastart/pc/movies/intro.mpg",
    };
    static const int kSeq[4] = {1, 2, 3, 4};        // FUN_00495350 local_18
    const int press_at = IntroEnvInt("MASHED_INTRO_PRESS");
    const int shot_at = IntroEnvInt("MASHED_INTRO_SHOT");
    D3DCAPS9 caps{};
    g_device->GetDeviceCaps(&caps);
    mashed_re::D3d9Render::MpegOpenOptions o;
    o.loop = false;
    o.audio = true;
    o.pow2 = (caps.TextureCaps & D3DPTEXTURECAPS_POW2) != 0;   // 0x00494898
    std::uint8_t prev[4] = {};                      // 0x007f1502 + k*0x4c, BSS 0 before the first cook
    constexpr std::uint32_t kBindAction4 = 0x1cu;   // 0x00498698 (type 2), pad button 0 (0x00498640)
    for (int m = 0; m < 4 && !g_quit; ++m) {
        const char* path = kMoviePath[kSeq[m]];
        mashed_re::D3d9Render::MpegVideoTexture v;
        char err[128] = {};
        const DWORD t0 = GetTickCount();
        const bool ok = v.Open(g_device, path, err, sizeof(err), o);
        unsigned frames = 0;
        const char* why = ok ? "?" : "open-failed";
        while (ok) {
            MSG msg;
            while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) g_quit = true;
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
            if (g_quit) { why = "quit"; break; }
            // FUN_00492d20 -> FUN_004967e0: cook the action-4 byte of each active slot.
            PollKeyboard();
            PollJoypadButtons();
            const bool test = press_at > 0 && static_cast<int>(frames) + 1 == press_at;
            bool skip = false;
            for (int k = 0; k < 4; ++k) {
                const int type = g_input_slot_type[k];
                std::uint8_t held = 0;
                if (type == 2)
                    held = ((g_kbd && (g_keys[kBindAction4] & 0x80) != 0) || (test && k == 0)) ? 0xffu : 0u;
                else if (type == 1)
                    held = (s_joy_btn[k] & 1u) ? 0xffu : 0u;
                else
                    continue;                       // slot not cooked (0x00497450)
                if (held != 0 && prev[k] == 0) skip = true;
                prev[k] = held;
            }
            // FUN_00494480 -> FUN_004942b0: event poll; latest frame into the texture.
            const bool done = v.Ended();
            v.Update();
            g_device->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0x00, 0x80, 0x80), 1.0f, 0);
            if (SUCCEEDED(g_device->BeginScene())) {
                if (v.texture()) {
                    struct VRHW { float x, y, z, rhw; float u, v; };
                    const float W = static_cast<float>(kWidth), H = static_cast<float>(kHeight);
                    const float um = static_cast<float>(v.width()) / static_cast<float>(v.tex_width());
                    const float vm = static_cast<float>(v.height()) / static_cast<float>(v.tex_height());
                    const VRHW q[4] = {
                        {-0.5f,     -0.5f,     0.f, 1.f, 0.f, 0.f},
                        {W - 0.5f,  -0.5f,     0.f, 1.f, um,  0.f},
                        {-0.5f,     H - 0.5f,  0.f, 1.f, 0.f, vm},
                        {W - 0.5f,  H - 0.5f,  0.f, 1.f, um,  vm},
                    };
                    g_device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
                    g_device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
                    g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    g_device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    g_device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
                    g_device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
                    g_device->SetTexture(0, v.texture());
                    g_device->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);
                    g_device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(VRHW));
                    g_device->SetTexture(0, nullptr);
                    g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                }
                g_device->EndScene();
            }
            if (shot_at > 0 && static_cast<int>(frames) + 1 == shot_at) {
                char shot[64];
                std::snprintf(shot, sizeof(shot), "intro_shot_%d.bmp", kSeq[m]);
                DumpBackbufferBMP(shot);
            }
            g_device->Present(nullptr, nullptr, nullptr, nullptr);   // FUN_004c1be0
            Sleep(5);
            ++frames;
            if (done || skip) { why = skip ? (test ? "skip-test" : "skip") : "complete"; break; }
        }
        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
            std::fprintf(lf, "INTRO movie idx=%d %s: %s%s frames=%u ms=%lu video=%ux%u tex=%ux%u pow2=%d audio_hr=0x%08lx\n",
                         kSeq[m], path, why, ok ? "" : err, frames,
                         static_cast<unsigned long>(GetTickCount() - t0), v.width(), v.height(),
                         v.tex_width(), v.tex_height(), o.pow2 ? 1 : 0,
                         static_cast<unsigned long>(v.audio_hr()));
            std::fclose(lf);
        }
        v.Close();                                  // FUN_00494460
    }
    // FUN_00494c80: small.mpg graph, built and never run.
    mashed_re::D3d9Render::MpegOpenOptions so;
    so.loop = false;
    so.audio = true;
    so.run = false;
    char serr[128] = {};
    const bool sok = g_small_mpg.Open(g_device, "original/toastart/pc/movies/small.mpg",
                                      serr, sizeof(serr), so);
    if (std::FILE* lf = std::fopen(kLogPath, "a")) {
        std::fprintf(lf, "INTRO small.mpg: %s%s (graph built, not run) video=%ux%u\n",
                     sok ? "BUILT" : "FAILED ", sok ? "" : serr, g_small_mpg.width(), g_small_mpg.height());
        std::fclose(lf);
    }
}

// 2026-07-14 (WS-PHYS-DRIVE-STABILIZE re-measure): on this machine's driver
// (NVIDIA RTX 5070 Ti, 2560x1440@164, 32.0.15.9186) IDirect3D9::CreateDevice on
// D3DDEVTYPE_HAL BLOCKS and never returns — a plain retry loop hangs the whole
// app. This runs one CreateDevice on a detached worker thread and waits with a
// timeout: rc 1 = created (devOut/ppOut set), 0 = clean failure (hrOut set),
// -1 = hung (worker abandoned; its shared_ptr result keeps itself alive so the
// leaked thread never touches freed memory). The leaked thread + half-made
// device are reclaimed when the process exits.
namespace {
struct D3DCreateResult {
    std::atomic<bool>     done{false};
    HRESULT               hr = E_FAIL;
    IDirect3DDevice9*     dev = nullptr;
    D3DPRESENT_PARAMETERS pp{};
};
int CreateDeviceWatched(IDirect3D9* d3d, D3DDEVTYPE type, HWND hwnd, DWORD flags,
                        const D3DPRESENT_PARAMETERS& ppIn, DWORD timeoutMs,
                        HRESULT& hrOut, IDirect3DDevice9*& devOut,
                        D3DPRESENT_PARAMETERS& ppOut) {
    auto st = std::make_shared<D3DCreateResult>();
    st->pp = ppIn;
    std::thread([st, d3d, type, hwnd, flags]() {
        IDirect3DDevice9* dev = nullptr;
        HRESULT hr = d3d->CreateDevice(D3DADAPTER_DEFAULT, type, hwnd, flags, &st->pp, &dev);
        st->hr = hr; st->dev = dev;
        st->done.store(true, std::memory_order_release);
    }).detach();
    const ULONGLONG deadline = GetTickCount64() + timeoutMs;
    while (!st->done.load(std::memory_order_acquire)) {
        if (GetTickCount64() >= deadline) return -1;   // hung; leak the worker
        Sleep(15);
    }
    hrOut = st->hr; devOut = st->dev; ppOut = st->pp;
    return SUCCEEDED(st->hr) ? 1 : 0;
}
}  // namespace

// [PORT-X87-PC24 2026-11-09, flipped default ON by L-105 (a); MASHED_NO_X87_PC24=1 opts out]: the game thread at x87 PC_24 from here on, as the original's
// thread is after its own CreateDevice (D3D9 without D3DCREATE_FPU_PRESERVE sets CW 0x007f on the calling thread; the
// exe's call runs on CreateDeviceWatched's worker, so the game thread kept 0x027f). Only the precision field changes:
// 0x007f and 0x027f differ in _MCW_PC alone. Runs on the thread that called InitD3D9, the game thread.
static void ApplyX87Pc24AfterDevice() {
    static const bool s_on = [] { const char* e = std::getenv("MASHED_NO_X87_PC24"); return !(e && e[0] && e[0] != '0'); }();
    if (!s_on) return;
    unsigned int before = 0, t = 0;
    _controlfp_s(&before, 0, 0);
    _controlfp_s(&t, _PC_24, _MCW_PC);
    mashed_re::X87::GameThreadPc24() = true;
    if (std::FILE* log = std::fopen(kLogPath, "a")) {
        std::fprintf(log, "[x87] PC_24 after device: tid=%lu pc 0x%05x -> 0x%05x\n", GetCurrentThreadId(),
                     before & _MCW_PC, t & _MCW_PC);
        std::fclose(log);
    }
}

bool InitD3D9() {
    g_d3d = g_rwc_wrap ? MashedD3D9Wrap_Direct3DCreate9(D3D_SDK_VERSION) : Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_d3d) return false;

    // 0x00499400 first-run branch: the original writes its default videocfg.bin before the device exists.
    VideoCfgFirstRunWrite(g_d3d);

    g_pp.Windowed               = TRUE;
    g_pp.SwapEffect             = D3DSWAPEFFECT_DISCARD;
    g_pp.BackBufferWidth        = kWidth;
    g_pp.BackBufferHeight       = kHeight;
    g_pp.BackBufferFormat       = D3DFMT_UNKNOWN; // current display format
    g_pp.hDeviceWindow          = g_hwnd;
    g_pp.PresentationInterval   = D3DPRESENT_INTERVAL_ONE;
    // R4: depth buffer for the 3D track path (unused by the 2D menu path).
    g_pp.EnableAutoDepthStencil = TRUE;
    g_pp.AutoDepthStencilFormat = D3DFMT_D16;

    // Log the current adapter display mode (format/size) — a degraded desktop
    // (non-native res / changed bit-depth) is the usual cause of an otherwise-
    // valid windowed CreateDevice returning D3DERR_INVALIDCALL (0x8876086C).
    D3DDISPLAYMODE dm = {};
    if (SUCCEEDED(g_d3d->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &dm))) {
        if (std::FILE* log = std::fopen(kLogPath, "a")) {
            std::fprintf(log, "InitD3D9: adapter mode %ux%u fmt=%d refresh=%u\n",
                         dm.Width, dm.Height, dm.Format, dm.RefreshRate);
            std::fclose(log);
        }
    }

    // Robust, WATCHDOGGED device creation (2026-07-14). Two param variants x
    // several device types; every attempt runs through CreateDeviceWatched so a
    // driver-level CreateDevice HANG (observed on the RTX 5070 Ti / 164 Hz here —
    // HAL device creation never returns) is abandoned after a timeout instead of
    // freezing the app. Variant B drops the auto depth-stencil and matches the
    // back-buffer format to the live desktop — recovers the common
    // D3DERR_INVALIDCALL from an incompatible depth/format at a non-native mode.
    // On the first HANG we stop hammering HAL and jump straight to REF (a
    // software rasterizer on a different driver path). If everything hangs we
    // fail fast (return false) so the app exits cleanly, not forever-hung.
    //   MASHED_D3D_TIMEOUT_MS — per-attempt watchdog, ms (default 6000).
    //   MASHED_D3D_REF        — try the REF software device FIRST.
    //   MASHED_D3D_NOVSYNC    — PRESENT_INTERVAL_IMMEDIATE (drop vsync; a DWM /
    //                           high-refresh interaction is a hang suspect).
    //   MASHED_FORCE_SWVP     — legacy SW-vertex-processing-first order.
    auto envSet = [](const char* k) -> bool {
        return GetEnvironmentVariableA(k, nullptr, 0) > 0;
    };
    DWORD timeoutMs = 6000;
    { char b[32]; DWORD n = GetEnvironmentVariableA("MASHED_D3D_TIMEOUT_MS", b, sizeof(b));
      if (n > 0 && n < sizeof(b)) { long v = std::strtol(b, nullptr, 10); if (v > 0) timeoutMs = (DWORD)v; } }
    const bool s_force_swvp = envSet("MASHED_FORCE_SWVP");
    const bool force_ref    = envSet("MASHED_D3D_REF");
    if (envSet("MASHED_D3D_NOVSYNC")) g_pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

    const DWORD VS_ONE = D3DPRESENT_INTERVAL_ONE, VS_IMM = D3DPRESENT_INTERVAL_IMMEDIATE;
    struct Attempt { D3DDEVTYPE type; DWORD flags; DWORD vsync; const char* name; };
    // vsync == 0 -> keep g_pp.PresentationInterval; else override for this attempt.
    std::vector<Attempt> list = {
        { D3DDEVTYPE_HAL, D3DCREATE_HARDWARE_VERTEXPROCESSING, 0,      "HAL/HW"     },
        { D3DDEVTYPE_HAL, D3DCREATE_HARDWARE_VERTEXPROCESSING, VS_IMM, "HAL/HW-imm" },
        { D3DDEVTYPE_HAL, D3DCREATE_SOFTWARE_VERTEXPROCESSING, 0,      "HAL/SW"     },
        { D3DDEVTYPE_REF, D3DCREATE_SOFTWARE_VERTEXPROCESSING, VS_IMM, "REF/SW"     },
    };
    if (s_force_swvp) std::swap(list[0], list[2]);      // legacy SW-first order
    if (force_ref) { Attempt r = list.back(); list.pop_back(); list.insert(list.begin(), r); }

    bool anyHung = false;
    for (int depthVariant = 0; depthVariant < 2; ++depthVariant) {
        if (depthVariant == 1) {
            g_pp.EnableAutoDepthStencil = FALSE;
            g_pp.AutoDepthStencilFormat = D3DFMT_UNKNOWN;
            if (dm.Format != D3DFMT_UNKNOWN) g_pp.BackBufferFormat = dm.Format;
        }
        for (const Attempt& a : list) {
            D3DPRESENT_PARAMETERS pp = g_pp;
            if (a.vsync != 0) pp.PresentationInterval = a.vsync;
            HRESULT hr = E_FAIL; IDirect3DDevice9* dev = nullptr; D3DPRESENT_PARAMETERS ppOut = pp;
            int rc = CreateDeviceWatched(g_d3d, a.type, g_hwnd, a.flags, pp, timeoutMs, hr, dev, ppOut);
            if (std::FILE* log = std::fopen(kLogPath, "a")) {
                std::fprintf(log,
                    "InitD3D9: CreateDevice(%s,depth%c,vs%s) -> %s hr=0x%08lX%s\n",
                    a.name, depthVariant == 0 ? 'A' : 'B',
                    (a.vsync == VS_IMM ? "imm" : (a.vsync == VS_ONE ? "one" : "def")),
                    rc == 1 ? "OK" : (rc == -1 ? "HUNG" : "fail"),
                    static_cast<unsigned long>(hr), rc == 1 ? " OK" : "");
                std::fclose(log);
            }
            if (rc == 1) {
                g_device = dev;
                g_pp = ppOut;                        // remember the params that worked
                g_depth_disabled = (depthVariant == 1);
                ApplyX87Pc24AfterDevice();
                return true;
            }
            if (rc == -1) {                          // hung: HAL driver wedged — try REF once, then give up
                anyHung = true;
                if (a.type != D3DDEVTYPE_REF) {
                    D3DPRESENT_PARAMETERS rp = g_pp;
                    rp.PresentationInterval   = VS_IMM;
                    rp.EnableAutoDepthStencil = FALSE;
                    rp.AutoDepthStencilFormat = D3DFMT_UNKNOWN;
                    if (dm.Format != D3DFMT_UNKNOWN) rp.BackBufferFormat = dm.Format;
                    HRESULT rhr = E_FAIL; IDirect3DDevice9* rdev = nullptr; D3DPRESENT_PARAMETERS rpo = rp;
                    int rrc = CreateDeviceWatched(g_d3d, D3DDEVTYPE_REF, g_hwnd,
                                  D3DCREATE_SOFTWARE_VERTEXPROCESSING, rp, timeoutMs, rhr, rdev, rpo);
                    if (std::FILE* log = std::fopen(kLogPath, "a")) {
                        std::fprintf(log, "InitD3D9: CreateDevice(REF/SW,post-hang) -> %s hr=0x%08lX%s\n",
                            rrc == 1 ? "OK" : (rrc == -1 ? "HUNG" : "fail"),
                            static_cast<unsigned long>(rhr), rrc == 1 ? " OK" : "");
                        std::fclose(log);
                    }
                    if (rrc == 1) { g_device = rdev; g_pp = rpo; g_depth_disabled = true; ApplyX87Pc24AfterDevice(); return true; }
                }
                goto init_failed;
            }
            // rc == 0: clean failure — try the next attempt / depth variant.
        }
    }
init_failed:
    // Only release g_d3d if no worker thread is still hung using it (releasing it
    // out from under a live CreateDevice thread would use-after-free). On a hang
    // we intentionally leak it — the process exits right after a failed InitD3D9.
    if (!anyHung && g_d3d) { g_d3d->Release(); g_d3d = nullptr; }
    return false;
}

void ShutdownD3D9() {
    // Release D3D9-owned resources (textures, vertex buffers) before the
    // device itself.
    g_quad_renderer.Shutdown();
    if (g_device) { g_device->Release(); g_device = nullptr; }
    if (g_d3d)    { g_d3d->Release();    g_d3d    = nullptr; }
}

// Forward decl: defined ~L1400. Resolves a menu message id to its UTF-16 text
// (faithful to FUN_00427780). Used by the nav-driven menu draw loop in RenderFrame.
int GetMenuMessage(int id, wchar_t* out, int cap);

// B19 faithful font: draw `s` at horizontal anchor `cx`, top at `top_y`, glyph
// cell height `height_px`, tint `argb`, glyph-by-glyph through the bridge using
// MASHED's FGDC20 atlas UVs. No-op if the font isn't loaded. When `anchor_left`
// is true, `cx` is the LEFT edge (the original's FUN_00427680 left-justified
// layout); otherwise `cx` is the centre (legacy callers).
// grad_bot_frac < 1.0 draws each glyph with a top->bottom vertical ALPHA
// gradient (top = argb, bottom = argb with alpha*frac), matching the original's
// menu-item text (FUN_00428140 -> FUN_00556e90 sets top=base / bottom=faded).
// 1.0 = flat (the title/chrome path FUN_00427e00 passes all-same).
// Verbatim FUN_00554940 / FUN_00427680 text law (pool0 decomp; the vertical
// anchor was re-verified 2026-10-13 against the original's own submitted glyph
// vertices, see the top_y comment below — it was previously fitted against the
// backbuffer ink of 2026-06-12, verify/orig_backbuffer_f300.bmp):
//  - The original's text pipe works in a normalized [0,1]^2 space over the
//    FULL screen: print scale = menu_scale x 0.0708 (_DAT_005cd5fc), x via
//    1/640 (@0x005cd5a8), y via 1/480 (@0x005cc560). So the glyph cell is
//    0.0708*s of the screen WIDTH horizontally and of the screen HEIGHT
//    vertically — glyphs render 4/3 WIDER than the 33px atlas cell aspect.
//    (Pixel-verified: "Press button to start" scale 1.2 ink width 335px,
//    centered pen start 150.3 predicted / 150 measured @640.)
//  - Glyph quad: x = pen .. pen + rec.width (record float@+16, a unit-cell
//    fraction), y spans the full cell; UV = the record rect (FUN_00554940
//    vertex build off the 32-byte runtime record).
//  - Advance = (rec.width + tracking[cs+0x0c]) * cell_w. Unmapped codepoints
//    advance ZERO (FUN_00554940/FUN_005554d0 advance only when LUT idx >= 0).
//  - Anchor: `anchor_y` is the ORIGINAL's y argument (record y, cited layout
//    constants). Quad top = anchor_y + cell_h*(0.025/0.0708 + c8 - 1)
//    = anchor_y - 0.4954*cell_h  (0.025 @0x005cc9a4 via FUN_00427680;
//    c8 = charset+0x08 = 0.151515 from FGDC20.RWF). This independently
//    re-derives the bit-verified #10 plate centering (rec.y-13.5..+13.7 at
//    s=0.8 vs plate -12..+14).
// Measure a string in device px under the text law (FUN_005554d0 sum).
float MeasureMashedString(const wchar_t* s, float height_px) {
    if (!g_font.ready() || !s) return 0.f;
    const float cell_w = height_px * (4.0f / 3.0f);
    const float trk    = g_font.tracking();
    float total = 0.f;
    for (const wchar_t* p = s; *p; ++p) {
        float uv[4], wf;
        const unsigned char c =
            static_cast<unsigned char>((*p >= 0 && *p < 256) ? *p : '?');
        if (g_font.Glyph(c, uv, &wf)) total += (wf + trk) * cell_w;
    }
    return total;
}

// [0x0067d830], the divisor FUN_004282a0 applies at 0x004282f1. DERIVED (U-9680,
// verify/fe_residuals_20261016/u9680/): FUN_004275d0 calls FUN_00552a60(cam), FUN_00552d10,
// FUN_00552750, FUN_00552920(path), FUN_00553cf0(path, &0x0067d828) (push 0x67d828 at
// 0x004275f2); [0x0067d830] = bbox width (max x - min x, 0x00553dd.. in FUN_00553cf0), the
// y twin [0x0067d834] = bbox height.
//   0x00552a99/0x00552aca: DAT_00912b08/0c = view window x2 = 0.8f+0.8f = 0x3fcccccd
//     (camera +0x68/+0x6c read 0x3f4ccccd on the original, rect_probe orig_rect_probe1.json).
//   FUN_00552e40 builds DAT_00912b18 = diag(-m, m, 1), pos (b08*s*0.5, -(b0c*s*0.5), 0),
//     m = min(b08,b0c), s = DAT_00912be0 = 1.0 (0x00552c48) or 1.0 for camera type 2;
//     0.5 = [0x005cc32c]. Probed bits: bfcccccd,0,0,0,80000000,3fcccccd,0,0,80000000,0,
//     3f800000,0,3f4ccccd,bf4ccccd,0,0. The flag word is 0, so FUN_004c4dc0 takes the
//     cofactor path 0x004c4eb0 into DAT_00912b58 (probed bits: bf1fffff,0,80000000,0,0,
//     3f1fffff,80000000,0,80000000,80000000,3f800000,0,3effffff,3effffff,80000000,0;
//     the verbatim port RwMatrixInvert reproduces all 16 at PC_24).
//   FUN_00552920: rect corners +-0.5 ([0x005cd50c]=-0.5, [0x005cc32c]=+0.5) * b08 * s,
//     mapped through DAT_00912b58 (x' = x*m00 + m30). Width = x'(-0.8f) - x'(+0.8f)
//     = 0x3f7fffff, 1 ulp below 1.0: 1/1.6f in the cofactor path is 0x3f1fffff, not 0.625.
extern "C" void __cdecl RwMatrixInvert(void* out, void* in);   // 0x004c4eb0
static float DeriveMenuMeasureDiv() {
    const float vw   = 0.8f;                      // camera +0x68 / +0x6c = 0x3f4ccccd
    const float W    = vw + vw;                   // DAT_00912b08 (0x00552a99)
    const float H    = vw + vw;                   // DAT_00912b0c
    const float s    = 1.0f;                      // DAT_00912be0 (0x00552c48)
    const float half = 0.5f;                      // [0x005cc32c]
    const float m    = (W < H) ? W : H;           // 0x00552ebc..0x00552ece
    const std::uint32_t kPos0 = 0x00000000u, kNeg0 = 0x80000000u;
    std::uint32_t b18[16] = { 0, kPos0, kPos0, kPos0, kNeg0, 0, kPos0, kPos0,
                              kNeg0, kPos0, 0x3f800000u, kPos0, 0, 0, kPos0, kPos0 };
    const float c[16] = { -m, 0.f, 0.f, 0.f, 0.f, m, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f,
                          W * s * half, -(H * s * half), 0.f, 0.f };
    float in[16], inv[16] = {};
    std::memcpy(in, b18, sizeof(in));
    in[0] = c[0]; in[5] = c[5]; in[12] = c[12]; in[13] = c[13];
    RwMatrixInvert(inv, in);                      // 0x004c4eb0 (flag word 0 -> cofactor path)
    const float m00 = inv[0], m30 = inv[12];
    const float x0 = (W * s) * (-half), x1 = (W * s) * half;   // 0x00552920 corners
    const float a = x0 * m00 + m30, b = x1 * m00 + m30;        // FUN_004dc370 / 0x004c3d90
    const float lo = (a < b) ? a : b, hi = (a < b) ? b : a;
    return hi - lo;                               // FUN_00553cf0: max - min
}

// The exe's binding for the shared menu-width body (Match/MatchS06_004282a0.cpp, the byte-matched
// source re/match/s06/004282a0.c since MATCH-S06-FU; Frontend/MenuMeasure.h). Plain cdecl C functions
// standing in two of the body's callee slots (the third, FUN_004277a0, is the S06 body itself):
//   FUN_00427780 slot (MenuBa_ExeLookup): the id's record in g_msg_dat, [u16 len][len * u16 chars],
//           the shape FUN_00427780 returns from the table at 0x0066d828 (base + *(u32*)(base + id*4)).
//           An id outside the table, or a record past its end, gives a zero-length record (the
//           previous GetMenuMessage binding gave an empty string there too).
//   FUN_005554d0 slot (MenuBa_ExeMeasure) over g_font: sum over 16-bit codes
//           of (rec+0x00 width + [ctx+0x0c] tracking) for codes with a glyph (ASCII LUT ctx+0x24
//           below 0x80, ext table ctx+0x12c for code-[ctx+0x124] < [ctx+0x128], no advance
//           otherwise), times the size argument (0x0055559f). The font argument is unused.
//   Globals (DDKOBJ-CELLS, 2026-11-12): the body reads [0x0067d838] and [0x0067d830] at their
//           original addresses (the exe's arena, BSS in the original). [0x0067d838] stays zero on
//           the hand path. [0x0067d830] is stored by MeasureMenuMessage (DeriveMenuMeasureDiv) when
//           it is zero. Before, both were exe-private cells, which the object build cannot bind.
extern "C" short* MenuBa_ExeLookup(int id) {
    static short s_empty[2] = { 0, 0 };
    if (!g_msg_dat || id < 0) return s_empty;
    const std::uint32_t off_pos = static_cast<std::uint32_t>(id) * 4u;
    if (off_pos + 4 > g_msg_dat_len) return s_empty;
    std::uint32_t off;
    std::memcpy(&off, g_msg_dat + off_pos, 4);
    if (off + 2 > g_msg_dat_len || (off & 1u)) return s_empty;
    std::uint16_t len;
    std::memcpy(&len, g_msg_dat + off, 2);
    if (off + 2 + static_cast<std::uint32_t>(len) * 2u > g_msg_dat_len) return s_empty;
    return reinterpret_cast<short*>(g_msg_dat + off);
}
static float __cdecl ExeMenuMeasureGlyphs(const void* /*font*/, const wchar_t* buf, float size) {
    const float trk = g_font.tracking();
    float sum = 0.f;
    for (const wchar_t* p = buf; *p; ++p) {
        const unsigned c = static_cast<unsigned>(*p);
        if (c > 0xffu) continue;  // past the ext table: idx -1, no advance
        float uv[4], wf;
        if (g_font.Glyph(static_cast<unsigned char>(c), uv, &wf))
            sum = sum + (wf + trk);                       // 0x00555585..0x0055558b
    }
    return sum * size;                                    // 0x0055559f
}
extern "C" float MenuBa_ExeMeasure(int font, short* text, float size) {
    return ExeMenuMeasureGlyphs(reinterpret_cast<const void*>(static_cast<std::intptr_t>(font)),
                                reinterpret_cast<const wchar_t*>(text), size);
}

// The standalone's caller of the shared body. The original runs it at x87 PC_24 (every return
// the 2026-10-12 probe read is float-exact), so the call is scoped to PC_24 and the x87 body
// rounds each op to float, as the original's game thread does. Bit-equal to the original's
// return for ids 0x59/0x1b2/0x1b1 at 0.6/0.7/0.72 (arrow_fix/measure_table.txt).
float MeasureMenuMessage(int id, float scale) {
    if (!g_font.ready()) return 0.f;
    float& div = *reinterpret_cast<float*>(static_cast<std::uintptr_t>(0x0067d830u));   // DDKOBJ-CELLS
    if (div == 0.f) div = DeriveMenuMeasureDiv();
    unsigned int cw = 0, t = 0;
    _controlfp_s(&cw, 0, 0);
    _controlfp_s(&t, _PC_24, _MCW_PC);
    const float r = MenuMenusBA(id, scale);
    _controlfp_s(&t, cw & _MCW_PC, _MCW_PC);
    return r;
}

void DrawMashedString(const wchar_t* s, float cx, float anchor_y,
                      float height_px, std::uint32_t argb,
                      bool anchor_left = false, float grad_bot_frac = 1.0f,
                      bool anchor_right = false,
                      std::uint32_t ctrl_glyph_argb = 0) {
    if (!g_font.ready() || !s) return;
    const float cell_h = height_px;
    const float cell_w = height_px * (4.0f / 3.0f);  // ScreenW/ScreenH (4:3 both sides)
    const float trk    = g_font.tracking();
    // No calibration term (2026-10-13). The original's OWN glyph vertices land
    // on this law exactly. Measured, verify/scr19_parity_20261012/scr32_texty/:
    // FUN_00427680 (plate re/analysis/hud_promote_c2_b/0x00427680.md) writes
    // screen_y = [0x005cc320] - (H*[0x005cc560]*y)/(float)H * [0x0067d834]
    //            - scale*[0x005cc9a4]
    // and FUN_00554940 submits the glyph cell through Im3D (0x004cd070) in unit
    // local space (y 0..1) with LTM y-scale s*0.0708*1.6 and the frontend
    // camera (raster 640x480, view window 0.8x0.8, view diag -0.625, offset
    // +0.5). Live at screen 32, id 0x59, y 240.0 (0x43700000), s 0.7
    // (0x3f333333): [0x0067d830] and [0x0067d834] both read 0x3f7fffff, the
    // LTM is (-0.079296, +0.079296, 1) / (-0.13999987, -0.04001457, 0)
    // (orig_texty32.json), so the projected quad spans pixel y
    // 228.2156..252.0044 = anchor_y - 0.49537*cell_h with cell_h 23.7888.
    // That is this expression with no extra term. The old +0.055 (fitted
    // 2026-06-12 against scr19 label INK centroids, which carry the glyph's
    // empty top/bottom rows) put every glyph 0.055*cell_h low: 1.4953 px at
    // s 0.8, 1.3084 at 0.7, 1.1215 at 0.6 — the exact per-call dy the
    // vertex-level diff measured on screens 1/6/8/15/19/30/32 before the fix
    // (pre_quad_diff_*.txt) and 0.0000 after (post_quad_diff_all.txt).
    const float top_y  = anchor_y +
        cell_h * (0.025f / 0.0708f + g_font.baseline_c8() - 1.0f);
    // Codepoints 0..255 flow through: 0..127 hit the ASCII LUT, 0x80..0xFF the
    // FGDC20 extended table (FUN_00554390 font+0x12c) — the prompt strip's nav
    // glyphs (remapped 0x80..0x8f arrows/back) resolve there. Only codepoints
    // outside both ranges fall back to '?'.
    auto glyph_of = [](wchar_t c) -> unsigned char {
        return static_cast<unsigned char>((c >= 0 && c < 256) ? c : '?');
    };
    // Pass 1: measure (FUN_005554d0: sum of (width + tracking) per mapped glyph).
    float total = 0.f;
    for (const wchar_t* p = s; *p; ++p) {
        float uv[4], wf;
        if (g_font.Glyph(glyph_of(*p), uv, &wf)) total += (wf + trk) * cell_w;
    }
    // Pass 2: draw. Align: left (FUN_00427680 default), centered (align-2,
    // -total*0.5 via _DAT_005cc32c), or right (align-1, -total — the
    // watermark path FUN_00427e00(..., 1)).
    float penX = anchor_left  ? cx
               : anchor_right ? (cx - total)
                              : (cx - total * 0.5f);
    for (const wchar_t* p = s; *p; ++p) {
        float uv[4], wf;
        const unsigned char gc = glyph_of(*p);
        if (!g_font.Glyph(gc, uv, &wf)) continue;  // no advance
        std::uint32_t uvb[4];
        std::memcpy(uvb, uv, sizeof(uvb));
        const float gw = wf * cell_w;
        // Control/nav glyphs (the FUN_004277a0-remapped range 0x7f..0x8f)
        // render in their own color when the caller supplies one. Per-glyph:
        // the BACK arrow (remap 0x09->0x7f) is RED, all other nav glyphs
        // (Select 0x08->0x81 etc.) are the caller's ctrl color (green). A
        // single prompt row can contain BOTH ("Select ... Back"), so the
        // choice MUST be per-glyph, not per-string.
        std::uint32_t use = argb;
        // Back-arrow red is (248,48,48), not pure red. MEASURED on the footer
        // band of orig_s15/s24/s1/s6 (all four byte-identical): mode RGB
        // (248,48,48). Ours was 0xff0000ff -> (255,0,0), G=B=0 on every pixel.
        // Byte order proven by a known-good control: the green constant
        // 0xff10ec00 renders as the measured original green (0,236,16), i.e.
        // out.R = const.B, out.G = const.G, out.B = const.R. Target (248,48,48)
        // => const.B=0xf8, const.G=0x30, const.R=0x30 => 0xff3030f8.
        // The green constant is already correct and is left alone.
        if (ctrl_glyph_argb != 0 && gc >= 0x7f)
            use = (gc == 0x7f) ? 0xff3030f8u /*red (248,48,48)*/ : ctrl_glyph_argb;
        if (grad_bot_frac < 0.999f) {
            const std::uint32_t a = use >> 24;
            const std::uint32_t ab =
                static_cast<std::uint32_t>(a * grad_bot_frac);
            const std::uint32_t bot = (ab << 24) | (use & 0xffffffu);
            HudIm2DQuadCorners(g_font.handle(), penX, top_y, gw, cell_h,
                               use, use, bot, bot, uvb);
        } else {
            HudIm2DQuad(g_font.handle(), penX, top_y, gw, cell_h, use, uvb);
        }
        penX += (wf + trk) * cell_w;
    }
}

// Greedy word-wrap: draw `text` centered on cx, breaking at spaces so no line
// exceeds maxchars; lines stack downward by `lh`. Used for the modal body text
// (#18/#19), whose warning strings are too long for one line. Returns next y.
float DrawWrappedCentered(const wchar_t* text, float cx, float y, float h,
                          float lh, std::uint32_t color, int maxchars) {
    wchar_t line[256]; int ll = 0;
    wchar_t word[256]; int wl = 0;
    auto emitLine = [&]() {
        if (ll > 0) { line[ll] = 0; DrawMashedString(line, cx, y, h, color, false); y += lh; ll = 0; }
    };
    auto pushWord = [&]() {
        if (wl == 0) return;
        word[wl] = 0;
        if (ll > 0 && ll + 1 + wl > maxchars) emitLine();
        if (ll > 0 && ll < 254) line[ll++] = L' ';
        for (int i = 0; i < wl && ll < 254; ++i) line[ll++] = word[i];
        wl = 0;
    };
    for (const wchar_t* p = text; ; ++p) {
        if (*p == L' ' || *p == 0) { pushWord(); if (*p == 0) break; }
        else if (wl < 254) word[wl++] = *p;
    }
    emitLine();
    return y;
}

// Same greedy word-wrap, LEFT-anchored at x (the modal body's
// FUN_004278d0/FUN_005555b0 rect layout starts at the panel's left edge).
float DrawWrappedLeft(const wchar_t* text, float x, float y, float h,
                      float lh, std::uint32_t color, int maxchars) {
    wchar_t line[256]; int ll = 0;
    wchar_t word[256]; int wl = 0;
    auto emitLine = [&]() {
        if (ll > 0) { line[ll] = 0; DrawMashedString(line, x, y, h, color, true); y += lh; ll = 0; }
    };
    auto pushWord = [&]() {
        if (wl == 0) return;
        word[wl] = 0;
        if (ll > 0 && ll + 1 + wl > maxchars) emitLine();
        if (ll > 0 && ll < 254) line[ll++] = L' ';
        for (int i = 0; i < wl && ll < 254; ++i) line[ll++] = word[i];
        wl = 0;
    };
    for (const wchar_t* p = text; ; ++p) {
        if (*p == L' ' || *p == 0) { pushWord(); if (*p == 0) break; }
        else if (wl < 254) word[wl++] = *p;
    }
    emitLine();
    return y;
}

// FUN_00474890's UV law, the 8th argument selecting the case (jump table
// 0x00474d18, cases 1..5 at 0x00474920..0x004749e8, default 0x00474a16).
// p = the 7th argument (int), k = p * (1/2048) ([0x005cead4]).
//   1: vt = 0.125 - k, vb = 1 - vt, u0 = vt,         u1 = vb
//   2: vt = 0.0625,    vb = 0.9375, u0 = 0.125 - k,  u1 = 1 - k
//   3: vt = 0.0625,    vb = 0.9375, u0 = 0.125 - (0.125 - k), u1 = 1 - (0.125 - k)
//   4: j = 0.125 - k:  vt = 0.125 - j, vb = 1 - j,   u0 = 0.0625, u1 = 0.9375
//   5: j = k:          vt = 0.125 - j, vb = 1 - j,   u0 = 0.0625, u1 = 0.9375
//   default:           vt = k,     vb = 1 - k,      u0 = k,      u1 = 1 - k
// The quad is drawn as two halves of width w * 0.5 ([0x005cc32c]): the left one
// u0 .. u1*0.5, the right one u1*0.5 .. 2*(u1*0.5), both vt .. vb. With the 9th
// argument 0 every corner takes the colour (0x00474b4a: no V0/V2 alpha fade).
void PreviewPairQuad(int handle, float x, float y, float w, float h,
                     std::uint32_t argb, int p, int mode) {
    const float k = static_cast<float>(p) * (1.0f / 2048.0f);
    float vt, vb, u0, u1;
    switch (mode) {
    case 1: vt = 0.125f - k; vb = 1.0f - vt; u0 = vt; u1 = vb; break;
    case 2: vt = 0.0625f; vb = 0.9375f; u0 = 0.125f - k; u1 = 1.0f - k; break;
    case 3: { const float j = 0.125f - k;
              vt = 0.0625f; vb = 0.9375f; u0 = 0.125f - j; u1 = 1.0f - j; } break;
    case 4: { const float j = 0.125f - k;
              vt = 0.125f - j; vb = 1.0f - j; u0 = 0.0625f; u1 = 0.9375f; } break;
    case 5: vt = 0.125f - k; vb = 1.0f - k; u0 = 0.0625f; u1 = 0.9375f; break;
    default: vt = k; vb = 1.0f - k; u0 = k; u1 = vb; break;
    }
    const float uh = u1 * 0.5f;
    const float uh2 = uh + uh;
    auto fb = [](float f) { std::uint32_t b; std::memcpy(&b, &f, 4); return b; };
    std::uint32_t uvL[4] = { fb(u0), fb(vt), fb(uh), fb(vb) };
    std::uint32_t uvR[4] = { fb(uh), fb(vt), fb(uh2), fb(vb) };
    const float hw = w * 0.5f;
    HudIm2DQuad(handle, x, y, hw, h, argb, uvL);
    HudIm2DQuad(handle, x + hw, y, hw, h, argb, uvR);
}

// FUN_0042e8b0 (0x0042e8b0..0x0042ebd0), the s18/s24 preview frame, called by
// FUN_004368e0 at 0x00436921 with its alpha byte a. Coordinates are 640x480
// virtual (the callees scale by W/640, H/480).
//   t = ftol(DAT_007f1010 * 60.0 [0x005cc728]) & 0x1ff        0x0042e8b3..0x0042e963
//   t == 0x1e0: [0x0067ea58] += 2                             0x0042e973
//   t == 0xe0:  [0x0067f0bc] += 2                             0x0042e99d..0x0042e9a5
//   [0x0067f0bc] even -> +1                                   0x0042e97f..0x0042e985
//   alphas cA ([0x0067ea58] layer) / cB ([0x0067f0bc] layer), 0x0042e98b..0x0042e9fd:
//     t < 0xe0: cA 0xff, cB 0. t < 0x100: d = t-0xe0, d < 0x10 ? (cB d<<4, cA 0xff)
//     : (cA (0x1f-d)<<4, cB 0xff). t < 0x1e0: cA 0, cB 0xff. else d = t-0x1e0,
//     d < 0x10 ? (cA d<<4, cB 0xff) : (cB (0x1f-d)<<4, cA 0xff).
//   mode = {0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3}[slot & 0xf]       0x0042e8f2..0x0042e92e
//   rect 330, 96, 270, 180 (0x43a50000 / 0x42c00000 / 0x43870000 / 0x43340000,
//     0x0042e93e..0x0042e956)
//   A (cA != 0): colour (cA*a/255)<<24 | 0xffffff, p = (((t+0x20) wrapped below
//     0x200) << 8) / 288, FUN_00474890(FUN_0042e590(0), ..)    0x0042ea2a..0x0042ea8f
//   B (cB != 0): colour (cB*a/255)<<24 | 0xffffff, p = ((t-0xe0) << 8) / 288,
//     FUN_00474890(FUN_0042e590(1), ..)                       0x0042ea9b..0x0042eaf5
//   FUN_0042e590(n) = TrackImages name [0x005f79d8 + (n + [0x0067f17c]*2)*4]
//   borders, FUN_00472c60 colour a<<24 (black):                0x0042eb05..0x0042ebb4
//     (328, 94, 2, 184), (328, 94, 274, 2), (328, 276, 274, 2), (600, 94, 2, 182)
//   [0x008990e0] += 0x20                                       0x0042ebb9..0x0042ebc7
void DrawPreviewFrame(int a) {
    static const int kMode[16] = {0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3};
    const int t = static_cast<int>(static_cast<double>(FrontendWaveT()) * 60.0) & 0x1ff;
    if (t == 0x1e0) g_pvframe_slotA += 2;
    else if (t == 0xe0) g_pvframe_slotB += 2;
    if ((g_pvframe_slotB & 1) == 0) g_pvframe_slotB += 1;
    int cA, cB;
    if (t < 0xe0) { cB = 0; cA = 0xff; }
    else if (t < 0x100) {
        const int d = t - 0xe0;
        if (d < 0x10) { cB = d << 4; cA = 0xff; }
        else          { cA = (0x1f - d) << 4; cB = 0xff; }
    } else if (t < 0x1e0) { cA = 0; cB = 0xff; }
    else {
        const int d = t - 0x1e0;
        if (d < 0x10) { cB = 0xff; cA = d << 4; }
        else          { cB = (0x1f - d) << 4; cA = 0xff; }
    }
    const float x = 330.0f, y = 96.0f, w = 270.0f, h = 180.0f;
    const int row = mashed_re::Frontend::Nav_ChallengeRow();
    // The standalone loads the first 24 of the table's 26 names (LoadTrackPreviews);
    // an index past them has no texture and the layer is skipped.
    auto layerHandle = [&](int n) {
        const int idx = n + row * 2;
        return (idx >= 0 && idx < 24) ? kHandlePreview0 + idx : 0;
    };
    if (g_previews_ready && cA != 0) {
        int e = t + 0x20;
        if (e > 0x1ff) e -= 0x200;
        const std::uint32_t c = (static_cast<std::uint32_t>((cA * a) / 255) << 24) | 0xffffffu;
        if (const int hA = layerHandle(0))
            PreviewPairQuad(hA, x * kVScale, y * kVScale, w * kVScale, h * kVScale,
                            c, (e << 8) / 288, kMode[g_pvframe_slotA & 0xf]);
    }
    if (g_previews_ready && cB != 0) {
        const std::uint32_t c = (static_cast<std::uint32_t>((cB * a) / 255) << 24) | 0xffffffu;
        if (const int hB = layerHandle(1))
            PreviewPairQuad(hB, x * kVScale, y * kVScale, w * kVScale, h * kVScale,
                            c, ((t - 0xe0) << 8) / 288, kMode[g_pvframe_slotB & 0xf]);
    }
    std::uint32_t uvf[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};
    const std::uint32_t black = static_cast<std::uint32_t>(a) << 24;
    HudIm2DQuad(0, 328.0f * kVScale, 94.0f * kVScale, 2.0f * kVScale, 184.0f * kVScale, black, uvf);
    HudIm2DQuad(0, 328.0f * kVScale, 94.0f * kVScale, 274.0f * kVScale, 2.0f * kVScale, black, uvf);
    HudIm2DQuad(0, 328.0f * kVScale, 276.0f * kVScale, 274.0f * kVScale, 2.0f * kVScale, black, uvf);
    HudIm2DQuad(0, 600.0f * kVScale, 94.0f * kVScale, 2.0f * kVScale, 182.0f * kVScale, black, uvf);
    g_chrome_slide += 0x20;
}

// Render one frame: clear to teal, present. Returns false on unrecoverable
// device loss (caller should exit).
bool RenderFrame() {
    if (!g_device) return false;

    HRESULT hr = g_device->TestCooperativeLevel();
    if (hr == D3DERR_DEVICELOST) {
        // Device lost (e.g. screensaver came up). Yield and try again next frame.
        Sleep(50);
        return true;
    }
    if (hr == D3DERR_DEVICENOTRESET) {
        hr = g_device->Reset(&g_pp);
        if (FAILED(hr)) return false;
    }

    // R4 opener: track fly-through mode (MASHED_TRACK_VIEW). Renders the
    // parsed RW world instead of the menu; dumps three orbit screenshots
    // for verification, then keeps flying.
    // R4 dev fly-through (MASHED_TRACK_VIEW) OR the ROUND-1 race flow: while the
    // GameFlow is InRace, render the loaded 3D track here (the menu is suppressed
    // — this block returns before the frontend draw).
    const bool in_race = (mashed_re::Race::GameFlow_Mode() ==
                          mashed_re::Race::GameMode::InRace);
    const bool results = (mashed_re::Race::GameFlow_Mode() ==
                          mashed_re::Race::GameMode::Results);
    // In-race pause menu: DAT_0067eca4 2..4 are 0x004929d0 mode 4 frames, which 0x00492e90 draws as a frontend frame
    // (0x00492e60 + 0x0043c5b0 + 0x00433f40, no race), so they fall through to the frontend draw below.
    if ((g_track_view || (in_race && !PauseShowsFrontend()) || results) && g_track.ready()) {
        // Parity harness: race/results frame delimiter for MASHED_DBG_DRAWSTREAM.
        // This branch `return true`s below (see the end of the block) WITHOUT
        // ever reaching the frontend delimiter further down, so before this call
        // existed the frame counter never advanced during a race and every
        // in-race draw was dropped on DrawStreamDump's Capturing() guard --
        // making the standalone's drawstream frontend-only in practice and a
        // race-state capture silently empty. Must arm the bucket BEFORE the
        // HUD/results draws in this block, not after, or they land in the
        // previous frame's bucket.
        mashed_re::D3d9Render::DrawStreamDump_OnFrameBegin();

        // WS-A s3 frame profiler (env MASHED_FRAME_PROF): wall-clock attribution of
        // the in-race frame to UpdateCar / Render / Present, to locate the real hot
        // path (the physics step measured ~0.5ms — NOT the bottleneck). QPC-based.
        static const bool s_fprof =
            (GetEnvironmentVariableA("MASHED_FRAME_PROF", nullptr, 0) > 0);
        static LARGE_INTEGER s_qf = []{ LARGE_INTEGER f;
            QueryPerformanceFrequency(&f); return f; }();
        auto QpcMs = [](LARGE_INTEGER a, LARGE_INTEGER b){
            return (double)(b.QuadPart - a.QuadPart) * 1000.0 / (double)s_qf.QuadPart; };
        LARGE_INTEGER tF0; if (s_fprof) QueryPerformanceCounter(&tF0);
        double msUpd = 0.0, msRender = 0.0, msPresent = 0.0;
        g_device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                        g_track.fog_color(), 1.0f, 0);  // horizon = fog color
        g_device->BeginScene();
        // [d1r1] per-draw recorder (MASHED_DBG_D3DREC; inert when unset): one frame's draws,
        // written at the replay shot below.
        mashed_re::DrawRec::Install(g_device);
        mashed_re::DrawRec::BeginFrame(g_track.cam_replay_row());
        static DWORD s_t0 = DetTicks();
        static DWORD s_prev = 0;
        const DWORD now = DetTicks();
        const float t = static_cast<float>(now - s_t0) * 0.001f;
        const float dt = (s_prev == 0) ? 0.f
                       : static_cast<float>(now - s_prev) * 0.001f;
        s_prev = now;
        // WS-A s4: high-resolution real frame-delta feeding the FIXED-timestep car
        // sim accumulator at the UpdateCar call below. The GetTickCount `dt` above
        // (~15.6ms granularity) stays the clock for camera/demo/`t` scheduling
        // (unchanged), but the *physics* is stepped at a fixed 60 Hz off this QPC
        // delta so the drive feel is render-fps-independent and matches the original's
        // 60fps-capped cadence (the original is frame-coupled, shim-capped at 60 —
        // see project-frame-limiter-speed-fix). Today's variable GetTickCount dt makes
        // the sim a lumpy ~64 Hz (frames with dt==0 early-return, occasional 31ms
        // double-steps) — jittery and non-deterministic run-to-run. MASHED_SIM_HZ
        // overrides the rate; =0 reverts to the old variable-dt single step (A/B hatch).
        static LARGE_INTEGER s_simPrev = []{ LARGE_INTEGER q;
            QueryPerformanceCounter(&q); return q; }();
        LARGE_INTEGER s_simNow; QueryPerformanceCounter(&s_simNow);
        double sim_real_dt = (double)(s_simNow.QuadPart - s_simPrev.QuadPart)
                           / (double)s_qf.QuadPart;
        s_simPrev = s_simNow;
        if (sim_real_dt > 0.25) sim_real_dt = 0.25;  // clamp: no spiral after a stall
        // R10: in deterministic-capture mode the physics accumulator must not see
        // real elapsed time either -- DetTicks() alone would still leave the QPC
        // delta here as a source of run-to-run divergence. Feeding it exactly one
        // synthetic frame makes the accumulator emit exactly one fixed step per
        // rendered frame, so sim state is a pure function of the frame index.
        if (g_det_clock) sim_real_dt = kDetStep;
        static const int s_simHz = []{ char b[16];
            DWORD n = GetEnvironmentVariableA("MASHED_SIM_HZ", b, sizeof b);
            return n ? atoi(b) : 60; }();
        // The placeholder free-fly dev camera (WASD move, Q/E down/up, arrows /
        // right-mouse look, R = auto-orbit) was REMOVED 2026-09-29 (user
        // request): `ci` is left at its zero default, so TrackRenderer never
        // enters its free mode and the race camera drives the view.
        // #6 (user review): the in-race driving/camera input below reads GLOBAL
        // DirectInput key + mouse state, which stays live even when our window
        // is unfocused (the device is DISCL_BACKGROUND|DISCL_NONEXCLUSIVE) --
        // so arrow keys pressed in another app were steering the car and moving
        // the camera during a race. Gate the LIVE human read on window focus
        // (g_active, set by WM_ACTIVATE). Mirrors the UpdateMenuSelection focus
        // gate (~:1868): the demo drivers bypass it so unattended capture keeps
        // working. g_race_demo/g_nav_demo/g_cfgedit_demo keep input flowing when
        // set; g_det_clock (deterministic capture) already suppresses ambient
        // input on its own, and the scripted MASHED_DRIVE_DEMO/PLAY_DEMO/
        // STEER_HOLD drivers inject on branches that take precedence over the
        // human read below, so none of them are affected by this gate.
        const bool s_live_input_ok =
            g_active || g_nav_demo || g_race_demo || g_cfgedit_demo;
        mashed_re::D3d9Render::TrackRenderer::CamInput ci;
        ci.dt = dt;
        // R10b: a deterministic capture must be immune to AMBIENT input. The
        // DirectInput device is opened DISCL_BACKGROUND|DISCL_NONEXCLUSIVE, so it
        // reads the keyboard even when this window has no focus -- typing in
        // another window while a capture runs flies the camera and steers the car.
        // That, not build nondeterminism, was R10b: two "identical" builds produced
        // a chase-cam frame and a high-orbit frame of the same simulation instant.
        // The demo drivers inject their own input, so suppressing live input here
        // costs the capture nothing.
        // R5: drive the car. Arrow keys steer/accelerate; MASHED_DRIVE_DEMO
        // injects a scripted run (accelerate, then weave) and captures shots
        // proving motion + ground snap.
        static int s_frame = 0;
        ++s_frame;
        // sim frozen on the results screen AND while paused (#3: faithful mode 7 —
        // the original's game-logic tick FUN_00492d30 skips the race tick in the
        // paused state; only the frozen scene keeps rendering).
        const bool paused = mashed_re::Race::GameFlow_IsPaused();
        if (g_track.car_ready() && !results && !paused) {
            mashed_re::D3d9Render::TrackRenderer::DriveInput di;
            di.dt = dt;
            static const bool s_drive_demo =
                GetEnvironmentVariableA("MASHED_DRIVE_DEMO", nullptr, 0) > 0;
            static const bool s_play_demo =
                GetEnvironmentVariableA("MASHED_PLAY_DEMO", nullptr, 0) > 0;
            // The HUMAN drives the player car for real keyboard play (and the
            // play-demo); the exhibition drive-demo keeps the gate auto-follow.
            g_track.SetHumanDrive(!s_drive_demo || s_play_demo);
            static float s_drive_t0 = -1.f;
            if (s_play_demo) {
                // G2 calibration: full throttle + a scripted STEER RAMP keyed to a
                // DRIVE-relative clock (starts on the first driving frame — the global
                // `t` is already ~15s by the time the race loads + countdown ends, which
                // mis-aligned the old t<3..t<12 thresholds). Phases: straight (clean
                // speed ramp), gentle-R, gentle-L, hard-R, hard-L.
                if (s_drive_t0 < 0.f) s_drive_t0 = t;
                const float td = t - s_drive_t0;
                di.accel = 1.f;
                di.steer = (td < 4.f)  ? 0.f
                         : (td < 9.f)  ? 0.5f
                         : (td < 14.f) ? -0.5f
                         : (td < 19.f) ? 1.0f : -1.0f;
            } else if (s_drive_demo) {
                // TIME-based schedule (fps varies with scene weight):
                // throttle 3s with a gentle weave from 1.5s, then coast —
                // keeps the run on the visible road, off the frozen bay.
                di.accel = (t < 3.0f) ? 1.f : 0.f;
                di.steer = (t > 1.5f) ? 0.35f * std::sin(t * 0.8f) : 0.f;
            } else if (g_kbd && !g_det_clock && s_live_input_ok) {   // R10b/#6: no ambient/unfocused steering
                auto dn = [&](int k) { return (g_keys[k] & 0x80) != 0; };
                di.accel = (dn(DIK_UP) ? 1.f : 0.f) - (dn(DIK_DOWN) ? 1.f : 0.f);
                // [PLAYTEST-STEER-SIGN 2026-11-22] The original's keyboard cook puts LEFT in steer byte [0] and RIGHT
                // in byte [1]: FUN_00498510 binds action 9 to 0xcb (DIK_LEFT) and action 10 to 0xcd (DIK_RIGHT)
                // for the type-2 slot (puVar8[9] / puVar8[10], cfg + 0x108 + action*4), and the cook FUN_00496530
                // stores action 9 to ctrl + 0 (0x00496633 push 9 .. 0x0049664f mov [ebp+0x7f1038], al) and action
                // 10 to ctrl + 1 (0x00496655 push 0xa .. 0x0049666b mov [ebp+0x7f1039], al). FUN_004709a0 hands
                // that block (0x00470a04, 0x007f1038 + slot*0x4c) to the car as its input bytes. The port maps
                // steer > 0 to byte [0] (VehiclePhysicsRun.cpp WS-A8-STEER), so LEFT is +1 here. It was RIGHT = +1,
                // which put RIGHT in byte [0] and steered the player car the wrong way (Mariano's playtest,
                // keyboard). The swap at 0x00496717 (DAT_007f0f30, zeroed at 0x0049250a) is not modelled: 0 by default.
                di.steer = (dn(DIK_LEFT) ? 1.f : 0.f) - (dn(DIK_RIGHT) ? 1.f : 0.f);
            }
            // A8 (2026-08-26): MASHED_STEER_HOLD — a HELD steer, full accel, for the
            // whole run. MEASUREMENT HARNESS ONLY; it commands input, it changes no
            // computed value.
            //
            // Why it exists: the original-side A8 captures are a HELD FULL LOCK. Per
            // verify/a8_steer_20260824/orig_steerR.msd.provenance.json the argv is
            // `--statediff-drive --statediff-drive-late --statediff-steer 1 --hold 38`,
            // i.e. the cook injector (0x00496530) pinned full accel and steer +1 for
            // the entire capture — steerAng0 (+0x1a8) reads +33.87 deg in 1155 of 1210
            // driving frames. MASHED_PLAY_DEMO, which produced every port-side A8
            // capture, is instead a FIVE-PHASE calibration ramp (:2640-2643):
            // straight / +0.5 / -0.5 / +1.0 / -1.0. Measured on
            // verify/a8_velvec_20260825/bitexact3_motion.log: io.steer takes exactly
            // those five values, with 352 of 1100 frames at -1.000 — FULL LOCK LEFT
            // while the original is turning right.
            //
            // So every port-vs-original slip median in the first twenty-one A8
            // follow-ups compares a sustained right-hand turn against a mixture of
            // left, right and straight. That is the A8 trap-6 failure (control for
            // regime before comparing) baked into the recipe. This knob makes the two
            // sides commandable to the same manoeuvre.
            //
            // Overrides every branch above deliberately, and forces accel to 1 because
            // the original's cook always drives full accel (scenario_launch.py:853-854).
            // MASHED_STEER_HOLD_AFTER (seconds, drive-relative, default 4) delays the
            // hold: full accel STRAIGHT until then, hold after. Two reasons, both
            // measured:
            //   1. The original armed its cook LATE — the provenance argv carries
            //      `--statediff-drive-late`. Holding from the grid is not what the
            //      reference capture did.
            //   2. Holding full lock from the grid drives the port straight off the
            //      track: a 194-frame run took ELEVEN reseeds (vs 20 per 1100 on the
            //      ramp) and the race self-terminated by td=6s, tripping the
            //      race-ended-early safety at :1374-1378 (CAPMODE logged
            //      mode=Frontend). A straight run-up first is what makes a sustained
            //      turn at speed observable at all.
            //
            // [U-9145 2026-09-29] THE ONSET IS COUNTED IN SIM STEPS, NOT REAL SECONDS.
            // It used to be `td = t - s_drive_t0` against a real-time clock, decided
            // ONCE PER RENDER FRAME, while the car sim runs on the fixed-timestep
            // accumulator below (`s_simAccum += sim_real_dt`, 1/s_simHz per step). So
            // the SIM STEP at which the hold begins was a function of the RENDER FRAME
            // RATE, i.e. of CPU load. MEASURED (verify/player_reg_20260929/pt2_*,
            // a8 recipe at HEAD, high-precision per-step player trace): with the three
            // opponents updated the hold begins at sim step 60, with
            // MASHED_MEASURE_NOOPP=1 it begins at sim step 59 — the traces are
            // bit-identical for 58 steps and then run one frame out of phase. That one
            // step is enough: the donut is chaotic through the off-mesh recovery at
            // TrackRenderer.cpp:2805-2829, which HALVES car_speed_ on every trigger, and
            // the two phases take 11 vs 71 recoveries over the same 1080 frames.
            // That is the whole of U-9145 / U-D2-OPPONENT-COUPLING: the opponents do not
            // couple into the player through any shared physics global, they couple
            // through the frame rate into the HARNESS's own trigger. Counting sim steps
            // removes the channel; the threshold is the same 4 s, now measured on the
            // sim clock the car is actually integrated on.
            bool  steerHoldOn        = false;
            float steerHoldVal       = 0.f;
            long  steerHoldAfterStep = 0;
            {
                static const float s_steerHold = [] {
                    char buf[32];
                    const DWORD n = GetEnvironmentVariableA("MASHED_STEER_HOLD", buf,
                                                            sizeof(buf));
                    if (n == 0 || n >= sizeof(buf)) return 2.f;   // 2 = unset sentinel
                    return (float)atof(buf);
                }();
                static const float s_steerHoldAfter = [] {
                    char buf[32];
                    const DWORD n = GetEnvironmentVariableA("MASHED_STEER_HOLD_AFTER",
                                                            buf, sizeof(buf));
                    if (n == 0 || n >= sizeof(buf)) return 4.f;
                    return (float)atof(buf);
                }();
                if (s_steerHold <= 1.f && s_steerHold >= -1.f) {
                    if (s_drive_t0 < 0.f) s_drive_t0 = t;   // kept: other diags read it
                    steerHoldOn  = true;
                    steerHoldVal = s_steerHold;
                    const int hz = (s_simHz > 0) ? s_simHz : 60;
                    steerHoldAfterStep =
                        static_cast<long>(s_steerHoldAfter * static_cast<float>(hz) + 0.5f);
                    di.accel = 1.f;
                    di.steer = 0.f;   // replaced per SIM STEP below
                }
            }
            // The sim-step counter the hold is keyed on. It starts on the first frame
            // this whole `car_ready_ && !results && !paused` block runs, i.e. exactly
            // where `s_drive_t0` used to start, so the onset lands in the same place —
            // it is only the CLOCK that changes, from render-real-time to sim-time.
            static long s_steerHoldStep = 0;
            auto steerHoldApply = [&]() {
                if (!steerHoldOn) return;
                di.steer = (s_steerHoldStep < steerHoldAfterStep) ? 0.f : steerHoldVal;
                ++s_steerHoldStep;
            };
            LARGE_INTEGER uA, uB; if (s_fprof) QueryPerformanceCounter(&uA);
            int simStepsThisFrame = 0;
            if (s_simHz <= 0) {
                // A/B hatch (MASHED_SIM_HZ=0): original variable-dt single step.
                steerHoldApply();
                g_track.UpdateCar(di);   // di.dt already == the GetTickCount dt
                simStepsThisFrame = 1;
            } else {
                // FIXED-timestep accumulator: advance the car sim in exact 1/s_simHz s
                // real-time steps, 0..N this render frame (decoupled from render fps).
                // Input (di.accel/di.steer) was sampled once above and is held across
                // the frame's sub-steps. Cap at 6 (=10 fps floor) so a hitch can't
                // spiral; the 0.25s clamp on sim_real_dt is the matching ceiling.
                const float kSimStep = 1.0f / (float)s_simHz;
                static double s_simAccum = 0.0;
                s_simAccum += sim_real_dt;
                while (s_simAccum >= (double)kSimStep && simStepsThisFrame < 6) {
                    di.dt = kSimStep;
                    steerHoldApply();
                    g_track.UpdateCar(di);
                    s_simAccum -= (double)kSimStep;
                    ++simStepsThisFrame;
                }
            }
            if (s_fprof) { QueryPerformanceCounter(&uB); msUpd = QpcMs(uA, uB); }
            // WS-A s4 proof: log render-fps vs sim-Hz once/sec during calibration so
            // the trace shows the sim is decoupled at a fixed rate regardless of how
            // fast the render loop spins.
            if (s_play_demo) {
                static double s_winT0 = -1.0;
                static int s_winFrames = 0, s_winSteps = 0;
                ++s_winFrames; s_winSteps += simStepsThisFrame;
                const double tnow = (double)now * 0.001;
                if (s_winT0 < 0.0) s_winT0 = tnow;
                if (tnow - s_winT0 >= 1.0) {
                    const double span = tnow - s_winT0;
                    if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                        std::fprintf(lf, "SIMHZ render_fps=%.1f sim_hz=%.1f "
                                     "(frames=%d steps=%d span=%.2fs cfg=%d)\n",
                                     s_winFrames / span, s_winSteps / span,
                                     s_winFrames, s_winSteps, span, s_simHz);
                        std::fclose(lf);
                    }
                    s_winT0 = tnow; s_winFrames = 0; s_winSteps = 0;
                }
            }
            // engine note (real permdict eng1) rises with speed
            mashed_re::Audio::EngineSetRpm(
                g_track.car_speed() / (g_track.world_radius() * 0.25f + 1e-3f));
            // [D4-WSJ-WIRE] knob ON only: FUN_00466b50's race case (event ring + per-car engine voices).
            mashed_re::Audio::WireRaceTick(
                g_track.car_speed() / (g_track.world_radius() * 0.25f + 1e-3f));
            if (s_play_demo) {   // control proof: log player yaw vs steer under input
                static float s_yaw_log_t = -1.f;
                if (t - s_yaw_log_t > 0.25f) {
                    s_yaw_log_t = t;
                    float cp[3]; g_track.car_pos(cp);
                    std::FILE* lf = std::fopen(kLogPath, "a");
                    if (lf) {
                        std::fprintf(lf, "PLAY-DEMO td=%.2f steer=%+.2f "
                                     "car_yaw=%.4f pos=(%.1f,%.1f) speed=%.2f\n",
                                     (s_drive_t0 < 0.f ? 0.f : t - s_drive_t0), di.steer,
                                     g_track.car_yaw(), cp[0], cp[2],
                                     g_track.car_speed());
                        std::fclose(lf);
                    }
                }
            }
            // Power-up fire input: SPACE's HELD state every frame when driving
            // manually (the dispatcher derives press/held/release -- fire_mode
            // 2/3/1 -- itself, D3 WS-D G-D1); in the drive demo, arm one of each
            // effect on a schedule plus any collected one.
            if (s_drive_demo) {
                static bool fm=false, fb=false, fs=false, fn=false;
                if (!fm && t > 3.8f) { g_track.FirePowerupKind(0); fm=true; }
                if (!fb && t > 4.0f) { g_track.FirePowerupKind(3); fb=true; }
                if (!fs && t > 5.4f) { g_track.FirePowerupKind(2); fs=true; }
                if (!fn && t > 6.0f) { g_track.FirePowerupKind(1); fn=true; }
                if (g_track.pickup_held() >= 0) g_track.FireHeldPowerup();
            } else if (g_kbd) {
                g_track.SetPowerupFire((g_keys[DIK_SPACE] & 0x80) != 0);
            }
        }
        // R6 match flow: when a round ends, hold ~3s on the result then start
        // the next round (or finish the match).
        if (g_track.round_mode_ && g_track.round_winner() >= 0 &&
            g_track.match_winner() < 0) {
            static float s_round_end_t = -1.f;
            // [D3-CF-K357] MASHED_R7_EXIT (default ON since 2026-10-25, L-16): FUN_00410860's gate instead of the 3.0 s hold, one tick per
            // frame after the round-end frame. TrackRenderer::RoundEnd7ExitTick, verify/k357_20261025/PREREG_D3-CF-K357.md.
            const bool r7x = g_track.RoundEnd7ExitActive();
            const bool r7xFirst = (s_round_end_t < 0.f);
            if (s_round_end_t < 0.f) {
                s_round_end_t = t;
                if (std::FILE* lf = std::fopen(kLogPath, "a")) {   // [G4] round trace
                    std::fprintf(lf, "R6 ROUND END winner=car%d scores=[%d,%d,%d,%d]\n",
                                 g_track.round_winner(), g_track.score(0), g_track.score(1),
                                 g_track.score(2), g_track.score(3));
                    std::fclose(lf);
                }
            }
            if (r7x ? (!r7xFirst && g_track.RoundEnd7ExitTick()) : (t - s_round_end_t > 3.0f)) {
                const int r7xRound = g_track.round_no();
                g_track.NextRoundOrEnd();
                if (r7x) {   // [D3-CF-R7INPUT] exit-frame trace, MASHED_R7_EXIT only
                    if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                        std::fprintf(lf, "R7X EXIT det_frame=%u round %d -> %d match_winner=%d\n",
                                     static_cast<unsigned>(g_det_frame), r7xRound, g_track.round_no(),
                                     g_track.match_winner());
                        std::fclose(lf);
                    }
                }
                s_round_end_t = -1.f;
            }
        }
        // Dev/verification: MASHED_RESULT_DEMO forces the match to end ~5s in so
        // the post-race results flow can be exercised + captured.
        if (in_race) {
            static const bool s_result_demo =
                GetEnvironmentVariableA("MASHED_RESULT_DEMO", nullptr, 0) > 0;
            // [G4] MASHED_PLAYTHROUGH: let the REAL elimination match resolve naturally
            // (no force-end). The per-car speed spread (VehiclePhysicsRun kSlotCapMul) makes
            // the field separate so the camera-zoom elimination rule fires + rounds resolve.
            static const bool s_playthrough =
                GetEnvironmentVariableA("MASHED_PLAYTHROUGH", nullptr, 0) > 0;
            if (s_result_demo && !s_playthrough && t > 5.0f && g_track.match_winner() < 0)
                g_track.ForceMatchEnd();
            // Match over -> record the result (progression) then, after a ~3s
            // hold on the winner banner, show the results screen.
            if (g_track.match_winner() >= 0) {
                static float s_match_end_t = -1.f;
                if (s_match_end_t < 0.f) {
                    s_match_end_t = t;
                    // persist progress once on match end (player win unlocks next)
                    mashed_re::Race::Campaign_OnRaceResult(
                        mashed_re::Race::Campaign_SelectedTrack(),
                        g_track.match_winner(), g_track.car_position(0));
                }
                if (t - s_match_end_t > 3.0f) {
                    mashed_re::Race::GameFlow_RequestResults();
                    s_match_end_t = -1.f;
                }
            }
        }
        LARGE_INTEGER rA, rB; if (s_fprof) QueryPerformanceCounter(&rA);
        g_track.Render(g_device, t, &ci);
        // E2'b step 3: the librw submit path, in-loop and beside the D3D9 draws that
        // librw does not take (sky, particles, pickups). It draws the static
        // world plus every queued prop/car instance.
        // AFTER Render(), not before, for two reasons: Render() is what resolves
        // this frame's camera and publishes it into RaceSceneState (last_eye_ /
        // last_at_ / the projection quartet), and it is where fog/light state is
        // live -- so submitting first would draw last frame's camera. It issues no
        // Clear and no Begin/EndScene.
        if (mashed_re::LibRw::RaceSubmit_Active())
            mashed_re::LibRw::RaceSubmit_Render(g_track);
        if (s_fprof) { QueryPerformanceCounter(&rB); msRender = QpcMs(rA, rB); }
        // In-race 2D overlay (on top of the 3D scene). The track renderer
        // leaves ZENABLE off on exit, so HudIm2DQuad/DrawMashedString draw
        // correctly here.
        //
        // FAITHFULNESS BOUNDARY. Everything under `if (standings)` below, plus
        // the three kStand text lines, is a PORT of the original's between-round
        // "Current Standings" screen (DAT_0063ba8c in {5,6,7} — HudIngameDispatch
        // 0x0040dfc0's guard). Everything gated on s_dev_hud is INVENTED
        // presentation with no original counterpart and is OFF by default.
        //
        // Why off by default: while DRIVING the original draws NO 2D HUD at all.
        // DAT_0063ba8c == 3 is mid-race driving and emits exactly one fully
        // transparent quad per frame with the font pipe silent — measured over a
        // free-running capture, re/analysis/race_hud_capture_20260902.md
        // Finding 3 / Finding 20. So a lap counter, a position readout, a
        // countdown number, a winner banner and power-up text are all things
        // this port made up: there is no RVA to cite for any of them and they
        // cannot appear in a draw-list diff except as extra rows. They stay
        // available for development because the standalone is otherwise hard to
        // drive blind, behind MASHED_DEV_HUD=1.
        static const bool s_dev_hud =
            (GetEnvironmentVariableA("MASHED_DEV_HUD", nullptr, 0) > 0);
        // NOTE the gate no longer excludes `results`, and now ADMITS it even
        // without round_mode_. The original has no separate post-race results
        // screen: the end-of-match screen IS this standings screen (states
        // 5/6/7), so the Results GameMode renders the ported overlay rather than
        // the invented panel that used to live at the bottom of this block.
        //
        // `|| results` is DEFENSIVE, not load-bearing: round_mode_ is in fact
        // true on both routes into a race — RaceSession::Begin calls
        // StartMatch() (RaceSession.cpp) for a frontend race, and the
        // MASHED_ROUND dev path calls it at exe_main.cpp:7482. The term is kept
        // so the results dwell cannot end up with a blank screen if a third
        // route ever reaches Results without a match having been started.
        //
        // Verified 2026-09-03 on the race-demo flow (MASHED_RACE_DEMO=1
        // MASHED_RESULT_DEMO=1 MASHED_GOTO=6, 800x600):
        // verify/run_31960/race1/00_results.bmp shows the ported chrome, the
        // three text lines, four badge rows and the point circles on the Results
        // screen, and 01_grid.bmp (mid-race, no winner yet) is clean — no HUD
        // ink at all, matching the original's silent driving state.
        if ((g_track.round_mode_ || results) && g_bridge_installed) {
            std::uint32_t uvf[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};

            // Standings row layout, MEASURED from the original reference
            // backbuffer verify/race_hud/orig_drive_late.png (640x480) by pixel
            // analysis of the saturated UI ink. This layer had to be measured
            // from pixels rather than a draw list because it is emitted on the
            // RW pipeline device slots (0x118/0x11c/0xe8), NOT on the Im2D or
            // Im3D pipes, so it appears in no capture — see
            // re/analysis/race_hud_capture_20260902.md Findings 4 and 6.
            //
            // Score-bar frame is the cleanest signal: 4 bands, each h=17,
            // x 87..179 (w=93), centres y = 107.0 / 160.0 / 213.0 / 267.0,
            // i.e. pitch 53.33. The icon red-ink box (x 33..74, w=42, h=48) and
            // the point circles (x 185..246, diameter ~40) independently agree
            // on those four centres.
            //
            // [UNCERTAIN U-9076] These are pixel extents of VISIBLE INK, not
            // emitter arguments, so the true quad rects may be larger than the
            // ink they contain (a sprite with transparent margin measures
            // small). Residual is a ~0-4 px ink-vs-quad reconciliation; close it
            // by diffing emitted quad rects, not ink.
            //
            // The layout is now emitter-CORROBORATED: projecting
            // ENDPOINTPANEL.DFF's row translations {0.48, y, 1.0}, y in
            // {0.25, 0.15, 0.05, -0.05} (DAT_005f337c, written by
            // FUN_0041cbc0 @0x0041cbc0) through the standings camera
            // (FUN_0040de30 @0x0040de30: identity frame, parallel projection,
            // view window {0.6, 0.45}) gives row centres 106.7 / 160.0 /
            // 213.3 / 266.7 against the 107 / 160 / 213 / 267 measured here.
            //
            // The icon/bar/circle art IS ported now (real endpointpanel
            // atomics, Findings 14/16/18/20); the coloured rects that used to
            // stand in for them survive only as the g_standings_ready == false
            // fallback so a failed asset load does not silently blank the row.
            const float kUiS   = static_cast<float>(kWidth) / 640.0f;  // 1.25 @800
            // The four measured centres are used VERBATIM rather than a uniform
            // pitch: the measured spacing is 53, 53, 54 (not a constant), so a
            // single 53.333 pitch drifted the two middle rows by 0.67px.
            const float kRowCy[4] = {107.0f, 160.0f, 213.0f, 267.0f};
            const float kIconX = 33.0f, kIconW = 42.0f, kIconH = 48.0f;
            const float kBarX  = 87.0f, kBarW  = 93.0f, kBarH  = 17.0f;
            const float kCircCx = 215.0f;   // (185+246)/2

            // ---- Standings chrome: letterbox bands + edge rules -------------
            // PORTED (not invented). The original draws these on its standings
            // screen (DAT_0063ba8c in {5,6,7}) as four consecutive
            // ChromeBaseDraw 0x00472c60 calls; args recovered by disassembling
            // the call sites 0x0042a2a8 / 0x0042a2d4 / 0x0042a302 / 0x0042a327
            // (cdecl, last push = arg1), and every constant is read from the
            // image rather than inferred:
            //   _DAT_005cd6d8 = 480.0   (0x0042a2ad fld)
            //   _DAT_005cd6d4 =  64.0   (0x0042a2c2 fsub)
            //   _DAT_005cc730 =  80.0   (0x0042a30d fadd)
            //   band height    = 80.0   (0x0042a27c push 0x42a00000)
            //   width          = 640.0  (0x0042a289 push 0x44200000)
            //   DAT_008991b4   =   0.0  band offset, 0 at settle
            // Emission order matches the captured original stream (band top,
            // band bottom, rule at bottom edge, rule at top edge) — see
            // re/analysis/race_hud_capture_20260902.md Finding 6.
            //
            // Colours are the ORIGINAL's packed dwords, NOT pre-swapped screen
            // ARGB: ChromeBaseDraw's own cited R<->B swap (U-3415) is the only
            // conversion, per the parity-harness colour convention.
            //
            // Chrome ENTRY SLIDE (U-9075 / Finding 17). The original slides the
            // bands+rules in from the screen edges over ~6 frames on entry, then
            // holds. It is a POSITION slide via the band offset B = DAT_008991b4,
            // NOT an alpha fade: the alpha is a constant 0xff000000 literal in
            // every ChromeBaseDraw arg (FUN_00429e10) -- the old "alpha from BL"
            // note was wrong. The game inits B negative (FUN_00429b70:
            // B = -(48064/tick), _DAT_005cd6c8=48064) and ramps it to 0 by
            // +tick*0.025/frame (FUN_00429310, _DAT_005cc9a4=0.025), clamping at 0
            // (DAT_005d757c=0.0). MEASURED on the original (race_hud_burst free-run
            // across entry, per-frame Present index): top-band y =
            // -81.25,-62.5,-43.75,-25,-6.25,0 over f1681..f1686 at 800-space,
            // alpha 0xff throughout, identical in states 6 and 7 (state 5 draws no
            // chrome). In this 640-space input that is band_off -65..0 by +15/frame
            // (ChromeBaseDraw scales x1.25 to emit). Replicated as a 5-frame linear
            // ramp; the port is fixed-60Hz like the shim-capped original measured.
            // `|| results` is what makes the Results GameMode render this ported
            // screen. It is not redundant with match_winner(): it also pins the
            // overlay up for the whole frozen-scene results dwell regardless of
            // what the race layer does with its winner fields after the match.
            const bool standings = (g_track.round_winner() >= 0 ||
                                    g_track.match_winner() >= 0 || results);
            static int  s_chrome_slide = 6;      // >=6 settled; reset on entry edge
            static bool s_stand_prev   = false;
            if (standings && !s_stand_prev) s_chrome_slide = 0;   // rising edge
            s_stand_prev = standings;
            if (standings) {
                // band_off = B: -65 -> 0 over 5 frames (+15/frame), then holds.
                float band_off = -65.0f + 15.0f * static_cast<float>(s_chrome_slide);
                if (band_off > 0.0f) band_off = 0.0f;
                if (s_chrome_slide < 6) ++s_chrome_slide;
                const float band_h   = 80.0f;
                const float bottom_y = 480.0f - band_off - 64.0f;  // settled = 416
                const float rule_y   = band_off + 80.0f;           // settled = 80
                ChromeBaseDraw(0.0f, band_off, 640.0f, band_h, 0xff000000u);
                ChromeBaseDraw(0.0f, bottom_y, 640.0f, band_h, 0xff000000u);
                ChromeBaseDraw(0.0f, bottom_y, 640.0f, 1.0f,   0xffffffffu);
                ChromeBaseDraw(0.0f, rule_y,   640.0f, 1.0f,   0xffffffffu);
            }
            // ----------------------------------------------------------------
            // Scoreboard: one row per car. Rows are placed on the MEASURED
            // layout above and scaled by kUiS so they share the coordinate
            // space of the ported chrome/text (which scale through
            // ChromeBaseDraw / kWidth). Previously these passed RAW unscaled
            // pixels, which at 800x600 put them in the upper-left ON TOP OF the
            // ported title — that is the defect this replaces.
            // Finding 14: the per-car rows now draw the REAL endpointpanel art
            // (car badge + point circle + score bar) via HudIm2DQuad, on the
            // Finding-10 measured layout. Placeholder rects are kept only as a
            // fallback when the assets did not load (do NOT silently blank).
            //
            // The rows draw ONLY on the standings screen (same gate as the
            // chrome above), matching the original: HudIngameDispatch renders the
            // endpointpanel widget groups only in states {5,6,7}, never while
            // driving (state 3 has NO 2D HUD — Finding 3). The earlier scaffold
            // drew them every round-mode frame; with real badges that over-draws
            // the live driving view, so gate them here.
            if (standings) {
            // (The old "leader" computation lived here -- top score, ties to
            // lowest index, overridden by a decided round/match winner. It was a
            // guess at the crown gate and is gone: FUN_0040b930 shows the crown is
            // a per-car score>=threshold test, not a single-leader election.)
            // Fallback placeholder colours (packed-dword convention: the
            // reimpl's R<->B swap turns these into the intended screen colours).
            static const std::uint32_t kFbCol[4] = {0xff4040e0u, 0xffffa040u,
                                                    0xff60d040u, 0xff40c0e0u};
            // U-9072 non-degenerate verification: MASHED_ROUND_SCORES="a,b,c,d"
            // overrides the per-row bar cell count so distinct known mid-range
            // scores can be captured (a tiling difference is invisible at 0 or
            // full, or when all rows are equal). Display-only, not set in play;
            // analogous to MASHED_ROUND_COLOURS.
            static int  s_hud_scores[4]  = {0, 0, 0, 0};
            static bool s_hud_scores_set = false;
            static bool s_hud_scores_init = false;
            if (!s_hud_scores_init) {
                s_hud_scores_init = true;
                char sc[64] = {};
                if (GetEnvironmentVariableA("MASHED_ROUND_SCORES", sc,
                                            sizeof(sc)) > 0) {
                    s_hud_scores_set = true;
                    int ci = 0; char* tok = std::strtok(sc, ",");
                    while (tok && ci < 4) {
                        s_hud_scores[ci++] = std::atoi(tok);
                        tok = std::strtok(nullptr, ",");
                    }
                }
            }
            // ---- row order: sorted DESCENDING by score -------------------
            // FUN_0040b540 @0x0040b540. The original does NOT draw row r for
            // car r. It copies the per-car scores DAT_008a94e0[0..3], substitutes
            // -100 for absent slots (DAT_007f1a14[slot*4] == -1), bubble-sorts
            // DESCENDING carrying the player index along, and stores the result in
            // DAT_0063cdf8[row]. FUN_0041c410 then locates a group's row by
            // searching DAT_0063cdf8 for its player index (group+0x108) -- so row 0
            // is the highest scorer. Modes 4/7 replace the order wholesale via
            // FUN_00417740 and mode 9 uses a fixed two-entry order; neither is
            // reachable here -- [UNCERTAIN U-9080], unmodelled.
            //
            // This was previously row == car. That is invisibly correct whenever
            // the scores already descend with car index -- which is exactly the
            // case in the demo and in orig_stand7.bmp (8,7,5,4) -- so no capture
            // ever caught it. All four participants exist in the port, so the
            // -100 absent-slot sentinel has no effect and is not modelled.
            auto EffScore = [&](int car) {
                return s_hud_scores_set ? s_hud_scores[car] : g_track.score(car);
            };
            int order[4] = {0, 1, 2, 3};
            {
                int sk[4];
                for (int a = 0; a < 4; ++a) sk[a] = EffScore(a);
                for (int a = 3; a > 0; --a)          // adjacent-swap, descending
                    for (int b = 0; b < a; ++b)
                        if (sk[b] < sk[b + 1]) {
                            const int ts = sk[b]; sk[b] = sk[b + 1]; sk[b + 1] = ts;
                            const int to = order[b]; order[b] = order[b + 1];
                            order[b + 1] = to;
                        }
            }
            // ---- points target + crown threshold (U-9078 RESOLVED) -------
            // Both are now the ported functions rather than the two ad-hoc
            // expressions that used to live here and at the score bar below.
            //
            // DAT_0067ea64 != 0 means TEAM PLAY. The long-standing "team-mode
            // flag" label in this tree is CORRECT; what it lacked was evidence,
            // which is now cited (U-9078 RESOLVED, Finding 23):
            //   * the mode-select entry that sets it is ENGLISH.DAT message
            //     0x140 "Team Play" -> menu action 0xff2e0000 -> FUN_0043dfd0
            //     `DAT_0067ea64 = (uVar10 == 0xff2e0000)`. Its sibling 0x13e is
            //     "Standard Play".
            //   * FUN_004368e0 @0x00436e1a keeps it in sync with the setup
            //     screen's row-7 toggle: `DAT_0067ea64 = DAT_0067eaac ^ 1`
            //     (toggle written ^1 at 0x004403b5 / 0x00440920).
            //   * that same branch draws a two-line DESCRIPTION CAPTION of the
            //     resulting scoring, at fixed screen positions: message 0x124
            //     "First to 12 points wins." when eaac != 0 with 3 extra
            //     players, else 0x12c "First to 8 points wins."
            // CAUTION, because a first pass got this wrong: 0x124/0x12c are the
            // CONSEQUENCE caption, not the flag's name. Reading them as the
            // definition yields "ea64 is the points-target selector", which
            // fits both consumers below and is still WRONG -- it cannot explain
            // the 0x140 "Team Play" writer or the team-scoring grouping over
            // DAT_007f1a18 in 0x0040eee0. The points target is what team play
            // IMPLIES, not what the flag means.
            // So: team play -> target 8 / crown 7; standard play with 4
            // participants -> target 12 / crown 10.
            //
            // FUN_0040b890 @0x0040b890 (points target == score-bar max):
            //   base = 12 if participants == 4 else 8   (DAT_008a94d0)
            //   -> 8 if DAT_0067ea64 != 0; -> 8 if rule == 1; -> 8 if rule == 2
            // FUN_0040b8e0 @0x0040b8e0 (crown threshold), same shape:
            //   base = 10 if participants == 4 else 7
            //   -> 7 if DAT_0067ea64 != 0; -> 7 if rule == 1; -> 7 if rule == 2
            // The arms therefore pair as (target 12, crown 10) and
            // (target 8, crown 7). Note the offset is NOT constant -- 12-2 but
            // 8-1 -- so the old "max = threshold + 2 in both arms" comment here
            // was wrong; it is reported as the code computes it, not smoothed.
            //
            // UPDATED 2026-09-04: this no longer reads a private display bool.
            // Team scoring IS ported now (TrackRenderer::ScoreOnEliminationTeams,
            // the DAT_0067ea64 arms of FUN_0040eee0), and MASHED_TEAM_PLAY=1
            // writes the real global at race start, so the points target, the
            // crown threshold and the scorer all read DAT_0067ea64 itself --
            // one source, not two that can drift. The participant count is 4
            // (kRaceCars); a variable-participant race would feed it here
            // rather than needing this code changed.
            const int kParticipants = 4;                       // DAT_008a94d0
            const int kEa64 =                                  // DAT_0067ea64
                *reinterpret_cast<const std::int32_t*>(0x0067ea64);
            const int rule_now      = g_track.race_rule();     // DAT_007f0fd0
            // FUN_0040b890 / FUN_0040b8e0: the one body each, Gameplay/Thresholds_ah4.cpp.
            const int kPointsTarget =
                GridCount8or12Core(kParticipants, kEa64, rule_now);
            const int kWinThreshold =
                ScoreThreshold7or10Core(kParticipants, kEa64, rule_now);
            for (int r = 0; r < 4; ++r) {
                const int i = order[r];
                const float cy = kRowCy[r];
                const float ix = kIconX * kUiS;
                const float iy = (cy - kIconH * 0.5f) * kUiS;
                const float iw = kIconW * kUiS, ih = kIconH * kUiS;
                // ---- car badge (SFX.piz::INTERFACE.TXD NFL* art) ------------
                // Finding 16: the badge is the car's Player Colour, bound to the
                // real source (DAT_007f1a1c per-car array in the original;
                // g_track.car_colour(i) here). The original selects the badge
                // atomic as `1 << (&DAT_007f1a1c)[car*4]` (FUN_0041adb0), and the
                // colour->name map is {0:Red,1:Bluejay,2:Melon,3:Gold,4:Pink,
                // 5:Shadow} (audio DAT_006041f0, AudioEngine.h:62). NFLShadow is
                // the drop shadow drawn behind the badge (and is itself colour 5).
                static const int kColourBadge[6] = {
                    kStandRed, kStandBluejay, kStandMelon,
                    kStandGold, kStandPink, kStandShadow };
                int col = g_track.car_colour(i);
                if (col < 0 || col > 5) col = 0;
                if (g_standings_ready) {
                    HudIm2DQuad(kHandleStand0 + kStandShadow, ix, iy, iw, ih,
                                0xffffffffu, uvf);
                    HudIm2DQuad(kHandleStand0 + kColourBadge[col], ix, iy, iw, ih,
                                0xffffffffu, uvf);
                } else {
                    HudIm2DQuad(0, ix, iy, iw, ih, kFbCol[i], uvf);
                }
                // ---- score bar: OrangeDisplay FRAME + dark fill cells --------
                // U-9072 / Finding 18. The bar is an OrangeDisplay orange frame
                // (static, full width) with DARK 0xff323232 fill cells drawn
                // left-to-right, ONE PER POINT. The original scales a cell-
                // patterned dark element by score/max (FUN_0041c410 applies
                // FUN_004c13e0(atom,{score/max,1,1}) = an RwFrame X-scale to the
                // fill atoms group+0x88/0x94; score = (&DAT_008a94e0)[car] via
                // FUN_0040b6d0, max = 8 or 12 via FUN_0040b890). With an integer
                // score and a 12-slot frame that yields exactly `score` visible
                // dark cells. The 0xff323232 IS the fill (the Finding-14 "grey
                // override"), OrangeDisplay is the FRAME -- Finding 15 had these
                // swapped (grey backing + orange fill). Cell geometry MEASURED
                // from verify/race_hud/orig_drive_late.bmp (640-space): first
                // cell x=90 (=kBarX+3), pitch 7, dark width 6, ~8 px tall centred
                // on the row; rows there read 8/7/5/4 cells == their scores.
                // max is hardcoded 12 (the default; FUN_0040b890 returns 8 in
                // some game modes -- U-9072 note, not exercised by the demo).
                const float bx = kBarX * kUiS;
                const float by = (cy - kBarH * 0.5f) * kUiS;
                const float bw = kBarW * kUiS, bh = kBarH * kUiS;
                // Frame: single OrangeDisplay sub-rect (a22 top-half, u 0.178..1.0
                // v 0..0.5) stretched across the bar. This is DFF-EXACT, not an
                // approximation -- U-9077 RESOLVED, see Finding 20.
                //
                // The "4-piece composition" premise of Finding 14 / U-9072 residual
                // A was FALSE. Projecting ENDPOINTPANEL.DFF through the standings
                // camera (orthographic, view window {0.6,0.45}, camera frame forced
                // to identity every frame by FUN_0040de30 @0x0040de30, so
                // screen_x = (wx/0.6+1)*320) gives, for the four OrangeDisplay
                // atomics:
                //   a21  93.1 px wide, UV u 0.178..1.0  v 0.5..1.0
                //   a22  93.1 px wide, UV u 0.178..1.0  v 0.0..0.5   <- shipped
                //   a20  90.8 px wide, UV u 0.200..0.964 v 0.130..0.171 (thin strip)
                //   a23 122.0 px wide, UV u 0.0..0.178  v 0.0..0.5, 6 verts / 4 tris
                // a21 and a22 are COINCIDENT full-bar quads carrying complementary
                // half-UVs of the same 128x64 texture -- two alternate states of one
                // element, drawn one at a time, NOT two pieces of a composition.
                // a23 is a separate element sitting entirely to the RIGHT of the bar
                // and is not part of it at all. That is why the residual-A attempt
                // (linear-mapping all four across the bar rect) put the a23 end cap
                // over the right 57% and RAISED the per-bar imgdiff 58->79..94.
                // 93.1 projected vs 93 measured (0.1%) fixes a22 as the frame.
                // The remaining imgdiff residue is uniform render/alignment
                // difference between librw and the original RW, not a frame-UV
                // artefact (the earlier "dash phase" attribution was already
                // disproved by the region grid).
                std::uint32_t uvbar[4];
                { const float f[4] = {0.178f, 0.0f, 1.0f, 0.5f};
                  std::memcpy(uvbar, f, sizeof(uvbar)); }
                if (g_standings_ready)
                    HudIm2DQuad(kHandleStand0 + kStandBar, bx, by, bw, bh,
                                0xffffffffu, uvbar);   // orange frame, full width
                else
                    HudIm2DQuad(0, bx, by, bw, bh, kFbCol[i], uvf);
                // Cells shown = round(score/max * 12). The OrangeDisplay frame
                // is a FIXED 12-slot pattern and the dark fill scales CONTINUOUSLY
                // by score/max (FUN_0041c410 X-scale, now the ported
                // HudStandingsRowUpdate). So at max=8 the mapping is NOT
                // 1 cell/point (score 4 -> round(4/8*12) = 6 cells) -- the
                // discrete-looking 1:1 is a max=12 coincidence.
                //
                // max IS the points target and comes from the single
                // FUN_0040b890 evaluation above (kPointsTarget) rather than a
                // second copy of the rule test. That duplicate is what made the
                // ea64 arm look unmodelled in two places at once; U-9078 is
                // resolved (ea64 = Team Play) and it now feeds both consumers
                // from one place.
                const int maxpts = kPointsTarget;
                int score = s_hud_scores_set ? s_hud_scores[i] : g_track.score(i);
                if (score < 0) score = 0;
                if (score > maxpts) score = maxpts;
                int pts = static_cast<int>(static_cast<float>(score) /
                                           static_cast<float>(maxpts) * 12.0f
                                           + 0.5f);   // nearest of 12 frame cells
                if (pts > 12) pts = 12;
                const float cellX0 = (kBarX + 3.0f) * kUiS;
                const float cellPitch = 7.0f * kUiS;
                const float cellW = 6.0f * kUiS;
                const float cellY = (cy - 3.5f) * kUiS;
                const float cellH = 8.0f * kUiS;
                for (int p = 0; p < pts; ++p)
                    HudIm2DQuad(0, cellX0 + p * cellPitch, cellY, cellW, cellH,
                                0xff323232u, uvf);   // dark fill cell (1 = 1 pt)
                // ---- point circle for this round's delta --------------------
                // New{Zero,Plus1,Plus2,Minus1,Minus2} chosen by score_delta
                // (DAT_008a9520). Persistent on the standings screen — the
                // original draws the circle, not a timed +/- text flash.
                if (g_standings_ready) {
                    const int d = g_track.score_delta(i);
                    int circ = kStandZero;
                    if      (d >=  2) circ = kStandPlusTwo;
                    else if (d ==  1) circ = kStandPlusOne;
                    else if (d == -1) circ = kStandMinusOne;
                    else if (d <= -2) circ = kStandMinusTwo;
                    const float cs = 40.0f * kUiS;
                    HudIm2DQuad(kHandleStand0 + circ, kCircCx * kUiS - cs * 0.5f,
                                cy * kUiS - cs * 0.5f, cs, cs, 0xffffffffu, uvf);
                } else if (g_font.ready() && g_track.delta_timer(i) > 0.f &&
                           g_track.score_delta(i) != 0) {
                    wchar_t dd[8];
                    swprintf(dd, 8, L"%+d", g_track.score_delta(i));
                    DrawMashedString(dd, kCircCx * kUiS, cy * kUiS, 24.f * kUiS,
                                     g_track.score_delta(i) > 0
                                         ? 0xff80ff80u : 0xff8080ffu);
                }
                // ---- leader crown (Panel.piz::PANEL.TXD NewPanelCrown) ------
                // U-9071. POSITION and PULSE are now reversed (Finding 20);
                // the TRIGGER is not. Keep those three apart when reading this.
                //
                // Position (evidenced): the crown pair is atomics a06/a07 of
                // ENDPOINTPANEL.DFF -- coincident quads, two variants gated by
                // 0x800 / 0x400 in FUN_0041c410's enable word. Projected through
                // the standings camera (ortho, view window {0.6,0.45}, identity
                // frame, root scale _DAT_005cd118 = 1.125) they land at 640-space
                // x 240.2..277.7, 37.5 square, vertically centred on the row --
                // to the RIGHT of the point circle, NOT at the icon corner where
                // the previous placeholder drew it. The crown atomic's own frame
                // origin is at local x -0.325, exactly the quad centre, so the
                // scale below pulses it about its centre.
                //
                // Pulse (evidenced), FUN_0041c410 @0x0041c410:
                //   if (tick < 0) tick += 4294967296.0f;   // _DAT_005cc94c
                //   pulse = sinf(tick * 0.2f) * 0.15f + 1.0f;
                //          // _DAT_005cc9c0 / _DAT_005cc8f0 / _DAT_005cc320
                //   scale = (pulse, pulse, 1.0f)           // applied when 0x40 set
                // tick is DAT_0063d270, zeroed once by the table initialiser
                // FUN_0041cbc0 @0x0041cbc0 and incremented once per dispatch at
                // the end of FUN_0041cc50 @0x0041cc50 -- i.e. free-running over
                // standings frames, not reset per entry. s_crownTick mirrors that.
                //
                // TRIGGER, now reversed (was a guess: match-end + leader).
                // group+0x10c & 0x40 comes from DAT_0063cde8[car] != 0, filled by
                // FUN_0040b930 @0x0040b930:
                //     for (i = 0; i < 4; ++i)
                //         DAT_0063cde8[i] = (DAT_008a94e0[i] >= FUN_0040b8e0());
                // i.e. the crown is NOT "the leader" -- it is every car whose score
                // has REACHED THE WIN THRESHOLD. That is why no capture in
                // verify/race_hud shows a crown: orig_stand7.bmp's four scores are
                // 8/7/5/4 and the 4-player threshold is 10, so 0x40 is legitimately
                // clear on all four rows. The rule predicts the reference.
                static int s_crownTick = 0;
                if (i == 0) ++s_crownTick;      // once per standings frame
                // Verification-only poke, same pattern as MASHED_ROUND_COLOURS /
                // MASHED_ROUND_RULE: MASHED_CROWN_TEST=<car> forces the crown on
                // that row so the derived rect and the pulse can be measured off
                // the drawstream. The real gate needs a match end (first-to-N
                // rounds), which the round-end demo never reaches. Not set in
                // normal play; it does NOT relax the shipped gate.
                static int s_crownTest = -2;
                if (s_crownTest == -2) {
                    char ct[16] = {};
                    s_crownTest =
                        GetEnvironmentVariableA("MASHED_CROWN_TEST", ct, sizeof(ct)) > 0
                            ? std::atoi(ct) : -1;
                }
                const bool crown_on = (EffScore(i) >= kWinThreshold) ||
                                      (s_crownTest >= 0 && i == s_crownTest);
                if (g_standings_ready && crown_on) {
                    const float pulse =
                        std::sin(static_cast<float>(s_crownTick) * 0.2f) * 0.15f + 1.0f;
                    const float kCrownCx = 259.0f;   // (240.2 + 277.7) / 2
                    const float ch = 37.5f * pulse * kUiS;
                    HudIm2DQuad(kHandleStand0 + kStandCrown,
                                kCrownCx * kUiS - ch * 0.5f,
                                cy * kUiS - ch * 0.5f, ch, ch, 0xffffffffu, uvf);
                }
            }
            }  // if (standings)
            if (g_font.ready()) {
                const float cd = g_track.countdown();
                // [DEV-ONLY — INVENTED, no original counterpart] the pre-race
                // countdown digit and the end-of-match banner. Both draw while
                // DAT_0063ba8c would be 3 (driving), where the original's font
                // pipe is silent. Kept for development only; see s_dev_hud.
                if (s_dev_hud && cd > 0.f) {
                    const int n = static_cast<int>(cd) + 1;
                    wchar_t b[2] = {static_cast<wchar_t>(L'0' + (n > 3 ? 3 : n)), 0};
                    DrawMashedString(b, 400.f, 250.f, 120.f, 0xff80e0ffu);
                } else if (s_dev_hud && g_track.match_winner() >= 0) {
                    wchar_t b[24];
                    // [D-11052] EvaluateResult == -1 (ended with no winner —
                    // draw / player failed; FUN_00410510 LAB_00410801 path).
                    if (g_track.match_draw()) swprintf(b, 24, L"RACE OVER");
                    else swprintf(b, 24, L"CAR %d WINS", g_track.match_winner() + 1);
                    DrawMashedString(b, 400.f, 60.f, 48.f, 0xff80e0ffu);
                }
                // PORTED. Gated on the SAME `standings` bool as the chrome and
                // the rows above, not on round_winner alone: the original emits
                // exactly these three strings per frame for the whole standings
                // screen, so on the end-of-match/Results dwell they must appear
                // too. (Previously this was the third arm of an else-if chain
                // headed by the two invented lines above, which meant the
                // invented banner SUPPRESSED the ported text at match end.)
                if (standings) {
                    // PORTED standings text (replaces the invented centered
                    // all-caps banner). MEASURED from the original's standings
                    // screen via the text channel of re/frida/race_hud_burst.py
                    // (hook on the font-ctx thunk FUN_00556ca0, emitter
                    // 0x00427ed2) — see re/analysis/race_hud_capture_20260902.md.
                    //
                    // The original passes NORMALISED coords, and the captured
                    // fracs decode as:
                    //   x_px = frac_x * 640          (left origin)
                    //   y_px = (1 - frac_y) * 480    (BOTTOM origin)
                    // Cross-check against the reference shot
                    // verify/race_hud/orig_drive_late.bmp: "MASHED" frac_y
                    // 0.8758 -> 59.6px from the top (title sits at ~y=45-60),
                    // " Continue" frac_y 0.09 -> 436.8px (prompt at ~y=428).
                    // A top-origin reading would put "Continue" at y=54, i.e.
                    // stacked on the title, which the shot rules out.
                    //
                    // Sizes: the thunk receives p5 * 0.0708 (the 0.0708 em
                    // factor already present in DrawMashedString's top_y law),
                    // so the captured 0.0566 / 0.0425 are p5 = 0.80 / 0.60.
                    // Cell height is the captured frac of screen height.
                    //
                    // Strings are the original's VERBATIM code units, read from
                    // the captured str_raw hex rather than from a rendered
                    // decode. The prompt line's first code unit is 0x0081, NOT
                    // a space: the captured units are
                    //   81 20 43 6f 6e 74 69 6e 75 65  =  L"\x81 Continue"
                    // 0x81 is the remapped "Select" nav glyph (the 0x7f..0x8f
                    // control range documented at DrawMashedString's per-glyph
                    // colour switch), which is why the original shows a green
                    // circular-arrow prompt before the word. An earlier pass
                    // here mis-read 0x81 as a leading space and called it
                    // padding that "reserves room for the glyph"; the glyph is
                    // IN the string, and no separate draw exists for it — the
                    // text channel captures exactly 3 strings per frame.
                    //
                    // ctrl green 0xff10ec00 is the port's established prompt
                    // colour (exe_main.cpp:3816, 5139-5145); DrawMashedString
                    // applies it per-glyph to codepoints >= 0x7f only, so the
                    // word itself stays white.
                    struct StandLine {
                        const wchar_t* s; float fx, fy, fscale; std::uint32_t ctrl;
                    };
                    // Fracs verified scenario-invariant across track1/4cars and
                    // track3/2cars (identical bits in both captures). The
                    // prompt fy is 0.0933334082 (bits 0x3dbf2596) — an earlier
                    // pass baked 0.0900 by reading the ROUNDED preview output
                    // ("xy_f=(0.10,0.09)") instead of the raw float, which put
                    // the line ~2px low.
                    static const StandLine kStand[3] = {
                        {L"MASHED",            0.1f, 0.8758f,       0.0566f, 0u},
                        {L"Current Standings", 0.1f, 0.8433f,       0.0425f, 0u},
                        {L"\x81 Continue",     0.1f, 0.0933334082f, 0.0425f,
                                                                 0xff10ec00u},
                    };
                    for (const StandLine& L_ : kStand) {
                        const float x_px = L_.fx * static_cast<float>(kWidth);
                        const float y_px =
                            (1.0f - L_.fy) * static_cast<float>(kHeight);
                        const float h_px =
                            L_.fscale * static_cast<float>(kHeight);
                        // anchor_left: the original is left-aligned at frac_x
                        // (FUN_00427680 default align), not centered.
                        DrawMashedString(L_.s, x_px, y_px, h_px, 0xffffffffu,
                                         /*anchor_left=*/true,
                                         /*grad_bot_frac=*/1.0f,
                                         /*anchor_right=*/false,
                                         /*ctrl_glyph_argb=*/L_.ctrl);
                    }
                }
                // ---- [DEV-ONLY — INVENTED] driving readouts ------------------
                // Lap/position, the rule-10 checkpoint clock and the power-up
                // banner are all this port's own presentation. The original
                // draws NO 2D HUD while driving (Finding 3: state 3 emits one
                // fully transparent quad, font pipe silent), so there is no
                // original function to cite for any of them and nothing to
                // diff them against. They remain useful for driving the
                // standalone during development, hence MASHED_DEV_HUD=1.
                //
                // The rule-10 timer and the power-up NAME below are themselves
                // bound to real state ([D-11052] DAT_007f0fe4; the LUA-verified
                // type code via PickupField::RealTypeName) — it is only their
                // on-screen presentation that is invented. Do not read this
                // gate as a claim that the underlying values are unfaithful.
                if (s_dev_hud) {
                // Laps mode: player lap + race position (top-right).
                if (g_track.race_mode() == 1 && g_track.countdown() <= 0.f) {
                    wchar_t lp[32];
                    int lap = g_track.car_lap(0) + 1;
                    if (lap > g_track.lap_target()) lap = g_track.lap_target();
                    swprintf(lp, 32, L"LAP %d/%d   POS %d/4",
                             lap, g_track.lap_target(), g_track.car_position(0));
                    DrawMashedString(lp, 470.f, 24.f, 22.f, 0xffffffffu);
                }
                // [D-11052] rule-10 checkpoint countdown (DAT_007f0fe4 HUD).
                if (g_track.race_rule() == 10 && g_track.countdown() <= 0.f &&
                    g_track.match_winner() < 0) {
                    wchar_t tm[24];
                    const float t = g_track.rule_timer();
                    swprintf(tm, 24, L"TIME %.1f", t > 0.f ? t : 0.f);
                    DrawMashedString(tm, 400.f, 24.f, 26.f,
                                     t < 5.f ? 0xff6060ffu : 0xffffffffu);
                }
                // Power-up HUD: held kind + fire hint (bottom-left), then any
                // active effect badges above it.
                if (g_track.pickup_held() >= 0) {
                    wchar_t pw[64];
                    // Show the faithful MASHED power-up name (real type code from the
                    // POWERUPS_GOLD.LUA spawn); the effect itself is still the scaffold.
                    const char* nm = g_track.pickup_held_real_name();
                    swprintf(pw, 64, L"PWR: %hs  [SPACE]", nm);
                    DrawMashedString(pw, 20.f, 440.f, 22.f, 0xff80ffc0u);
                }
                if (g_track.boost_active())
                    DrawMashedString(L"BOOST", 20.f, 410.f, 22.f, 0xff60ff70u);
                if (g_track.shield_active())
                    DrawMashedString(L"SHIELD", 120.f, 410.f, 22.f, 0xffc0a0ffu);
                }  // if (s_dev_hud) — invented driving readouts
            }
        }
        // Post-race RESULTS overlay — RETIRED as the shipping path.
        //
        // This used to be a [SCAFFOLD] "RACE RESULTS" panel: a dark quad, an
        // invented title, four text rows and an "[ESC] Continue" prompt. It has
        // no original counterpart. The original has no separate post-race
        // results screen at all — the end-of-match screen IS the between-round
        // standings screen (DAT_0063ba8c in {5,6,7}), which this port already
        // reproduces verbatim in the block above (ported chrome + entry slide +
        // endpointpanel rows + the three measured text lines). The Results
        // GameMode now falls through to that block via the `|| results` term in
        // `standings`, so the faithful screen renders instead of this one.
        //
        // Retained ONLY under MASHED_DEV_HUD=1, next to the other invented
        // readouts, because its numeric rows (laps in laps-mode, points
        // otherwise) are a convenient text dump of the race outcome while
        // developing. It draws OVER the ported overlay when enabled.
        static const bool s_dev_results =
            (GetEnvironmentVariableA("MASHED_DEV_HUD", nullptr, 0) > 0);
        if (s_dev_results && results && g_font.ready() && g_bridge_installed) {
            std::uint32_t uvf[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};
            HudIm2DQuad(0, 90.f, 70.f, 460.f, 300.f, 0xe0100c0cu, uvf);  // dark panel
            DrawMashedString(L"RACE RESULTS", 400.f, 96.f, 42.f, 0xffffffffu);
            const bool laps = (g_track.race_mode() == 1);
            int order[4]; g_track.Standings(order, laps);   // progress order in laps mode
            for (int p = 0; p < 4; ++p) {
                const int carIdx = order[p];
                wchar_t row[48];
                if (laps)
                    swprintf(row, 48, L"%d.   CAR %d      %d laps",
                             p + 1, carIdx + 1, g_track.car_lap(carIdx));
                else
                    swprintf(row, 48, L"%d.   CAR %d      %d pts",
                             p + 1, carIdx + 1, g_track.score(carIdx));
                DrawMashedString(row, 200.f, 160.f + p * 46.f, 30.f,
                                 p == 0 ? 0xff80ff80u : 0xffffffffu);
            }
            DrawMashedString(L"[ESC] Continue", 250.f, 350.f, 22.f, 0xffb0b0b0u);
        }
        // In-race pause menu, race-drawn phases: mode 5 (DAT_0067eca4 1) draws 0x0043c5b0's black quad over the
        // race, mode 6 (DAT_0067eca4 5) the same quad while the race resumes. Replaces the 2026-09-06 stand-in
        // ("PAUSED / [ESC] Resume / [ENTER] Quit to Menu"), which drew no part of the original's screen.
        PauseDrawFade();
        g_device->EndScene();
        // [d1r2] MASHED_CAM_REPLAY_SHOTS=K1,K2,... (ascending): the backbuffer of the
        // first frame whose race camera consumed MASHED_CAM_REPLAY row >= K, as
        // <MASHED_VERIFY_OUT>/d1r2/stand_row_<K>.bmp. The frame's actual row is logged:
        // the original-side twin (camera_probe.py --shots) dumps the Present after
        // row K's director call, so the two show the same row's camera.
        {
            static std::vector<int> s_rs = [] {
                std::vector<int> v; char b[512] = {};
                if (GetEnvironmentVariableA("MASHED_CAM_REPLAY_SHOTS", b, sizeof(b)) > 0)
                    for (char* p = std::strtok(b, ","); p; p = std::strtok(nullptr, ","))
                        v.push_back(std::atoi(p));
                return v; }();
            static std::size_t s_ri = 0;
            const int row = g_track.cam_replay_row();
            if (s_ri < s_rs.size() && row >= s_rs[s_ri]) {
                char pth[160];
                std::snprintf(pth, sizeof(pth), "%s", VOut2("d1r2/stand_row_%05d.bmp", s_rs[s_ri]));
                const bool ok = DumpBackbufferBMP(pth);
                if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                    std::fprintf(lf, "[d1r2] replay shot K=%d actual_row=%d ok=%d %s\n",
                                 s_rs[s_ri], row, (int)ok, pth);
                    std::fclose(lf);
                }
                if (mashed_re::DrawRec::Enabled()) {
                    char dp[160];
                    std::snprintf(dp, sizeof(dp), "%s",
                                  VOut2("d1r2/stand_row_%05d.draws.json", s_rs[s_ri]));
                    mashed_re::DrawRec::Write(dp, s_rs[s_ri], row);
                }
                while (s_ri < s_rs.size() && row >= s_rs[s_ri]) ++s_ri;
            }
        }
        const bool car = g_track.car_ready();
        static bool s_shot[3] = {};
        if (!s_shot[0] && t >= 0.8f) {
            s_shot[0] = true;
            DumpBackbufferBMP(car ? VOut("r5/car_1_spawn.bmp")
                                  : VOut("r4/arctic_fly_1.bmp"));
        }
        if (!s_shot[1] && t >= 2.2f) {
            s_shot[1] = true;
            DumpBackbufferBMP(car ? VOut("r5/car_2_drive.bmp")
                                  : VOut("r4/arctic_fly_2.bmp"));
        }
        if (!s_shot[2] && t >= 3.6f) {
            s_shot[2] = true;
            DumpBackbufferBMP(car ? VOut("r5/car_3_weave.bmp")
                                  : VOut("r4/arctic_fly_3.bmp"));
        }
        // WS-E s3: two later frames (car at speed) so a ~22s run captures the
        // ground chase + tamed dust once the car is actually moving down-track.
        static bool s_shot_late[2] = {};
        if (car && !s_shot_late[0] && t >= 9.0f) {
            s_shot_late[0] = true;
            DumpBackbufferBMP(VOut("r5/car_4_chase.bmp"));
        }
        if (car && !s_shot_late[1] && t >= 16.0f) {
            s_shot_late[1] = true;
            DumpBackbufferBMP(VOut("r5/car_5_chase.bmp"));
        }
        // R6 round telemetry/captures: each elimination + the winner + 2
        // periodic frames of the shared camera.
        if (g_track.round_mode_) {
            // match-aware captures: per round, grab the GO frame and the
            // round-result frame; grab the match-result once.
            static int  s_cap_round = 0;     // round we've GO-captured
            static int  s_res_round = 0;     // round we've result-captured
            static bool s_match_cap = false;
            const int rn = g_track.round_no();
            if (g_track.countdown() <= 0.f && s_cap_round != rn) {
                s_cap_round = rn;
                char pth[64];
                std::snprintf(pth, sizeof(pth), "%s", VOut2("r6/round%d_go.bmp", rn));
                DumpBackbufferBMP(pth);
            }
            if (g_track.round_winner() >= 0 && s_res_round != rn) {
                s_res_round = rn;
                char pth[64];
                std::snprintf(pth, sizeof(pth), "%s", VOut2("r6/round%d_result.bmp", rn));
                DumpBackbufferBMP(pth);
                std::FILE* lf = std::fopen(kLogPath, "a");
                if (lf) {
                    std::fprintf(lf, "R6 round %d OVER t=%.1fs winner=car%d "
                                     "(wins now:", rn, t, g_track.round_winner());
                    for (int i = 0; i < 4; ++i)
                        std::fprintf(lf, " c%d=%d", i, g_track.score(i));
                    std::fprintf(lf, ")\n");
                    std::fclose(lf);
                }
            }
            if (!s_match_cap && g_track.match_winner() >= 0) {
                s_match_cap = true;
                DumpBackbufferBMP(VOut("r6/match_result.bmp"));
                std::FILE* lf = std::fopen(kLogPath, "a");
                if (lf) {
                    std::fprintf(lf, "R6 MATCH OVER t=%.1fs winner=car%d "
                                     "(score>11 rule, 0x00410510)\n", t,
                                 g_track.match_winner());
                    std::fclose(lf);
                }
            }
        }
        if (car && s_frame == 340) {
            float cp[3]; g_track.car_pos(cp);
            std::FILE* lf = std::fopen(kLogPath, "a");
            if (lf) {
                std::fprintf(lf, "R5 drive t=%.1fs pos=(%.2f, %.2f, %.2f) "
                                 "speed=%.2f\n", t, cp[0], cp[1], cp[2],
                             g_track.car_speed());
                std::fclose(lf);
            }
        }
        LARGE_INTEGER pA, pB; if (s_fprof) QueryPerformanceCounter(&pA);
        g_device->Present(nullptr, nullptr, nullptr, nullptr);
        if (s_fprof) {
            QueryPerformanceCounter(&pB); msPresent = QpcMs(pA, pB);
            LARGE_INTEGER tF1; QueryPerformanceCounter(&tF1);
            const double frameMs = QpcMs(tF0, tF1);
            static std::FILE* s_ff = nullptr; static bool s_op = false;
            if (!s_op) { s_ff = std::fopen("frame_prof.log", "w");
                if (s_ff) std::fprintf(s_ff, "frame,frame_ms,upd_ms,render_ms,present_ms\n");
                s_op = true; }
            static int s_fn = 0;
            if (s_ff && s_fn < 6000) {
                std::fprintf(s_ff, "%d,%.3f,%.3f,%.3f,%.3f\n",
                             s_fn, frameMs, msUpd, msRender, msPresent);
                std::fflush(s_ff);
            }
            ++s_fn;
        }
        return true;
    }

    // Parity harness: frontend frame delimiter for MASHED_DBG_DRAWSTREAM
    // (same frame numbering as the BBDUMP counter below — both tick once per
    // frontend frame).
    mashed_re::D3d9Render::DrawStreamDump_OnFrameBegin();

    // Debug: MASHED_DBG_BBDUMP=1 dumps the backbuffer at frame ~200 to
    // verify/dbg_backbuffer.bmp - discriminates draw-side vs present-side
    // failures (window shows white while the bridge logs sane draws).
    {
        static int s_bb = -1;
        if (s_bb == -1) {
            char bbv[16] = {};
            if (GetEnvironmentVariableA("MASHED_DBG_BBDUMP", bbv, sizeof(bbv)) == 0) {
                s_bb = 0;
            } else {
                // "1" (or non-numeric) = legacy frame 200; N>1 = dump at frame N
                // (e.g. 700 to capture the title screen past the 8s splash).
                const int v = std::atoi(bbv);
                s_bb = (v > 1) ? v : 200;
            }
        }
        if (s_bb > 0 && --s_bb == 1) {
            // MASHED_DBG_BBDUMP_OUT overrides the shared default path so
            // concurrent sessions don't clobber each other's dump.
            char bbp[260] = {};
            DumpBackbufferBMP(
                GetEnvironmentVariableA("MASHED_DBG_BBDUMP_OUT", bbp,
                                        sizeof(bbp)) > 0
                    ? bbp : VOut("dbg_backbuffer.bmp"));
        }
    }
    // On-demand capture for the dual-nav parity harness: env MASHED_DBG_BBDUMP_REQ
    // names a request file; when it exists, its first line is the target .bmp path
    // — dump there (the just-Presented prior frame = the settled screen) and
    // delete the request. Mirrors the d3d9-shim MASHED_ORIG_BBDUMP_REQ so the
    // harness drives + captures BOTH the original and the RE identically.
    {
        static char s_reqpath[260]; static int s_reqarmed = -1;
        if (s_reqarmed == -1)
            s_reqarmed = (GetEnvironmentVariableA("MASHED_DBG_BBDUMP_REQ",
                          s_reqpath, sizeof(s_reqpath)) > 0) ? 1 : 0;
        if (s_reqarmed == 1 &&
            GetFileAttributesA(s_reqpath) != INVALID_FILE_ATTRIBUTES) {
            char tgt[260] = {};
            if (std::FILE* rf = std::fopen(s_reqpath, "rb")) {
                if (!std::fgets(tgt, sizeof(tgt), rf)) tgt[0] = 0;
                std::fclose(rf);
            }
            for (char* c = tgt; *c; ++c) if (*c=='\r'||*c=='\n') { *c=0; break; }
            DeleteFileA(s_reqpath);
            if (tgt[0]) DumpBackbufferBMP(tgt);
        }
    }
    // Parity mode renders the deterministic chrome/content layer on a flat
    // black field: the frontend's video backdrop (frontend.mpg), the animated
    // preview crossfade, and the arc-wash/checker "race flag" are all
    // frame-phase non-deterministic, so a pixel diff against the original is
    // dominated by them. The original-side harness NOPs the same three draw
    // functions (FUN_00473c20/FUN_00474890/FUN_00473ee0) so BOTH sides expose
    // only the static chrome + content for an apples-to-apples per-screen diff.
    g_device->Clear(0, nullptr, D3DCLEAR_TARGET,
                    g_parity ? g_parity_bg : kClearColor, 1.0f, 0);
    g_device->BeginScene();

    // F1 (frontend-faithful): the original's menu backdrop is VIDEO —
    // toastart/pc/movies/frontend.mpg played via DirectShow (the original's
    // own mechanism; ledger F1). When the graph runs, the current video
    // frame draws fullscreen; the B19a static PNG stays as the fallback.
    std::uint32_t uv_full[4] = { 0u, 0u, 0x3f800000u, 0x3f800000u };
    if (g_parity) {
        // chrome-on-black: skip the non-deterministic video/PNG backdrop entirely
    } else if (g_menu_video.ready()) {
        g_menu_video.Update();
        // PORT-TOP-KNOBON-CAPFLAKE probe: which frontend.mpg frame the
        // deterministic freeze took (log only, once).
        static bool s_det_logged = false;
        if (!s_det_logged && g_menu_video.det_uploaded()) {
            s_det_logged = true;
            if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                std::fprintf(lf, "F1 frontend.mpg det freeze: %s pos=%lld hash=%08x\n",
                             g_menu_video.det_pinned() ? "pinned" : "live",
                             g_menu_video.det_pos(), g_menu_video.det_hash());
                std::fclose(lf);
            }
        }
        struct VRHW { float x, y, z, rhw; float u, v; };
        // Ground truth (log/menu_draw_dump.json draw 0): the original submits
        // the video as a 512x512 quad at the origin, 1:1 texel-to-virtual-px
        // (bottom 32 virtual px clip off the 480 backbuffer) — NOT stretched
        // to the full screen. Scaled 1.25x -> 640x640 on our 800x600 target.
        const float vw = 512.f * kVScale, vh = 512.f * kVScale;
        const VRHW q[4] = {
            {-0.5f,      -0.5f,      0.f, 1.f, 0.f, 0.f},
            {vw - 0.5f,  -0.5f,      0.f, 1.f, 1.f, 0.f},
            {-0.5f,      vh - 0.5f,  0.f, 1.f, 0.f, 1.f},
            {vw - 0.5f,  vh - 0.5f,  0.f, 1.f, 1.f, 1.f},
        };
        g_device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
        g_device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        g_device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        g_device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        g_device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        g_device->SetTexture(0, g_menu_video.texture());
        g_device->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);
        g_device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(VRHW));
        g_device->SetTexture(0, nullptr);
        g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        // Parity harness: this is the ONE frontend draw that bypasses the
        // bridge chokepoint (native DrawPrimitiveUP). Mirror it into the
        // draw stream as an Im2D-layout blob so the original's video quad
        // (its dump draw 0) has a counterpart instead of a phantom MISSING.
        {
            struct ImV { float x, y, z, w; std::uint32_t c; float u, v; };
            const ImV iv[4] = {
                {q[0].x, q[0].y, 0.f, 1.f, 0xffffffffu, q[0].u, q[0].v},
                {q[1].x, q[1].y, 0.f, 1.f, 0xffffffffu, q[1].u, q[1].v},
                {q[2].x, q[2].y, 0.f, 1.f, 0xffffffffu, q[2].u, q[2].v},
                {q[3].x, q[3].y, 0.f, 1.f, 0xffffffffu, q[3].u, q[3].v},
            };
            mashed_re::D3d9Render::DrawStreamDump_OnDraw(
                iv, 4, /*tex*/ -1, /*alpha*/ false, 5, 6, nullptr);
        }
    } else if (g_bridge_installed && g_menu_bg_ready) {
        HudIm2DQuad(kHandleMenuBg, 0.f, 0.f, 640.f, 480.f, 0xffffffffu, uv_full);
    }

    // ShellB runs the preview crossfade on EVERY frontend frame including
    // the title (titleframe dump 2026-06-12 contains the FUN_00474890 pair) -
    // no phase gate.
    if (!g_parity && g_bridge_installed && g_previews_ready && g_frontend_phase >= 1 &&
        GetEnvironmentVariableA("MASHED_DBG_NO_PREVIEWS", nullptr, 0) == 0) {
        static const int kCycle[16] = {0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3};
        const unsigned phase = (g_chrome_frame++) & 0x1ffu;
        if (phase == 0x1e0u) g_chrome_spriteA += 2;
        else if (phase == 0x0e0u) g_chrome_spriteB += 2;
        if ((g_chrome_spriteB & 1) == 0) g_chrome_spriteB += 1;
        int a6, a7;
        if (phase < 0x0e0u) { a7 = 0; a6 = 0xff; }
        else if (phase < 0x100u) {
            const int t = static_cast<int>(phase) - 0xe0;
            if (0xf < t) { a6 = (0x1f - t) * 0x10; a7 = 0xff; }
            else         { a7 = t * 0x10;          a6 = 0xff; }
        } else if (phase < 0x1e0u) { a6 = 0; a7 = 0xff; }
        else {
            const int t = static_cast<int>(phase) - 0x1e0;
            if (t < 0x10) { a6 = t * 0x10;          a7 = 0xff; }
            else          { a7 = (0x1f - t) * 0x10; a6 = 0xff; }
        }
        // FUN_00474890 draw form (pool0 decomp 2026-06-12): each preview layer
        // is TWO half-width quads — left half with corners 0/2 (TL/BL) faded
        // to alpha 0 (grad_flag path) so the layer fades IN over the video,
        // right half solid; w is halved inside (_DAT_005cc32c = 0.5). The
        // original pans the texture via the mode-1..5 UV switch over a
        // 6-sub-image layout — the standalone's per-track preview textures
        // draw full-UV for now [residual: UV-pan modes need the original's
        // preview atlas layout].
        const float pvx = 288.f * kVScale, pvy = 64.f * kVScale;
        const float pvh = 352.f * kVScale;
        const float pvw2 = 176.f * kVScale;            // 352 * 0.5 per quad
        auto draw_preview = [&](int handle, int alpha) {
            const std::uint32_t c =
                (static_cast<std::uint32_t>(alpha) << 24) | 0xffffffu;
            const std::uint32_t c0 = c & 0x00ffffffu;
            std::uint32_t uvL[4] = { 0u, 0u, 0x3f000000u, 0x3f800000u };
            std::uint32_t uvR[4] = { 0x3f000000u, 0u, 0x3f800000u, 0x3f800000u };
            HudIm2DQuadCorners(handle, pvx, pvy, pvw2, pvh, c0, c, c0, c, uvL);
            HudIm2DQuad(handle, pvx + pvw2, pvy, pvw2, pvh, c, uvR);
        };
        if (a6 != 0)
            draw_preview(kHandlePreview0 + kCycle[g_chrome_spriteA & 0xf] * 2, a6);
        if (a7 != 0)
            draw_preview(kHandlePreview0 + kCycle[g_chrome_spriteB & 0xf] * 2, a7);
    }

    // (2026-06-12 Wave-1 correction, ShellB decomp: the "white wash" quads at
    // 288/464 ARE the track-preview crossfade layer — FUN_0042e590 ->
    // FUN_00474890 two-quad pairs — drawn below by the preview block; and the
    // band-edge black fades at 384..512 are FUN_00473ee0's own first two band
    // quads (x = slide-128), drawn by the LogoOverlayDraw port. The static
    // duplicates that briefly lived here are REMOVED.)

    if constexpr (kTitleMode) {
        // B6: title-screen MVP — single centered 'main' texture quad. Suppressed
        // once the real menu background is loaded (B19a).
        if (g_atlas_slot_count > 0 && !g_menu_bg_ready) {
            // B13: render whichever slot the user has cycled to. Clamp under
            // a wraparound from input handling (defensive — should never trip
            // if PgUp/PgDn modulo math is correct).
            const std::uint32_t slot =
                (g_titlePickedSlot < g_atlas_slot_count)
                    ? g_titlePickedSlot
                    : 0u;
            g_quad_renderer.RenderAt(slot, kTitleQuadCenterX, kTitleQuadCenterY,
                                     kTitleQuadSize, kTitleQuadSize);
        }
    } else {
        // B5 diagnostic atlas mode (4x2 grid of all uploaded textures).
        for (std::uint32_t slot = 0; slot < g_atlas_slot_count; ++slot) {
            const std::uint32_t col = slot % kAtlasCols;
            const std::uint32_t row = slot / kAtlasCols;
            const float cx = kAtlasOriginX + static_cast<float>(col) * kAtlasCellPitchX;
            const float cy = kAtlasOriginY + static_cast<float>(row) * kAtlasCellPitchY;
            g_quad_renderer.RenderAt(slot, cx, cy,
                                     kAtlasContentSize, kAtlasContentSize);
        }
    }
    // Chrome layer — FUN_00473ee0 (arc-wash + animated checker "race flag" grid
    // + band-edge fades). Drawn HERE — after previews, BEFORE the solid bands +
    // logo + press-button — so the animated flags render BEHIND the bars and the
    // wash does not veil the logo/press-button (#6/#7). slide_f settled = 512.
    if (!g_parity && g_bridge_installed && g_frontend_phase >= 1 &&
        GetEnvironmentVariableA("MASHED_DBG_NO_ARC", nullptr, 0) == 0) {
        using namespace mashed_re::Frontend;
        // FUN_0042e5b0 0x0042e80f..0x0042e865: f = float(slide) + 512.0, read
        // before the step; slide -= 0x10; < 0 -> 0; > 0x200 -> 0x200.
        const float pre = static_cast<float>(g_chrome_slide);
        g_chrome_slide -= 0x10;
        if (g_chrome_slide < 0) g_chrome_slide = 0;
        else if (g_chrome_slide > 0x200) g_chrome_slide = 0x200;
        const float wave_t = FrontendWaveT();
        // Pass the ACTUAL backbuffer dims (LogoOverlayDraw scales every coord by
        // screen_w/640, screen_h/480). After the 640x480 switch the old hardcoded
        // 800x600 scaled the race-flag bands 1.25x: the top band (0..64) spilled
        // past the 64px black bar (->0..80) and the bottom band (416..480) ran
        // off the 480 buffer (->520..600 = invisible). User #5, 2026-06-13.
        LogoOverlayDraw(pre + 512.0f, wave_t, (float)kWidth, (float)kHeight);
    }

    // B16: render MASHED's menu chrome (two dark bands + two white divider
    // lines) through the B15 bridge. Skipped during the phase-0 legal splash.
    if (g_bridge_installed && g_frontend_phase >= 1) {
        // B16 ShellA-bytes path RETIRED 2026-06-12: the dump-verbatim rebuild
        // below (log/menu_draw_dump.json draws 77-80) is bit-derived from the
        // original's vertex stream and renders identically on EVERY boot,
        // while the ShellA-bytes call depended on the cold-start granule
        // lottery (chrome=YES only some boots). One deterministic path wins.
        // (A white-window incident first blamed on ShellA turned out to be a
        // Present/monitor-level environment issue — backbuffer dumps proved
        // the draws correct. Verification now uses MASHED_DBG_BBDUMP.)
        if (false && g_b16_chrome_ready) {
            MenuChromeShellA();
        } else {
            // Reliable path: the SAME chrome layout read from MenuChromeShellA's
            // decomp (640x480 virtual, scaled 1.25x -> 800x600) issued via the
            // self-contained bridge draws. Geometry/colors now VERBATIM from
            // log/menu_draw_dump.json draws 77-80: bands are vertical alpha
            // gradients (ff000000 outer edge -> a0000000 inner edge), divider
            // lines are 1 virtual px at y=64/416.
            std::uint32_t uv[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};
            HudIm2DQuadCorners(0, 0.f, 0.f, (float)kWidth, 64.f * kVScale,
                               0xff000000u, 0xff000000u, 0xa0000000u, 0xa0000000u,
                               uv);                                  // top band
            HudIm2DQuadCorners(0, 0.f, 416.f * kVScale, (float)kWidth, 64.f * kVScale,
                               0xa0000000u, 0xa0000000u, 0xff000000u, 0xff000000u,
                               uv);                                  // bottom band
            HudIm2DQuad(0, 0.f, 416.f * kVScale, (float)kWidth, kVScale, 0xffffffffu, uv); // bottom line
            HudIm2DQuad(0, 0.f,  64.f * kVScale, (float)kWidth, kVScale, 0xffffffffu, uv); // top line
        }
    }

    // B19a: real MASHED logo (Font36.piz/MASHEDLOGO.PNG) over the chrome — fit
    // into a 560x360 box preserving aspect, top-centered below the top band.
    // F6: the big centered wavy logo is the TITLE-phase composition; menu
    // screens draw items without it (their small header chrome is the F2 pass).
    // --- #2 boot legal/copyright splash (phase 0). VERBATIM layout from
    // FUN_004288a0 (pool0 decomp 2026-06-12): MashedNEWLogo centered at
    // virtual (320,100,256x128), then the Empire/Supersonic copyright lines
    // (USA.DAT ids 0x1e5..0x1eb, scale 0.6, centered) at y=180/200/220/240/
    // 260/280, plus "Loading" (id 0x222) at (580,140). Shown ~8s
    // (24000000 / 3MHz timer) or until a key (handled in UpdateMenuSelection).
    // phase 0 = boot legal/copyright splash (logo + copyright + "Loading" +
    // spinning disc) on black. Duration: stays until assets are loaded AND a
    // minimum dwell, then auto-advances to the title (round-3: "time in this
    // screen depends on how long it takes to load"). (The press-button ->
    // menu transition is now a small Loading MODAL, not this full screen.)
    if (g_frontend_phase == 0 && g_bridge_installed) {
        if (g_splash_start_ms == 0) g_splash_start_ms = DetTicks();
        const DWORD elapsed = DetTicks() - g_splash_start_ms;
        // Advance once the frontend assets are ready (g_assets_loaded) past a
        // ~1.5s minimum dwell, or an 8s hard cap, or any key.
        if ((g_assets_loaded && elapsed > 1500u) || elapsed > 8000u)
            g_frontend_phase = 1;
        // #2/#3: the original's boot LOADING/splash screen is on a BLACK
        // background; logo + copyright + "Loading" read on black.
        // CORRECTION (round-2): there IS a spinning disc — the "loadicon"
        // texture in MASHED.exe's embedded RWTEXDICTIONARY/404 resource (not a
        // .piz, which is why the earlier archive search missed it). Drawn below.
        HudIm2DQuad(0, 0.f, 0.f, 640.f, 480.f, 0xff000000u, uv_full);
        if (g_menu_logo_ready) {
            const float lw = 256.f * kVScale, lh = 128.f * kVScale;
            HudIm2DQuad(kHandleMenuLogo, (320.f - 128.f) * kVScale, (100.f - 64.f) * kVScale,
                        lw, lh, 0xffffffffu, uv_full);
        }
        if (g_font.ready()) {
            const float th = 0.6f * 0.0708f * 480.f * kVScale;  // scale-0.6 cell
            const float S = kVScale;
            auto centerline = [&](int id, float y) {
                wchar_t t[128];
                if (GetMenuMessage(id, t, 128) > 0)
                    DrawMashedString(t, 320.f * S, y * S, th, 0xffffffffu, false);
            };
            // VERBATIM FUN_004288a0 layout (round-3 "Empire, the [E] logo...
            // breaks line"): 0x1e5 centered at y=180; then 0x1e6 + the bigE
            // 24x24 icon (y=188) + 0x1e7 on ONE line at y=200, the group
            // centered (start = 320 - (w(1e6)+w(1e7)+28)/2); 0x1e8..0x1eb
            // stacked at y=220/240/260/280.
            centerline(0x1e5, 180.f);
            {
                wchar_t a[96], b[96];
                const bool ha = GetMenuMessage(0x1e6, a, 96) > 0;
                const bool hb = GetMenuMessage(0x1e7, b, 96) > 0;
                if (ha && hb) {
                    const float wa = MeasureMashedString(a, th);
                    const float wb = MeasureMashedString(b, th);
                    const float iconw = 28.f * S;           // _DAT_005cd660 gap
                    float penx = 320.f * S - (wa + wb + iconw) * 0.5f;
                    DrawMashedString(a, penx, 200.f * S, th, 0xffffffffu, true);
                    penx += wa;
                    if (g_bige_ready)
                        HudIm2DQuad(kHandleBigE, penx, 188.f * S,
                                    24.f * S, 24.f * S, 0xffffffffu, uv_full);
                    DrawMashedString(b, penx + iconw, 200.f * S, th, 0xffffffffu, true);
                }
            }
            centerline(0x1e8, 220.f);
            centerline(0x1e9, 240.f);
            centerline(0x1ea, 260.f);
            centerline(0x1eb, 280.f);
            wchar_t lt[32];
            if (GetMenuMessage(0x222, lt, 32) > 0)
                DrawMashedString(lt, 580.f * S, 140.f * S,
                                 0.9f * 0.0708f * 480.f * S, 0xffffffffu, false);
        }
        // Spinning disc (round-2 #1) — verbatim FUN_00428450 coin-flip. center
        // pinned at virtual x=544, top y=40, width 80*sin, height 80; UVs use
        // the texture's left half (front) when sin>=0, the right half mirrored
        // (back) when sin<0; phase += 0.1/frame (_DAT_005cc56c).
        if (g_loadicon_ready) {
            static float s_disc_phase = 0.0f;
            const float s = std::sin(s_disc_phase);
            s_disc_phase += 0.1f;
            const float aw = std::fabs(s) * 80.0f;        // |width|
            if (aw > 0.5f) {
                const float lx = (544.0f - aw * 0.5f) * kVScale;
                const float ly = 40.0f * kVScale;
                const float lw = aw * kVScale, lh = 80.0f * kVScale;
                std::uint32_t uvF[4] = { 0x00000000u, 0u, 0x3f000000u, 0x3f800000u }; // u[0,0.5]
                // Back face (sin < 0): 0x00428450 passes uv {1.0, 0, 0.5, 1} WITH a negative
                // width (r.w = s*80*w), and 0x00450b10 puts u0 at x and u1 at x + w, so the
                // right edge gets u=1.0 and the left edge u=0.5: the right half, NOT mirrored
                // (original capture: the MASHED logo reads left to right). This port draws a
                // positive width from the left edge, so it needs u[0.5,1] left to right.
                // FIX 2026-11-22: it used {1.0, .., 0.5} here and drew the logo mirrored.
                std::uint32_t uvB[4] = { 0x3f000000u, 0u, 0x3f800000u, 0x3f800000u }; // u[0.5,1]
                // The LoadIcon texture (res-404) is an 8bpp PALETTED full-colour
                // image: a rainbow CD (left half, front) and the MASHED logo in a
                // ring (right half, back). LoadLoadIconResource expands the RGBA
                // palette (fixed 2026-11-22: it used to force RGB to white, which
                // drew a flat white silhouette). FUN_00428450 draws it with a
                // white modulate (col = 0xff x4), so colours pass through as is.
                const std::uint32_t discMod = 0xffffffffu;  // flat white = silver disc
                HudIm2DQuad(kHandleLoadIcon, lx, ly, lw, lh, discMod,
                            s >= 0.0f ? uvF : uvB);
            }
        }
    }

    if (g_frontend_phase == 1 &&
        g_bridge_installed && g_menu_logo_ready && g_menu_logo_w > 0 && g_menu_logo_h > 0) {
        // (The MASHED logo quad itself is drawn AFTER the menu draw loop below
        // — parity adjudication 2026-06-12: the original's scr1 burst shows the
        // FUN_00428760 sprite-pipe logo as the LAST draw of the frame, on top
        // of the menu plates, and present on MENU screens too, not just the
        // title. The old phase==1-only draw here made it MISSING from settled
        // scr1 streams.)

        // Item 3 (user review): pulsing "Press button to start" — VERBATIM port
        // of FUN_00402fb0 (pool0 decomp 2026-06-12). alpha = 0x80 - (int)(sin
        // (phase) * -127.0) = 128 + 127*sin(phase); phase += 0.1/frame
        // (_DAT_005cc56c). Two centered draws (flag 2): black shadow at
        // (320,380) then white main at (316,376), scale 1.2 (string id 0x2a4).
        if (g_font.ready()) {
            static float s_pb_phase = 0.0f;
            const float a = 128.0f + 127.0f * std::sin(s_pb_phase);
            s_pb_phase += 0.1f;
            const std::uint32_t alpha =
                static_cast<std::uint32_t>(a < 0 ? 0 : (a > 255 ? 255 : a)) << 24;
            wchar_t pb[48];
            if (GetMenuMessage(0x2a4, pb, 48) > 0) {
                const float th = 1.2f * 0.0708f * 480.f * kVScale;  // scale 1.2 cell
                DrawMashedString(pb, 320.f * kVScale, 380.f * kVScale, th,
                                 alpha /*black shadow*/, false);
                DrawMashedString(pb, 316.f * kVScale, 376.f * kVScale, th,
                                 alpha | 0xffffffu /*white*/, false);
            }
        }
    }

    // (#6/#7: the FUN_00473ee0 arc-wash + animated checker "race flag" layer is
    // now drawn EARLIER — right after the previews and BEFORE the bands/logo —
    // so the race flags sit BEHIND the bars and the wash no longer veils the
    // logo/press-button. See the LogoOverlayDraw call above the chrome bands.)

    // State-machine-driven menu draw — faithful port of FUN_0043c5b0's per-frame
    // draw loop. The nav stack (Frontend/MenuNavSM, port of FUN_0043d2a0 + the
    // kv-iterator FUN_0042ad90) has populated g_records from the REAL per-screen
    // descriptor table, with each record carrying its EXACT stored x/y/scale/color
    // fields (the 52-byte 0x898ac0 record layout). Here we reproduce the draw loop:
    //   - for each record, resolve its primary string id (MenuStringTable/
    //     GetMenuMessage = FUN_00427780/FUN_004277a0) and DrawMashedString at the
    //     record's stored x/y/scale/color (mirrors FUN_00428140(id,x,y,argb,scale)),
    //     with the +3.0f drop-shadow pass in opaque black (LAB_0043d185 of the
    //     original: shadow at +_DAT_005cc31c then base color);
    //   - draw the SELECTED item's highlight BACKGROUND quad (untextured solid +
    //     gradient overlay = FUN_00472c60 / FUN_00473540 in the -0xfc0000 branch);
    //   - draw the 0x224 special item's triangle border (FUN_00472dc0) — colored,
    //     centered.
    // Coords are MASHED's 640x480 virtual space, scaled by kVScale to the
    // backbuffer -- which is 1.0 at the 640x480 default, NOT the 1.25x/800x600
    // this comment claimed until 2026-08-27 (exe_main.cpp:344-346)
    // (the standalone-safe analogue of FUN_00427680/ChromeBaseDraw's
    // screen-dimension scaling, whose RVA getters/scale globals are zeroed by the
    // image-pad and so cannot be called here — HudIm2DQuad takes absolute px).
    // F2: track-preview crossfade — verbatim phase math from the verified
    // MenuChromeShellB reimpl (0x0042e5b0): 512-frame cycle, A/B alpha ramps,
    // slot cycle 0..5 over the preview pairs, 352x352 at (288,64) virtual.
    // F2: the menu-screen chrome decal — FUN_0043c5b0 phase>=2 draws string
    // id 0x41 twice via FUN_00427e00 (shadow at 600,52 then white at 596,48,
    // scale 0.8; suppressed when FUN_0042b930()==0x21). Evidence:
    // FUN_0043c5b0_chrome.asm 0x0043c695..0x0043c6f3.
    if (g_bridge_installed && (g_frontend_phase == 2 || g_frontend_phase == 3) &&
        g_font.ready() &&
        mashed_re::Frontend::Nav_ScreenId() != 0x21) {
        wchar_t cs[64];
        if (GetMenuMessage(0x41, cs, 64) > 0) {
            // Scale 0.8, cell = 0.8 x 0.0708 x 480 virtual (the text law);
            // anchors are the ORIGINAL's cited y values (shadow 600,52 /
            // main 596,48 — FUN_0043c5b0_chrome.asm) now that DrawMashedString
            // applies the FUN_00427680 anchor law itself.
            // RIGHT-aligned at x=600/596 (FUN_00427e00 align arg 1; clean
            // baseline: ink right edge ~591 @640 — round-2 feedback "should
            // be a little more to the left" = the centered draw spilled
            // right of 600).
            const float csc = 0.8f * 0.0708f * 480.f * kVScale;
            DrawMashedString(cs, 600.f * kVScale, 52.f * kVScale,
                             csc, 0xff000000u, false, 1.0f, true);
            DrawMashedString(cs, 596.f * kVScale, 48.f * kVScale,
                             csc, 0xffffffffu, false, 1.0f, true);
        }
    }

    // In 0x0043c5b0 FUN_0042aae0 (the black fade quad) after the chrome and before the records; the records only while
    // DAT_0067eca4 < 4 (in-race pause menu fades).
    PauseDrawFade();
    if (g_bridge_installed && (g_frontend_phase == 2 || g_frontend_phase == 3) &&   // F6 phase gate (not 4=loading)
        !PauseHidesRecords()) {
        using namespace mashed_re::Frontend;
        const MenuRecord* recs = Nav_Records();
        const int         nrec = Nav_RecordCount();
        const int         cur  = Nav_Cursor();
        const int         depth = Nav_Depth();

        // DEBUG (MASHED_DBG_MENU): one-shot dump of every record so the title/
        // back/prompt layout is verifiable offline.
        {
            static bool s_dumped = false;
            if (!s_dumped && GetEnvironmentVariableA("MASHED_DBG_MENU", nullptr, 0)) {
                s_dumped = true;
                if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                    std::fprintf(lf, "\n[DBG records] screen=%d depth=%d nrec=%d cur=%d\n",
                                 Nav_ScreenId(), depth, nrec, cur);
                    for (int i = 0; i < nrec; ++i) {
                        const MenuRecord& d = recs[i];
                        wchar_t mm[128]; mm[0]=0;
                        const int mn = (d.prim_id >= 0) ? GetMenuMessage(d.prim_id, mm, 128) : 0;
                        char a[160]; int k=0;
                        for (int c=0;c<mn && k<150;++c){ wchar_t w=mm[c];
                            a[k++] = (w>=32 && w<127) ? (char)w : '.'; }
                        a[k]=0;
                        std::fprintf(lf, "  r%-2d tag=%08x prim=%d sec=%d x=%.0f y=%.0f sc=%.2f type=%d row=%d msg='%s'(n=%d c0=%04x)\n",
                            i, static_cast<unsigned>(d.tag), d.prim_id, d.sec_id,
                            d.x, d.y, d.scale, d.type, d.row_index, a, mn,
                            mn>0?(unsigned)mm[0]:0);
                    }
                    std::fclose(lf);
                }
            }
        }

        // Virtual(640x480) -> backbuffer scale (FUN_00427680 analogue): file-scope
        // kVScale (= kWidth/640) drives this; 1.0 at the native 640x480.

        // Faithful frame-rate-scaled slide animation: feed real elapsed ms into
        // the FUN_00493480 frame-clock port (the standalone clock stands in for
        // FUN_00493390), then run the verbatim FUN_004325c0 tick — per-tag
        // multipliers, 50ms tick quantization and settle/freeze states exactly
        // as the original computes them.
        {
            static DWORD s_last_ms = 0;
            const DWORD now_ms = DetTicks();
            int raw_ms =
                (s_last_ms == 0) ? 0 : static_cast<int>(now_ms - s_last_ms);
            s_last_ms = now_ms;
            g_wall_dt = (raw_ms <= 0) ? 0.016f
                      : (raw_ms > 100 ? 0.1f : raw_ms * 0.001f);
            // Round-2 ("transitions look like a fade, not movement"): clamp the
            // per-frame delta to one 50ms tick. The 50ms-quantized clock
            // (FUN_00493480) otherwise fires ~10 ticks in a single frame after
            // a boot/asset-load dt spike, blasting the slide counter from
            // 0x1ff to 0 in one frame — the slide-in never shows and the
            // screen change reads as an instant pop. The original ran at a
            // steady framerate and never multi-ticked mid-nav.
            if (raw_ms > 50) raw_ms = 50;
            // Faithful menu clock (default ON since D4-FU-MENUCLOCK-FLIP, L-36 = 1; D4-FU-MENUSPEED amendment 1):
            // FUN_00493390 stores the constant 0x32 into DAT_007f1000 at 0x004933d5 on every call and
            // FUN_00493480 reads that (0x00493485), so the original takes one 50 ms tick per frame whatever the
            // wall time. MASHED_NO_MENU_CLOCK_FAITHFUL=1 opts out: the elapsed-ms input above (one tick per
            // ~3 frames at 60 fps).
            static const bool s_clock_faithful =
                GetEnvironmentVariableA("MASHED_NO_MENU_CLOCK_FAITHFUL", nullptr, 0) == 0;
            if (s_clock_faithful) raw_ms = 0x32;
            Nav_FrameClockUpdate(raw_ms);
        }
        g_menu_anim_settled = Nav_AnimTick();   // FUN_004325c0's return, read by the pause close fade
        // MASHED_MENU_ANIM_LOG=<path> (debug, default off): per anim-tick call, QPC ms since the first call after
        // the last screen change, the tick dt, and tag/slide/type of records 0..6 (orig_anim_timing.py fields).
        {
            static FILE* s_alog = [] {
                char p[MAX_PATH];
                const DWORD n = GetEnvironmentVariableA("MASHED_MENU_ANIM_LOG", p, sizeof p);
                return (n > 0 && n < sizeof p) ? std::fopen(p, "w") : nullptr;
            }();
            if (s_alog) {
                static int s_scr = -1; static LARGE_INTEGER s_t0, s_f;
                LARGE_INTEGER t; QueryPerformanceCounter(&t);
                if (Nav_ScreenId() != s_scr) {
                    s_scr = Nav_ScreenId(); s_t0 = t; QueryPerformanceFrequency(&s_f);
                    std::fprintf(s_alog, "# screen %d\n", s_scr);
                }
                const double ms = 1000.0 * double(t.QuadPart - s_t0.QuadPart) / double(s_f.QuadPart);
                std::fprintf(s_alog, "%.1f %.9g", ms, Nav_FrameDt());
                const MenuRecord* ar = Nav_Records();
                for (int k = 0; k < 7 && k < Nav_RecordCount(); ++k)
                    std::fprintf(s_alog, " %08x:%d:%d", static_cast<unsigned>(ar[k].tag), ar[k].slide, ar[k].type);
                std::fprintf(s_alog, "\n"); std::fflush(s_alog);
            }
        }

        for (int r = 0; r < nrec; ++r) {
            const MenuRecord& rec = recs[r];

            // --- F4 CLOSED: footer prompt-strip rows (tags 0xff100000 /
            // 0xff110000 / 0xff230000), appended by the MenuNavSM port of
            // FUN_00432b30 (C4: PromptStripTwin diff GREEN 264/264). Draw rule
            // is the BIT-VERIFIED FUN_0043c5b0 record loop (MenuDrawLoopTwin
            // GREEN 20/20): prim_id while type is 0/2 (animating), sec_id
            // otherwise (settled/frozen); -1 skips (0x0043c885). The id renders
            // through GetMenuMessage -> FUN_00427780/004277a0 control-code
            // remap, turning prompt ids (0x42/0x43/0x48/0x13/0x58/0x133/0x225)
            // into their FGDC20 nav-glyph runs at the row's stored position
            // (virtual 64,428 scale 0.6 per FUN_0042ad10).
            {
                const std::uint32_t utag = static_cast<std::uint32_t>(rec.tag);
                if (utag == 0xff100000u || utag == 0xff110000u ||
                    utag == 0xff230000u) {
                    const int sid = (rec.type == 0 || rec.type == 2)
                                        ? rec.prim_id : rec.sec_id;
                    if (sid >= 0 && g_font.ready()) {
                        wchar_t stxt[128];
                        if (GetMenuMessage(sid, stxt, 128) > 0) {
                            const float sx = rec.x * kVScale;  // no horizontal slide
                            const float sy = rec.y * kVScale;
                            const float sth =
                                rec.scale * 0.0708f * 480.f * kVScale;
                            // Footer nav glyphs: Select green / Back red, chosen
                            // PER-GLYPH inside DrawMashedString (the back arrow
                            // 0x7f -> red, others -> this green); a row may hold
                            // both ("Select ... Back", id 0x43).
                            // #4 (CORRECTED 2026-06-14): the original's Select/Back
                            // arrows are crisp green ↻ / red ↺ with a SINGLE thin
                            // drop-shadow (orig vs RE: image-cache 1.png/2.png) —
                            // the earlier 4-diagonal outline rendered them blobby.
                            // One down-right black shadow, then the colour: text in
                            // WHITE, the Select arrow green / Back arrow (0x7f) red
                            // chosen per-glyph in DrawMashedString.
                            // Shadow offset is 3.0 on BOTH axes, not 1.0: y
                            // `fadd [0x005cc31c]` (0x40400000 = 3.0) at 0x0043d20f,
                            // x the same add at 0x0043d22a, feeding the shadow
                            // call 0x00428140 at 0x0043d234 (ret 0x0043d239).
                            const float ob = 3.0f * kVScale;
                            DrawMashedString(stxt, sx + ob, sy + ob, sth,
                                             0xff000000u, true);
                            DrawMashedString(stxt, sx, sy, sth, 0xffffffffu,
                                             true, 1.0f, false, 0xff10ec00u);
                        }
                    }
                    continue;
                }
            }

            if (rec.prim_id < 0 &&
                static_cast<std::uint32_t>(rec.prim_id) != 0x224u) continue;  // -1 = no text
            const bool is_back = (static_cast<std::uint32_t>(rec.tag) == 0xff000000u);
            // Game Mode (18/24): the nav's generic centered list layout does NOT
            // match the original's top-aligned plate list (the FUN_004325c0
            // screen-24/18 settle path), and the rows render in the grayed/
            // unavailable state (no game-config state). So the ITEM rows for
            // these two screens are drawn by the dedicated faithful block below
            // (verbatim FUN_0043af10 value map + Q_ListBaseY layout). Keep the
            // title (is_back) + prompt rows; suppress only the item rows here.
            if (!is_back &&
                (Nav_ScreenId() == 18 || Nav_ScreenId() == 24)) continue;
            // #15 (user review, CORRECTS the old #11 handling): the back-row
            // record at (64,48) IS the screen TITLE (top-left) — "Game Type
            // Select" on the main menu (BuildRecords overrides screen 1 -> 0x43),
            // "Single Player"/"Options"/etc. on submenus. It was wrongly hidden
            // at depth<=1, which removed the title (user: "no Game Type Select
            // text at the top"). Draw it for every screen; records with a real
            // -1 title are already skipped above. The "Back" the user didn't want
            // (orig #11) is the FOOTER prompt strip, handled separately, not this
            // top title row.

            // The record's EXACT stored fields (FUN_0043c5b0 reads piVar9[-5]=X,
            // piVar9[-4]=Y, piVar9[-6]=scale, piVar9[-8]=color). Scale to 800x600.
            const float rx = rec.x * kVScale;
            const float ry = rec.y * kVScale;
            // On-screen glyph height: the original's text pipe multiplies the
            // record scale by _DAT_005cd5fc = 0.0708 (f32 0x3d90ff97 read from
            // MASHED.exe at 0x005cd5fc, 2026-06-12) as a fraction of the 480
            // virtual screen height -> cell = scale * 0.0708 * 480 virtual
            // (0.8 -> 27.2v, 0.6 -> 20.4v).
            const float text_h = rec.scale * 0.0708f * 480.f * kVScale;

            // Entry animation: the original GROWS each item plate VERTICALLY
            // (capture log/orig_anim40.json: plate height 2->26px centered on
            // the row, x CONSTANT — NOT a horizontal slide). grow = 0 (thin
            // line) -> 1 (full). No horizontal offset.
            const float slideX = 0.0f;
            const float grow   = Nav_RecordGrow(r);

            const bool highlighted = (!is_back && rec.row_index == cur);
            const bool disabled = (!is_back && rec.row_index >= 0 &&
                                   !Nav_ItemEnabled(rec.row_index));
            const bool is224 = (static_cast<std::uint32_t>(rec.prim_id) == 0x224u);

            // --- selected-item highlight BACKGROUND quad (FUN_00472c60 solid +
            // FUN_00473540 gradient overlay). In the -0xfc0000 branch the original
            // draws this when iStack_3c == the per-screen cursor. Coords (640x480):
            //   x = 60.0, y = item.y - 13.0 + 1.0, w = 210.0 (list A=166.0),
            //   h = 26.0, fill 0xa0146ef0 (selected) / 0x40f8d0e8 (idle). We emit
            // the untextured solid via HudIm2DQuad (the standalone-safe
            // ChromeBaseDraw analogue; ChromeBaseDraw's own RVA scale-globals are
            // image-pad-zeroed) and a brighter top-half gradient band.
            // F2 — geometry/colors now mirror the BIT-VERIFIED draw loop
            // (MenuDrawLoopTwin GREEN 20/20): plate fill (idle 0x40f8d0e8 /
            // selected 0xa0146ef0), right-fade band at 60+plate_w (width 100),
            // and the 5-piece border kit on EVERY row (navy idle / orange
            // selected; unavailable rows grey). Color convention (parity
            // adjudication 2026-06-12): callers pass the ORIGINAL'S packed
            // dwords (the CONCAT13(alpha, 0xRRGGBB-swapped) forms the decomp
            // shows); the draw reimpls' cited byte-swap (U-3415) turns them
            // into the D3DCOLOR the original's vertex stream carries, and the
            // bridge submits the buffer raw — byte-identical to MASHED's
            // DAT_00898a20. Do NOT pre-swap constants here.
            // The back/header row draws NO plate chrome in the original — just
            // its bold white text on the top band (orig_options.png; the dump's
            // plate rows start at the first item, y=168). Items only.
            if (!is224 && !is_back && rec.prim_id >= 0) {
                // Vertical grow: plate height = 26*grow, centered on the row
                // center (rec.y+1), so it expands symmetrically from a line.
                const float cyc = (rec.y + 1.0f) * kVScale;       // plate center
                const float px2 = 60.0f * kVScale + slideX;
                const float ph2 = 26.0f * kVScale * grow;
                const float py2 = cyc - ph2 * 0.5f;
                const float pw2 = 210.0f * kVScale;
                const float gx2 = (60.0f + 210.0f) * kVScale + slideX;
                const float gw2 = 100.0f * kVScale;
                const std::uint32_t fill =
                    highlighted ? 0xa0146ef0u : 0x40f8d0e8u;
                // Border navy: the original passes CONCAT13(alpha, 0x501513)
                // (device D3DCOLOR ff131550 after the reimpl's swap — matches
                // menu_draw_burst.json rows 14/18; disabled rows alpha 0x30).
                const std::uint32_t border =
                    disabled    ? 0x30501513u
                  : highlighted ? 0xff1050b4u : 0xff501513u;
                // Right-fades are true horizontal alpha gradients in the
                // original (menu_draw_dump.json draws 82/84/86: color -> same
                // color with alpha 00), not dimmed flats.
                const std::uint32_t fill0 = fill & 0x00ffffffu;
                const std::uint32_t bord0 = border & 0x00ffffffu;
                HudIm2DQuad(0, px2, py2, pw2, ph2, fill, uv_full);
                HudIm2DQuadCorners(0, gx2, py2, gw2, ph2,
                                   fill, fill0, fill, fill0, uv_full);
                const float bt = 2.0f * kVScale;
                HudIm2DQuad(0, px2, py2, pw2, bt, border, uv_full);
                HudIm2DQuadCorners(0, gx2, py2, gw2, bt,
                                   border, bord0, border, bord0, uv_full);
                HudIm2DQuad(0, px2, py2 + ph2 - bt, pw2, bt, border, uv_full);
                HudIm2DQuadCorners(0, gx2, py2 + ph2 - bt, gw2, bt,
                                   border, bord0, border, bord0, uv_full);
                HudIm2DQuad(0, px2 - 2.0f * kVScale, py2, bt, ph2, border,
                            uv_full);
            }
            if (highlighted && !is224) {
                const float cyc = (rec.y + 1.0f) * kVScale;
                const float hh = 26.0f * kVScale * grow;   // grows with the plate
                const float hx = 60.0f * kVScale + slideX;
                const float hy = cyc - hh * 0.5f;
                const float hw = 210.0f * kVScale;
                // R2-5: "Button" badge — the rounded left cap. The original's
                // highlight branch looks it up via SpriteLookupC("Button",
                // 0x0043cbbe) and submits via FUN_004739f0 with width 13.0
                // (0x41500000) at the bar's left edge (X bias 13.0 =
                // _DAT_005cd8d8), full UV, bar height, scale mode 1.
                if (g_menu_badge_ready) {
                    // F2 (bit-verified): the Button cap sits at x = 58-13 =
                    // 45, in the selected border color.
                    // #7 (2026-06-13): crop the sprite's leftmost ~2 texels — the
                    // 16px "Button" sprite's left edge column renders as a stray
                    // dark vertical line to the LEFT of the semi-circle (the user's
                    // "black line, maybe wrongly cropped"). Inset u0 to 2/16.
                    std::uint32_t uv_badge[4] = {
                        0x3e000000u /*0.125*/, 0u, 0x3f800000u, 0x3f800000u };
                    HudIm2DQuad(kHandleMenuBadge,
                                (58.0f - 13.0f) * kVScale + slideX, hy,
                                13.0f * kVScale, hh,
                                0xff1050b4u, uv_badge);
                }
            }

            // --- 0x224 special centered item: triangle border (FUN_00472dc0,
            // 4 triangles framing the centered tile). Drawn as a colored border
            // rectangle outline (the standalone has no triangle primitive; the
            // bordered rect is the faithful colored-quad analogue, 0xa0146ef0).
            if (is224) {
                const float bw = 320.0f * kVScale, bh = 34.0f * kVScale;
                const float bx = (320.0f - 160.0f) * kVScale;  // centered on 320
                const float by = ry;
                const float t  = 2.0f * kVScale;               // border thickness
                const std::uint32_t bc = highlighted ? 0xa0146ef0u : 0x40f8d0e8u;
                HudIm2DQuad(0, bx,        by,        bw, t,  bc, uv_full); // top
                HudIm2DQuad(0, bx,        by+bh-t,   bw, t,  bc, uv_full); // bottom
                HudIm2DQuad(0, bx,        by,        t,  bh, bc, uv_full); // left
                HudIm2DQuad(0, bx+bw-t,   by,        t,  bh, bc, uv_full); // right
            }

            // --- the label (FUN_00428140 = id->string via FUN_00427780/004277a0,
            // then RtCharsetPrint). Resolve the id to its language string.
            wchar_t txt[128];
            const int n = is224 ? 0 : GetMenuMessage(rec.prim_id, txt, 128);
            if (!is224 && n <= 0) {
                // No string for this id; show the raw id so the record is still
                // visibly state-driven (NO-GUESSING about its label).
                wchar_t* q = txt; const wchar_t* pre = L"id ";
                for (const wchar_t* p = pre; *p; ++p) *q++ = *p;
                int v = rec.prim_id; wchar_t tmp[16]; int tt = 0;
                if (v == 0) tmp[tt++] = L'0';
                while (v > 0) { tmp[tt++] = static_cast<wchar_t>(L'0' + v % 10); v /= 10; }
                while (tt > 0) *q++ = tmp[--tt];
                *q = 0;
            }
            if (is224) continue;  // 0x224 has no string label (offset 0; border only)

            // Base color: the record's stored ARGB (piVar9[-8]); selected items
            // render in opaque-black-on-highlight as the original does in the
            // Text color — VERBATIM from FUN_0043c5b0 (pool0 decomp 2026-06-12):
            //   * LIST ITEMS (tag -0xfc0000) draw 0xff000000 OPAQUE BLACK for both
            //     selected AND idle (the highlight plate is the only selection cue,
            //     FUN_00428140 color arg 0xff000000 in both cursor branches);
            //   * BACK/HEADER rows (tag -0x1000000 etc., LAB_0043d185) draw the
            //     record's stored color (piVar9[-8] = white) with a black shadow;
            //   * GREYED rows: the dim path (DAT_008990e4) draws 0x80000000 with
            //     param_7=0x80 -> half-alpha black ("even more transparent").
            const bool is_item = !is_back;
            std::uint32_t base_argb =
                disabled ? 0x80000000u                  // greyed: half-alpha black
              : is_item  ? 0xff000000u                  // list items: opaque black
                         : (static_cast<std::uint32_t>(rec.color) & 0xffffffffu);  // header: white
            // Fade the label in as its plate grows (grow^2 so it stays hidden
            // while the plate is a thin line, then resolves as it nears full).
            if (is_item && grow < 0.999f) {
                const float gf = grow * grow;
                std::uint32_t a = static_cast<std::uint32_t>((base_argb >> 24) * gf);
                base_argb = (a << 24) | (base_argb & 0x00ffffffu);
            }

            // The original left-justifies text at the record's stored X (virtual
            // 64.0; FUN_00427680). Left-anchor at scaled X + slide offset so the
            // label sits inside the highlight bar (which starts at virtual x=60).
            const float lx = rx + slideX;
            if (g_font.ready()) {
                // Drop shadow (LAB_0043d185: FUN_00428140 at +_DAT_005cc31c=3.0f,
                // color 0xff000000) then the base color.
                const float sh = 3.0f * kVScale;
                // The record's y IS the original's anchor (FUN_0043c5b0 passes
                // it to FUN_00428140 raw); DrawMashedString applies the
                // FUN_00427680 anchor law (top = y - 0.4954*cell), which lands
                // the cell on the bit-verified plate span (#10) by itself.
                const float ty = rec.y * kVScale;
                // Only BACK/HEADER rows get the +3 black shadow (LAB_0043d185);
                // list items draw the single black pass (FUN_00428140, no shadow).
                if (is_back) {
                    DrawMashedString(txt, lx + sh, ty + sh, text_h, 0xff000000u, true);
                }
                // FUN_00428140 vertical alpha law: top = min(param_7, 0xff),
                // bottom = 0 (p7<=0x80) / (p7+0x80)&0xff (p7<0x180) / 0xff.
                // SETTLED items run p7 >= 0x180 -> bottom 0xff: SOLID, no
                // gradient (pixel-verified vs orig f1900 "Exit To Windows" —
                // the old hardcoded 0.5 washed out every glyph's lower half;
                // the gradient only exists mid fade-in). Disabled rows keep
                // the landed #18 half-fade (their exact p7 is unverified).
                const float gfrac = disabled ? 0.5f : 1.0f;
                DrawMashedString(txt, lx, ty, text_h, base_argb, true, gfrac);
            } else if (rec.row_index >= 0 && rec.row_index < 8 &&
                       g_menu_items[rec.row_index].ready) {
                const MenuItemTex& it = g_menu_items[rec.row_index];
                const float w = static_cast<float>(it.w), h = static_cast<float>(it.h);
                HudIm2DQuad(it.handle, ((float)kWidth - w) * 0.5f, ry, w, h, base_argb, uv_full);
            }

            // Sound-screen value widgets — VERBATIM geometry from the original's
            // screen-19 draw stream (log/sound_draw.json, 2026-06-12). Per
            // volume row (640x480 virtual): left arrow 16x16 at x=356; bar bg
            // x=374 w=106 h=16 color 0x7f000000; four 3px black borders
            // (ff000000) top/bottom/left/right; orange fill 0xffd88020 at x=377
            // y+3 w=(value/10*100) h=10; right arrow 16x16 at x=484. The Insults
            // row (3) has NO bar — only the two arrows + a text value (Off/Auto/
            // Manual). Bar Y is the row's plate-center band (the original aligns
            // the 16px bar to y=187 for the y=183 plate, i.e. plate_top+4).
            // Value widgets on the settings screens. Geometry verbatim from the
            // originals' draw streams (log/sound_draw.json + screens 30/32 probe,
            // 2026-06-12): a 16px bar at x=374 w=106 with 3px black borders and an
            // orange fill (0xffd88020), framed by 16x16 black arrow sprites at
            // x=356 / x=484 (sliders) or x=356 / x=411 (compact toggles, no bar).
            // (Value widgets moved to the POST-LOOP pass below: the original
            // draws them after the whole menu loop — clean scr19 baseline has
            // the widget rows A[110+] following the full plate stack.)
        }

        // Widget pass — runs AFTER the record walk, like the original's
        // per-screen content call (the FUN_00492e90 dispatcher invokes the
        // widget drawers after FUN_0043c5b0 returns).
        for (int r = 0; r < nrec; ++r) {
            const MenuRecord& rec = recs[r];
            const std::uint32_t wtag = static_cast<std::uint32_t>(rec.tag);
            // Footer prompt-strip rows reuse row_index 0..3 — they are not
            // widget rows (the record walk `continue`s them before widgets).
            if (wtag == 0xff100000u || wtag == 0xff110000u ||
                wtag == 0xff230000u)
                continue;
            const bool is_back = (wtag == 0xff000000u);
            const float slideX = 0.0f;   // vertical-grow model: no horizontal slide
            const int sid = Nav_ScreenId();
            const bool is_slider_screen = (sid == 19 || sid == 30);
            const bool is_toggle_screen = (sid == 32);
            if ((is_slider_screen || is_toggle_screen) && !is_back &&
                rec.row_index >= 0 && rec.row_index <= 3) {
                const float S = kVScale;
                const float by = (rec.y - 13.0f + 4.0f + 1.0f) * S; // plate band
                // Which kind of widget is THIS row?
                //   screen 19: rows 0-2 sliders, row 3 insults tri-state text
                //   screen 30: row 0 gamma slider
                //   screen 32: row 0 autosave On/Off toggle
                enum { kSlider, kTriText, kToggle, kNone } kind = kNone;
                int value = 0;
                if (sid == 19) {
                    if (rec.row_index <= 2) {
                        kind = kSlider;
                        value = (rec.row_index == 0) ? g_settings.music
                              : (rec.row_index == 1) ? g_settings.sfx
                                                     : g_settings.insults;
                    } else if (rec.row_index == 3) { kind = kTriText; }
                } else if (sid == 30 && rec.row_index == 0) {
                    kind = kSlider; value = g_settings.gamma;
                } else if (sid == 32 && rec.row_index == 0) {
                    kind = kToggle;
                }
                // Arrows modulate BLACK in the original (clean scr19/30/32
                // baselines: col=ff000000 at the sprite emitters 0x473c19/
                // 0x4739e7), and the stream order per row is LEFT arrow ->
                // bar pieces -> fill -> RIGHT arrow (A[110..117] scr19).
                // Tri-state rows put the right arrow at x=457 (A[135], after
                // the value text zone); toggles at 411 (scr32 probe).
                const float rax = (kind == kToggle  ? 411.0f
                                 : kind == kTriText ? 457.0f : 484.0f) * S;
                const float ay = by, asz = 16.0f * S;
                std::uint32_t uvL[4] = { 0x3f800000u, 0u, 0u, 0x3f800000u }; // U flipped
                std::uint32_t uvR[4] = { 0u, 0u, 0x3f800000u, 0x3f800000u }; // normal
                if (kind != kNone) {
                    if (g_menu_arrow_ready) {
                        HudIm2DQuad(kHandleMenuArrow, 356.0f * S + slideX, ay, asz, asz,
                                    0xff000000u, uvL);
                    } else if (g_font.ready()) {
                        DrawMashedString(L"\x3c", 356.0f * S + slideX, rec.y * S, asz, 0xff000000u, true);
                    }
                }
                if (kind == kSlider) {
                    // Round-3 ("slider feels glitchy, speed should be constant"):
                    // move the drawn fill toward the target at a CONSTANT rate
                    // (linear, not the old exponential lerp which decelerated and
                    // read as glitchy). ~8 value-units/second.
                    const int di = (sid == 30) ? 3 : rec.row_index;  // 0/1/2=mus/sfx/ins, 3=gamma
                    float disp = static_cast<float>(value);
                    if (di >= 0 && di < 4) {
                        const float step = 8.0f * g_wall_dt;   // units/sec * dt
                        const float d = disp - g_sliderDisp[di];
                        if (std::fabs(d) <= step) g_sliderDisp[di] = disp;
                        else g_sliderDisp[di] += (d > 0 ? step : -step);
                        disp = g_sliderDisp[di];
                    }
                    const float bx = 374.0f * S + slideX;
                    const float bw = 106.0f * S, bh = 16.0f * S, bt = 3.0f * S;
                    // Bar y per FUN_00430b90 (row 0; rows 1/2 repeat it at
                    // 0x00430f45/0x00431082): yy = rowY - 7.0 ([0x005cc9b8],
                    // fsub at 0x00430d5c), while the arrows sit at rowY - 8.0
                    // ([0x005cc9f4], 0x00430cbd) = `by`. So the box is 1 px
                    // below the arrows. Bottom border at yy + 13.0 ([0x005cd8d8],
                    // 0x00430dba), fill at yy + 3.0 ([0x005cc31c], 0x00430e35).
                    const float bary = by + 1.0f * S;
                    HudIm2DQuad(0, bx, bary, bw, bh, 0x7f000000u, uv_full);    // bg
                    HudIm2DQuad(0, bx, bary, bw, bt, 0xff000000u, uv_full);    // top
                    HudIm2DQuad(0, bx, bary + 13.0f * S, bw, bt, 0xff000000u, uv_full); // bottom
                    HudIm2DQuad(0, bx, bary, bt, bh, 0xff000000u, uv_full);    // left
                    HudIm2DQuad(0, bx + bw - bt, bary, bt, bh, 0xff000000u, uv_full); // right
                    // Fill gate: the original computes fill = global * 100.0
                    // ([0x005cc568], 0x00430e50) and skips the quad unless
                    // fill > 1.0 ([0x005cc320], fcomp 0x00430e5a, test ah,0x41 /
                    // jne at 0x00430e62-65: equal or below skips). Gate on the
                    // target value (the original has no animation); the drawn
                    // width keeps the constant-rate animation above.
                    if ((static_cast<float>(value) / 10.0f) * 100.0f > 1.0f) {
                        HudIm2DQuad(0, 377.0f * S + slideX, bary + 3.0f * S,
                                    (disp / 10.0f) * 100.0f * S,
                                    10.0f * S, 0xff2080d8u, uv_full);          // fill
                    }
                }
                // Value text and right arrow for the tri-state (insults) and
                // toggle (autosave) rows follow their originals' formulas, see
                // the kTriText and kToggle branches below.
                float dyn_rax = rax;
                // VALUE TEXT BY MESSAGE ID (2026-09-04, Finding 35). Both were
                // literals; both originals pick an id and hand it to
                // FUN_00427e00, so the ids are read off the listing:
                //
                //   insults  FUN_00430b90 case 3 (screen 19 = page 0x13, flag
                //            DAT_0067e7f8):
                //              DAT_007f0f10 == 0 -> 0x59   "Off"
                //                             == 1 -> 0x1b2 "Auto"
                //                             == 2 -> 0x1b1 "Manual"
                //            note the ids DESCEND across 1 -> 2, so the order
                //            cannot be guessed from the numbering; it is read.
                //   autosave FUN_00431240 (screen 32 = page 0x20, flag
                //            DAT_0067e838):
                //              cVar10 = (FUN_0040ad20() != 0) + 'Y'
                //            i.e. 0x59 "Off" / 0x5a "On" -- Ghidra prints the
                //            0x59 base as the character 'Y'.
                //
                // Decoded against the table the game reads (Font36.piz/
                // ENGLISH.DAT) the six strings are exactly what the literals
                // said, so this changes no wording; it removes the guess.
                // Literals stay as a fallback for a failed table load.
                static const int  kInsultIds[3] = { 0x59, 0x1b2, 0x1b1 };
                static const wchar_t* kInsults[3] = { L"Off", L"Auto", L"Manual" };
                wchar_t vbuf[48];
                if (kind == kTriText && g_font.ready()) {
                    const int m = (g_settings.insults_on >= 0 &&
                                   g_settings.insults_on <= 2)
                                      ? g_settings.insults_on : 0;
                    const wchar_t* val =
                        (GetMenuMessage(kInsultIds[m], vbuf, 48) > 0) ? vbuf
                                                                      : kInsults[m];
                    // FUN_00430b90 insults row, from the bytes (2026-10-13):
                    // value text FUN_00427e00(id, 376.0 [push 0x43bc0000 at
                    // 0x004311f7], y, colour, 0.7 [push 0x3f333333 at
                    // 0x004311f0], 0) at 0x004311fd. Live text trace at screen
                    // 19: (0x1b1, 376.0, 285.0, ff000000, 0.7, 0). This replaces
                    // the fitted 378 / 0.72 (#8, 2026-06-13). y is the row
                    // anchor with no offset: the `- 1.0f * S` that sat here
                    // was compensating DrawMashedString's old +0.055 term
                    // (both removed 2026-10-13). The vertex diff now reads
                    // dy 0.0000 for this call (ret 0x431202).
                    const float vthIns = 0.7f * 0.0708f * 480.f * S;
                    DrawMashedString(val, 376.0f * S + slideX, rec.y * S,
                                     vthIns, 0xff000000u, true);
                    // Right arrow x: ftol(FUN_004282a0(id, 0.7)) (0x0043121a,
                    // ftol 0x00431222 truncates) + 0x17e (0x00430ea1), times
                    // (short)W (FUN_0042b8b0, movsx 0x00430e9e), / 640 by the
                    // 0x66666667 / sar 8 / sign-add sequence at
                    // 0x00430eaa..0x00430ebf (= C integer division), fild.
                    const int mw = static_cast<int>(
                        MeasureMenuMessage(kInsultIds[m], 0.7f));
                    const int W = static_cast<short>(kWidth);
                    dyn_rax = static_cast<float>((W * (mw + 0x17e)) / 640);
                } else if (kind == kToggle && g_font.ready()) {
                    const int tid = 0x59 + (g_settings.autosave ? 1 : 0);
                    const wchar_t* tv =
                        (GetMenuMessage(tid, vbuf, 48) > 0)
                            ? vbuf : (g_settings.autosave ? L"On" : L"Off");
                    // FUN_00431240 autosave row, from the bytes (2026-10-13).
                    // Left-arrow base L ([esp+0x14]): FUN_004282a0(label, 0.8
                    // [push 0x3f4ccccd at 0x00431305]) + record x
                    // [row*0x34+0x898aa4] (fadd 0x00431310); below 356.0
                    // ([0x005cd8e0], fcom 0x00431319) L = 356.0 (0x00431328),
                    // else that sum + 20.0. Live: "Autosave" 102.158 + 64.0
                    // = 166.16, so L = 356.0 (scr32_fix/orig_measure_probe32.json),
                    // the 356 the left arrow above already uses.
                    // Value text FUN_00427e00(id, L + 20.0 [0x005ccd6c, fadd
                    // 0x004313fe], y, colour, 0.7 [push 0x3f333333 at
                    // 0x0043140c], 0) at 0x00431421. Live text trace at screen
                    // 32: (0x59, 376.0, 240.0, ff000000, 0.7, 0). This replaces
                    // the fitted 378 / 0.6.
                    const float vthTog = 0.7f * 0.0708f * 480.f * S;
                    DrawMashedString(tv, 376.0f * S + slideX, rec.y * S,
                                     vthTog, 0xff000000u, true);
                    // Right arrow x: ftol(FUN_004282a0(id, 0.7)) (0x0043142c,
                    // ftol 0x00431434 truncates), fild, + L, + 26.0 ([0x005cd8dc],
                    // 0x00431455), times (short)W (FUN_0042b8b0, fild
                    // 0x00431449, fmulp 0x00431461), times 0.0015625
                    // ([0x005cd5a8], 0x00431465). x87 at PC_24, so each op
                    // rounds to float. Unlike the insults row this is float
                    // math, not an integer /640.
                    const float mw = static_cast<float>(
                        static_cast<int>(MeasureMenuMessage(tid, 0.7f)));
                    const float W = static_cast<float>(static_cast<short>(kWidth));
                    const float sum = (mw + 356.0f) + 26.0f;
                    dyn_rax = (W * sum) * 0.0015625f;
                    static bool s_measLogged = false;
                    if (!s_measLogged &&
                        GetEnvironmentVariableA("MASHED_DBG_MEASURE", nullptr, 0)) {
                        s_measLogged = true;
                        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                            static const int kIds[3] = { 0x59, 0x5a, 0x25f };
                            static const float kSc[3] = { 0.7f, 0.6f, 0.8f };
                            for (int ii = 0; ii < 3; ++ii)
                                for (int si = 0; si < 3; ++si) {
                                    const float r = MeasureMenuMessage(kIds[ii], kSc[si]);
                                    std::uint32_t rb;
                                    std::memcpy(&rb, &r, 4);
                                    std::fprintf(lf, "measure: id=0x%x scale=%.2f ret=%.8f bits=%08x\n",
                                                 kIds[ii], kSc[si], r, rb);
                                }
                            // The 9 calls of verify/scr19_parity_20261012/arrow_fix/measure_table.txt.
                            static const int kTabIds[3] = { 0x59, 0x1b2, 0x1b1 };
                            static const float kTabSc[3] = { 0.7f, 0.72f, 0.6f };
                            for (int ii = 0; ii < 3; ++ii)
                                for (int si = 0; si < 3; ++si) {
                                    const float r = MeasureMenuMessage(kTabIds[ii], kTabSc[si]);
                                    std::uint32_t rb;
                                    std::memcpy(&rb, &r, 4);
                                    std::fprintf(lf, "measure: table id=0x%x scale=%.2f ret=%.8f bits=%08x\n",
                                                 kTabIds[ii], kTabSc[si], r, rb);
                                }
                            std::uint32_t xb;
                            std::memcpy(&xb, &dyn_rax, 4);
                            std::fprintf(lf, "measure: toggle id=0x%x arrow_x=%.6f bits=%08x\n",
                                         tid, dyn_rax, xb);
                            std::fclose(lf);
                        }
                    }
                }
                // RIGHT arrow last (the original's per-row stream order).
                if (kind != kNone) {
                    if (g_menu_arrow_ready) {
                        HudIm2DQuad(kHandleMenuArrow, dyn_rax + slideX, ay, asz, asz,
                                    0xff000000u, uvR);
                    } else if (g_font.ready()) {
                        DrawMashedString(L"\x3e", dyn_rax + slideX, rec.y * S, asz, 0xff000000u, true);
                    }
                }
            }
        }

        // --- #25 Player Color Select content (nav screen 4 = kT4). CORRECTED
        // 2026-06-12: the color-select screen is kT4, whose back-row title id
        // 0x130 = "Player Color Select" in the table the game uses (Font36.piz/
        // USA.DAT) — the earlier move to screen 7 was based on the loose
        // English.dat where 0x130 is a different (prompt) string, so in the REAL
        // flow (which reaches screen 4) the cars never drew -> "empty" (user #25).
        // kT4's single item row is prim_id==-1 (the preview placeholder); the
        // original fills it via FUN_004368e0 drawing each active player's
        // car-color preview (FUN_0042fab0(carIdx) -> INTERFACE.TXD NFL* sprite)
        // with "vs"(&DAT_005cda30) separators. Representative 2-player layout
        // (FUN_004739f0 coords, 640x480 virtual -> *kVScale): P1 car @ (40,292)
        // 112^2, "vs" @ (132,300) 88^2, P2 car @ (196,292) 112^2. The title
        // "Player Color Select" renders via the back-row record (0x130). [residual:
        // full per-controller layout needs the absent MP controller/team state.]
        // #25 REBUILT to the clean scr4 baseline (verify/parity_caps/
        // orig_scr4_*.bmp + log/parity_burst_scr4.json — the first unpolluted
        // capture of the real Player Colour Select):
        //   * SIX colour tiles in a row: 64x64 car sprite (white modulate,
        //     emitter 0x433c9b sprite pipe) at (146 + i*70, 125) with a 69x20
        //     colour SWATCH (emitter 0x433c70) at (143 + i*70, 168). Swatch
        //     device colors ff983a3d/ff4e89ae/ff617656/ffdbc362/ffeba7a7/
        //     ff000000 == the first six NFL car liveries (Red, Bluejay, Melon,
        //     Gold, Pink, Shadow) — args below are the packed pre-swap forms.
        //   * THREE full-width player rows (emitters 0x42be53/8c/b4/dc/f21):
        //     plate 534x26 at (48, 193/227/261) fill device 7ff06e14 + four
        //     b45010 border pieces (left/top/bottom 538x2/right).
        // The old P1-vs-P2 layout was invented from the English.dat-era
        // misread; it never matched the original. [Residual: row/tile TEXT
        // (player names, ids) + selection state need the case-10 decomp.]
        // #25 / round-3: REBUILT to the verbatim FUN_004368e0 case-10
        // single-player layout. The original draws the active player's CHOSEN
        // CAR LIVERY sprite (FUN_0042fab0(colorIdx) -> NFL{Red,Bluejay,...})
        // cycled by LEFT/RIGHT — for ONE player at virtual (40,292) 112x112
        // (FUN_004368e0 bottom common path: local_54=40, local_50=292,
        // 0x42e00000=112). No 6-swatch palette, no orange player bars, no
        // selection square — those were invented and matched nothing. The
        // player NUMBER ("1") sits to the RIGHT of the sprite. (The user's
        // "keyboard icon" reads as this colored car/device sprite; if Mashed
        // PC shows a literal keyboard for keyboard players that asset is not
        // in case-10 — flagged for clarification.)
        if (Nav_ScreenId() == 4 && g_carsel_ready) {
            // Player Colour Select (verify/orig_screens/s4.bmp). 6 colour options
            // = a colour RECTANGLE behind each car-livery icon; below, ONE player
            // row by default (single-player) with the input-device icon + a small
            // black player number to its right. L/R cycles the player's colour
            // (g_csel_p1_car), highlighting the chosen option.
            // 2026-06-13 user round: (9) swatch BEHIND the car (was a separate bar
            // below) + correct colours — the old packed dwords were byte-reversed
            // (red rendered blue-ish); the bridge maps a packed dword's LOW byte
            // to device RED (the 0xa0146ef0 item bar proves it = orange), so a
            // device colour (R,G,B) packs as A|B<<16|G<<8|R. (10) 1 player not 3;
            // number is small + BLACK + right of the controller icon.
            // [Residual: the keyboard/controller sprite isn't in INTERFACE.TXD —
            // its source TXD is unconfirmed, so a placeholder box stands in.]
            // 2026-06-13 round (corrections): (#3) the colour rectangle is a SMALL
            // SWATCH BELOW each car (69x20 @ y168 — the original shape), NOT a
            // full-icon-covering rect; keep the corrected colours. (#5) the
            // SELECTION CURSOR is the player's keyboard icon + number, which MOVES
            // to the chosen colour's column (g_csel_p1_car) — the tiles/rects stay
            // static (no moving highlight border). (#4) the number is vertically
            // centred with the keyboard icon. 1 player by default (keyboard).
            const std::uint32_t white = 0xffffffffu;
            // 2026-06-14 user round: the 6 colour RECTANGLES sit BEHIND each car
            // icon (drawn first, car on top) and use the EXACT colours the user
            // gave (= the FUN_004335f0 local_1c swatch table): #983A3D #4E89AE
            // #617656 #DBC362 #EBA7A7 #000000, packed for the bridge's untextured
            // R/B swap (A | B<<16 | G<<8 | R).
            // Single source now: kPlayerSwatch at file scope (the s15/s16
            // joypad tint uses the same table).
            const std::uint32_t* const kSwatch = kPlayerSwatch;
            const int selCol = (g_csel_p1_car >= 0 && g_csel_p1_car < 6)
                                   ? g_csel_p1_car : 0;
            for (int i = 0; i < 6; ++i) {
                const float cx = (146.0f + i * 70.0f) * kVScale;
                // colour rectangle BEHIND the car, then the car livery on top.
                HudIm2DQuad(0, (143.0f + i * 70.0f) * kVScale, 167.0f * kVScale,
                            69.0f * kVScale, 20.0f * kVScale, kSwatch[i], uv_full);
                HudIm2DQuad(kHandleCar0 + i, cx, 125.0f * kVScale,
                            64.0f * kVScale, 64.0f * kVScale, white, uv_full);
            }
            // --- Controller rows. MEASURED from orig_s4.bmp (1024x768): four
            // full-width orange bars, device y 282/336/391/445 -> virtual
            // y0 = 176.2 pitch 34.0, x 74..934 device = 46.2 virtual wide 538.1,
            // height 42 device = 26.2 virtual. Fill samples (120,52,8) — the
            // SAME plate colour as s15/s16, so it reuses that constant
            // (0x7f146ef0 renders (120,55,10); the +3/+2 residual is the one
            // documented at the s15 site).
            // This is the "no orange background" the user reported three times:
            // the block below only ever drew a single free-floating cursor.
            // [UNCERTAIN] ROW COUNT is live device state, not modelled. The
            // original rendered THREE rows in one capture and FOUR in another
            // (orange area 106203 -> 141622 px between two runs of the same
            // harness), so 4 matches the latest reference rather than a derived
            // value. Per-row device icon and number placement are likewise
            // approximate: the bar's own gradient defeated a clean blob
            // measurement of the icons, so they follow the s15 row convention.
            {
                const std::uint32_t rowFill = 0x7f146ef0u;
                const std::uint32_t rowBord = 0xff1050b4u;
                const float bx = 46.2f * kVScale, bw = 538.1f * kVScale;
                const float bh = 26.2f * kVScale, bt2 = 1.0f * kVScale;
                const float bdy = 34.0f * kVScale;
                // BOTTOM-ANCHORED. Two captures of the same harness gave
                // different row counts, and comparing them pins the law:
                //   4 rows -> first bar y 176.2 virtual, last 176.2+3*34 = 278.2
                //   3 rows -> first bar y 213.0 virtual, last 213.0+2*34 = 281.0
                // The FIRST row moves and the LAST stays put at ~279, so the
                // block grows upward from a fixed bottom. Anchoring there keeps
                // the last row correct whatever count we end up modelling.
                // Row count = the original's active-slot count [0x00772ffc]
                // (FUN_00496910, read at 0x0043350c), derived the same way at
                // boot (g_input_active_slots, see DeriveInputSlots). Rows are
                // laid out per slot with type != 0 (FUN_004332a0
                // 0x00433570..0x004335ac via FUN_00496900), which are slots
                // 0..n-1. Was the constant 3. This machine: 3 game controllers
                // + keyboard = 4, read live on the original (text3 live/).
                // MASHED_COLOURSEL_BAR_Y: the cup flow takes 0x004335f0's single-row path (0x00433726, 0x00430760).
                const bool  csb1 = mashed_re::Frontend::ColourSelBarY_SingleRow();
                const int   nrows4 = csb1 ? 1 : g_input_active_slots;
                // 261.25, not 279. MEASURED bar tops (device, 1024x768):
                //   original 309 / 364 / 418   ours 338 / 392 / 447
                // ours sat 29 device = 18.1 virtual too LOW; the original's
                // last bar top is 418/1.6 = 261.25. Pitch already agreed
                // (54.5 device = 34.1 virtual vs our 34).
                const float byLast = csb1 ? (220.0f - 13.0f) * kVScale    // 0x00433428 y 220, 0x0043381d - 13.0
                                          : 261.25f * kVScale;
                const float by0 = byLast - (nrows4 - 1) * bdy;
                for (int r = 0; r < nrows4; ++r) {
                    const float by = by0 + r * bdy;
                    if (csb1 && mashed_re::Frontend::ColourSelBorder_On()) {
                        // [PORT-COLOURSEL-LEFTRIGHT] MASHED_COLOURSEL_BORDER: the original's single-row bar, five rects
                        // (HB-MENUBURST-NAV draw list): fill 48,207 534x26 (0x0043387c), left 46,207 2x26 (0x004338b5),
                        // top 46,207 538x2 (0x004338ec), bottom 46,231 538x2 (0x00433926), right 582,207 2x26 (0x00433971).
                        const float y0 = by;   // 207 virtual on this path
                        HudIm2DQuad(0, 48.0f * kVScale, y0, 534.0f * kVScale, 26.0f * kVScale, rowFill, uv_full);
                        HudIm2DQuad(0, 46.0f * kVScale, y0, 2.0f * kVScale, 26.0f * kVScale, rowBord, uv_full);
                        HudIm2DQuad(0, 46.0f * kVScale, y0, 538.0f * kVScale, 2.0f * kVScale, rowBord, uv_full);
                        HudIm2DQuad(0, 46.0f * kVScale, y0 + 24.0f * kVScale, 538.0f * kVScale, 2.0f * kVScale, rowBord, uv_full);
                        HudIm2DQuad(0, 582.0f * kVScale, y0, 2.0f * kVScale, 26.0f * kVScale, rowBord, uv_full);
                    } else {
                    HudIm2DQuad(0, bx, by, bw, bh, rowFill, uv_full);
                    HudIm2DQuad(0, bx, by, bw, bt2, rowBord, uv_full);
                    HudIm2DQuad(0, bx, by + bh - bt2, bw, bt2, rowBord, uv_full);
                    }
                    // Device icon: rows 0-2 joypad, row 3 keyboard in the
                    // reference capture (a device assignment we do not model).
                    // NEUTRAL, not tinted, and SQUARE. MEASURED on orig_s4:
                    // the row icons are 69%/92% neutral-grey pixels, and the
                    // joypad's ink is 28x26 device = aspect 1.08. The tint
                    // belongs to the s15 rows (where a player has taken a
                    // colour); here the icons sit in the LEFT unselected zone
                    // and have no colour yet, exactly as the user described.
                    // The old 1.3 width multiplier was the visible stretch.
                    // WIDE quad, not square -- same lesson as the s15 joypad:
                    // this sprite's cell content is wider than it is tall, so a
                    // square quad squashes it horizontally. MEASURED ink at
                    // 1024x768: original 31x31 at x121, ours 18x32 at x102 --
                    // far too narrow (the user's 'very stretched'). Widening
                    // 30 -> 51.7 virtual takes 18 -> 31; height 30 -> 29 keeps
                    // the measured 31. x offset 8 -> 13.1: 20 overshot, landing
                    // the ink at x132 against the original's 121.
                    const float isw = 51.7f * kVScale;
                    const float ish = 29.0f * kVScale;
                    // Glyph by slot type, as FUN_0042bcb0 picks it (2 =
                    // "keyboard", 1 = joypad; see below). Was "last row".
                    const int   h_icon = (g_input_slot_type[r] == 2) ? kHandleInputKbd
                                                                     : kHandleInputJoy;
                    // [#1b 2026-09-07, corrected 2026-09-09 from Ghidra
                    // (Mashed_pool14)] The player's device icon IS the selection
                    // indicator and it BOTH slides and tints:
                    //  - FUN_004332a0 (0x004332a0) recomputes each live profile's
                    //    icon X from its choice every frame:
                    //      choice 0      -> x = 85.0            (0x0043358a arm)
                    //      choice 1..6   -> x = 170.0 + (choice-1)*70
                    //                        (_DAT_005cd90c = 170.0f, 0x46 = 70)
                    //    and the row Y steps 34.0 (_DAT_005cd908) per live profile.
                    //  - FUN_004335f0 (0x004335f0) draws it via FUN_0042bcb0(profile,
                    //    x, y-1, argb, flag) with argb = its stack table
                    //    local_1c[choice]: choice 0 -> e0e0e0 (grey), 1..5 ->
                    //    {983a3d,4e89ae,617656,dbc362,eba7a7} (= kPlayerSwatch[0..4],
                    //    the SAME table the six tiles use), choice 6 -> d7d7d7 (the
                    //    local_70 override; NOT the black tile-6 swatch).
                    //  - FUN_0042bcb0 (0x0042bcb0) itself only picks the glyph name
                    //    (DAT_007e96fc[profile*0x80]: 2 = "keyboard", 1 = joypad) and
                    //    draws CENTRED on x (local_1c = x*s - k, local_24 = x*s + k).
                    // The port models profile 0 on its keyboard row from the ea98
                    // cursor (see Region A note); joypad rows stay parked at the
                    // choice-0 position. [SCOPED: other profiles not modelled.]
                    float icx = 85.0f;   // the profile record's x (virtual)
                    float ix = (85.0f * kVScale) - isw * 0.5f;
                    std::uint32_t itint = white;
                    if (h_icon == kHandleInputKbd) {
                        const std::int32_t sel =   // MASHED_COLOURSEL_ICON: the original's choice 0x0067f0c0 (0x00433971)
                            *reinterpret_cast<const std::int32_t*>(mashed_re::Frontend::ColourSelIcon_On() ? 0x0067f0c0u : 0x0067ea98u);
                        const float cx = (sel >= 1 && sel <= 6)
                                             ? 170.0f + (sel - 1) * 70.0f : 85.0f;
                        icx = cx;
                        ix = cx * kVScale - isw * 0.5f;
                        if (sel >= 1 && sel <= 5)      itint = kSwatch[sel - 1];
                        else if (sel == 6)             itint = 0xffD7D7D7u;
                        else                           itint = 0xffE0E0E0u;
                    }
                    const float iy = by + (bh - ish) * 0.5f;
                    if (g_inputicons_ready)
                        HudIm2DQuad(h_icon, ix, iy, isw, ish, itint, uv_full);
                    if (g_font.ready()) {
                        // FUN_004335f0's number, 0x00433e42..0x00433ef7:
                        //   FUN_00427f00("1" + row, x, y, colour, 0.6, 0)
                        //   scale 0x3f19999a @0x00433ed3, align 0 @0x00433ece
                        //   x = float(_ftol2(FUN_004282a0(0x36, 0.8)) / 2 + 4)
                        //       + rec.x + 15.0   (0x00433e42..0x00433e62, fadd
                        //       [edi-4] @0x00433ed0, [0x005cc9b0] 15.0 @0x00433edb)
                        //   y = rec.y            ([edi] @0x00433ecc; the icon
                        //       gets rec.y - 1.0, 0x00433e24..0x00433e28)
                        // rec is FUN_004332a0's profile record: x 85.0
                        // (0x42aa0000 @0x00433567) or 170 + 70*(choice-1), and
                        // y = Q_ListBaseY(n, 0x22) + 34*k (0x00433511..0x0043351b,
                        // [0x005cd908] 34.0 @0x00433598). FUN_0042ac50: odd n
                        // 240 - ((n-1)>>1)*p, even 240 - p/2 - ((n-1)>>1)*p. n is
                        // FUN_00496910 = the live count [0x00772ffc], modelled as
                        // nrows4. The old anchor (bar centre, 206.35 + 34r) and cell
                        // 0.55 were fitted to backbuffer ink.
                        wchar_t num[2] = { static_cast<wchar_t>(L'1' + r), 0 };
                        const int n4 = nrows4;
                        const int base4 = ((n4 & 1) == 0)
                            ? (0xf0 - 0x22 / 2) - ((n4 - 1) >> 1) * 0x22
                            : 0xf0 - ((n4 - 1) >> 1) * 0x22;
                        const float ny = csb1 ? 220.0f : static_cast<float>(base4) + 34.0f * r;   // record y (0x00433ecc)
                        const int nw = static_cast<int>(MeasureMenuMessage(0x36, 0.8f));
                        const float nx = (static_cast<float>(nw / 2 + 4) + icx) + 15.0f;
                        const float ncell2 = 0.6f * 0.0708f * 480.f * kVScale;
                        DrawMashedString(num, nx * kVScale, ny * kVScale, ncell2,
                                         0xff000000u, true);
                    }
                }
            }
            // [#1b 2026-09-07 CORRECTION, re-corrected 2026-09-09] The 2026-08-28
            // note was wrong to say "the original draws NO selection element", and
            // the 2026-09-07 note was wrong to say the icon does not translate.
            // Ghidra (Mashed_pool14): FUN_004335f0 draws the six tiles STATIC and
            // the per-profile device icon is the selection indicator; the icon's X
            // is recomputed from the choice by FUN_004332a0 (85.0 for no choice,
            // 170 + 70*(choice-1) otherwise) and its tint by FUN_004335f0's
            // local_1c[choice] table. Both are now driven in the row loop above.
            // What the 2026-08-28 removal got right: there is no SECOND, free-
            // floating cursor — the moving element is the profile's own icon.
            // selCol (g_csel_p1_car, clamped 0..5) is retained as the tile mirror;
            // the icon reads ea98 raw to keep the 0=grey / 6=silver states.
            (void)selCol;
        }

        // --- Ability Select (15, FUN_0043a610) / Team Select (16, FUN_0043aa30):
        // ORANGE header tabs (FUN_0042f8d0 0x146ef0 plate, BLACK text) + one row
        // per player slot. The team/ability draws iterate the player ORDER array
        // DAT_007f1a14 (probed jumped-to default = {0,0,0,0}); with every order 0
        // the inner loop draws all 4 slots at outer-index 0, so the screen shows
        // 4 rows, each car-0 (red, cars={0,0,0,0}) + joypad (device[order=0]=1) +
        // number "1" (= outer-index+1 = 1 for all). Geometry MEASURED from the
        // clean captures verify/parity/orig_s15.bmp / orig_s16.bmp: header tabs
        // virtual y=140 h=26 — ability x=63 w=124 pitch=128 ×4, team x=248/428
        // w=144; player rows y=200/240/280/320 (pitch 40, h=27). [Residual: the
        // real per-flow player count / per-player selection cell still need more
        // of the setup flow. RESOLVED for TEAMS 2026-09-04: the DAT_0067e938
        // enter handler IS now ported (MenuTeamSelectTick 0x0042fa00), so
        // screen 16 is no longer a cold-boot mirror -- teams are assignable and
        // the per-row team below is real state, not a default. RESOLVED for
        // ABILITIES 2026-09-04 as well: screen 15's input step is FUN_0042f7b0
        // (FrontendCursorUpdate), wired below, so the ability columns are real
        // state too and neither screen is display-only any more.]
        // Entry-edge tracking for the two setup screens. This must be sampled
        // on EVERY menu frame, not only while one of them is up: the previous
        // arrangement cleared the flag in the `else` of the team branch, so on
        // screen 15 it was cleared every frame and the entry sequence re-ran
        // every frame -- which re-slammed every ability back to 1 and would
        // have silently swallowed the input step added below.
        static int  s_setup_scr = -1;
        static bool s_ts_on     = false;
        const int   scr_now     = Nav_ScreenId();
        if (s_setup_scr != scr_now) {
            s_setup_scr = scr_now;
            s_ts_on     = false;          // re-arm on any screen change
        }
        if ((scr_now == 15 || scr_now == 16) && g_carsel_ready) {
            const bool team = (scr_now == 16);
            const std::uint32_t white   = 0xffffffffu;
            // ---- player-setup state: teams are now assignable ---------------
            // The Team Select screen used to be display-only against the
            // cold-boot default, because the handler that edits the team table
            // was unported (the residual noted a few lines below). It is now
            // MenuTeamSelectTick (0x0042fa00, Frontend/MenuNav.cpp), and it
            // operates on the REAL MASHED addresses -- 0x0067e938 (table),
            // 0x007f1a14 (slots) and 0x007f1044/0x007f1504 (input) all live in
            // granules this exe already reserves AND commits (kNeededGranules),
            // so the ported function runs unmodified in the standalone.
            //
            // Three pieces of PORT-SIDE GLUE, none of them a port of anything:
            //  1. Slot seeding. A bare nav push leaves the four slot records at
            //     profile 0, so all four rows are the same player and only one
            //     team is editable. On the entry edge the port seeds slots
            //     0..3 with profiles 0..3, which is what a real player-setup
            //     flow would have produced. This also resolves the [UNCERTAIN]
            //     recorded below it: with distinct profiles the rows stop being
            //     byte-identical.
            //  2. The consume step. MASHED's convention is `active != 0 &&
            //     processed == 0` for a fresh press, with the CONSUMER writing
            //     processed = active afterwards; FUN_0042fa00 itself does not.
            //     WriteMashedInputGlobalsFromKeyboard re-arms processed only on
            //     the rising edge, so without a consume step a held UP would
            //     retrigger every frame and slam the value to 0 instantly.
            //  3. Only profile 0 has an input device in the standalone
            //     (keyboard), so only player 1's team is editable here. That is
            //     a device-count limit, not a port gap.
            // s_ts_on (declared above, alongside the screen tracker) makes the
            // seed run on the ENTRY EDGE of either setup screen and re-arm when
            // the screen changes, rather than once per process.
            // The entry sequence runs for EITHER screen: FUN_0043dfd0's
            // 0xff1d0000 arm does the assign + team reset FIRST and only then
            // picks screen 15 or 16 on DAT_0067ea64, so Ability Select needs
            // assigned slots just as much (without them drawN collapses to the
            // single fallback row).
            {
                if (!s_ts_on) {
                    s_ts_on = true;
                    // ENTRY SEQUENCE, following the original's own transition
                    // into this screen (FUN_0043dfd0, menu action 0xff1d0000):
                    //     if (FUN_0042b9e0() == 0x1000) {
                    //         for (off = 0; off < 0x90; off += 0xc) {
                    //             DAT_0067e850[off] = 1;
                    //             DAT_0067e938[off] = 0;      // teams reset
                    //         }
                    //         for (i = 0; i < 4; ++i) FUN_0046dc00(i, 1);
                    //     }
                    // The FUN_0046dc00(i, 1) loop is deliberately NOT called:
                    // it is unported, so invoking it from the standalone would
                    // jump into an RVA this exe does not implement. It is left
                    // in the quoted sequence so the omission is visible rather
                    // than looking like the sequence ends at the reset.
                    // This replaces the hand-seeded slot table an earlier pass
                    // put here. Hand-seeding wrote 0x007f1a14 directly and so
                    // BYPASSED the assigner -- it produced four slots that no
                    // original code path would ever produce, and it skipped the
                    // team-table reset, leaving stale picks across entries.
                    //
                    // What the port must supply is the INPUT to the assigner,
                    // not its output: CarSlotAssign (0x0042b9e0, already ported
                    // in Frontend/MenuButtonDetect.cpp and already in the exe
                    // build) reads the per-profile car-choice table at
                    // 0x0067eaf0 (12 entries, stride 3 dwords). A profile with
                    // a choice >= 1 participates; the assigner rejects
                    // duplicates (returns 0), demands at least two participants
                    // (returns 1), and on success writes each slot's profile
                    // index at +0x00 and its Player Colour (choice - 1) at
                    // +0x08, returning 0x1000.
                    //
                    // MASHED_PLAYERS=N (2..4, default 2) chooses how many
                    // profiles get a distinct choice. Two is the standalone's
                    // established default elsewhere in this file (the
                    // "representative 2-player config"), and two is also the
                    // smallest legal team split: 1 v 1.
                    static int s_players = -1;
                    if (s_players < 0) {
                        char pv[8] = {};
                        s_players = (GetEnvironmentVariableA("MASHED_PLAYERS", pv, sizeof(pv)) > 0)
                                        ? std::atoi(pv) : 2;
                        if (s_players < 2) s_players = 2;
                        if (s_players > 4) s_players = 4;
                    }
                    // [#5 2026-09-07] Player 0's choice comes from the port's LIVE
                    // colour cursor 0x0067ea98 (1..6; 0=grey -> fall back to 1).
                    // CarSlotAssign then writes SlotColour[0] = choice-1 (0x0042b9e0
                    // step 5), so the livery shows the picked colour instead of
                    // always red. Other profiles take the lowest UNUSED choices so
                    // the assigner's duplicate check never trips.
                    // [2026-09-09 Ghidra, Mashed_pool14 — D-11066's "missing writer"
                    // ANSWERED] The original has NO ea98 -> eaf0 copy. The choice
                    // array 0x0067eaf0 (stride 12: choice, x, y) IS the live cursor:
                    // FUN_004332a0 (0x004332a0) increments/decrements each profile's
                    // choice in place on L/R (guards 0 < c and c < 6) while
                    // DAT_007f1a0c == 0x1000. The only other writers, FUN_0043dfd0's
                    // loops at 0x0043f1f1 and 0x0043f2b3, store ONE register value
                    // (EBP, value [UNCERTAIN]) into all 12 entries right before
                    // `push 4; call 0x0043d2a0` — a bulk reset on entering screen 4,
                    // not a per-profile commit. This block therefore stays as a
                    // [SCOPED] shim: it materialises eaf0 from the port's cursor at
                    // confirm time; the faithful shape is to make eaf0 the cursor.
                    {
                        const std::int32_t cur =
                            *reinterpret_cast<std::int32_t*>(0x0067ea98);
                        const std::int32_t c0 = (cur >= 1 && cur <= 6) ? cur : 1;
                        std::int32_t nxt = 1;
                        for (int i = 0; i < 12; ++i) {
                            std::int32_t choice = 0;
                            if (i == 0) {
                                choice = c0;
                            } else if (i < s_players) {
                                while (nxt == c0) ++nxt;   // never dup player 0's colour
                                choice = nxt++;
                            }
                            *reinterpret_cast<std::int32_t*>(0x0067eaf0 + i * 12) = choice;
                        }
                    }
                    const std::uint32_t asg = CarSlotAssign();
                    if (asg == 0x1000u) {
                        for (int off = 0; off < 0x90; off += 0xc) {
                            *reinterpret_cast<std::int32_t*>(0x0067e850 + off) = 1;
                            *reinterpret_cast<std::int32_t*>(0x0067e938 + off) = 0;
                        }
                    }
                    g_team_assign = static_cast<int>(asg);
                }
            }
            // The per-frame INPUT tick, one arm per screen. FUN_0043c000 runs
            // both off the panel-state flags FUN_00431f30 sets from the page id:
            //   page 0xf  (15) -> DAT_0067e7d8 = 1 -> 0x0043c1a2 call 0x42f7b0
            //   page 9/0x10(16)-> DAT_0067e7e0 = 1 -> 0x0043c44a call 0x42fa00
            // The port gates on the screen id instead of on the flags because it
            // does not run FUN_00431f30's flag block; the mapping is 1:1 and is
            // read off the switch, not assumed.
            //
            // FUN_0042f7b0 is the ability step and was ALREADY ported and C3 as
            // FrontendCursorUpdate (Frontend/MenuHelpers.cpp, GREEN 10/10). It
            // walks the same 12 profiles the team step does, 4 unrolled per
            // iteration -- input stride 0x130 = 4 * 0x4c, cursor stride 0x30 =
            // 4 * 12 -- and edits exactly the DAT_0067e850 table AbilityPick()
            // reads (piVar1 = &DAT_0067e85c, so piVar1[-3] is 0x0067e850),
            // clamped to [0, 3] for the four ability columns.
            {
                // Verification poke, display-only and not set in normal play
                // (same family as MASHED_ROUND_SCORES / MASHED_CROWN_TEST).
                // MASHED_TEAM_KEYS (or MASHED_ABIL_KEYS, the same parser under
                // a name that reads right on screen 15) is a comma-separated
                // list of "<profile><keys>" tokens -- e.g. "0d,1dd" taps
                // profile 0 DOWN once and profile 1 DOWN twice -- applied one
                // tap per 30 frames, in order, by writing the SAME
                // active/processed protocol a real key would.
                //
                // It drives BOTH setup screens because both handlers read the
                // same two columns of the same records: the team step's
                // pcVar3[-0x4c0]/[-0x4bf] and the ability step's
                // pcVar2[-0x4c0]/[-0x4bf] are the same active bytes, cols 0 and
                // 1. On screen 15 col 0 steps the ability left (toward Elite)
                // and col 1 right (toward Rookie).
                //
                // Two reasons it is per-profile rather than player-1-only.
                // First, OS-level key injection (keybd_event via sa_capture)
                // does not reach this exe's DirectInput device, so the handler
                // cannot be exercised in an unattended capture at all without
                // it. Second, a LEGAL team split needs at least two profiles to
                // choose opposing teams, and the standalone has exactly one
                // physical device -- so a capture can only demonstrate the
                // 0x1000 verdict if it can drive profile 1 as well. That is a
                // device-count limitation of this machine, not of the port: the
                // handler reads all 12 profiles' input records, and a second
                // real device would drive profile 1 with no code change.
                //
                // It injects INPUT, not state -- the ported handler still does
                // the work, so a regression in it still surfaces.
                struct Tap { int profile; int col; };
                static Tap s_tk[32];
                static int s_tk_n = -1, s_tk_i = 0, s_tk_f = 0;
                if (s_tk_n < 0) {
                    s_tk_n = 0;
                    char kb[64] = {};
                    if (GetEnvironmentVariableA("MASHED_TEAM_KEYS", kb, sizeof(kb)) > 0 ||
                        GetEnvironmentVariableA("MASHED_ABIL_KEYS", kb, sizeof(kb)) > 0) {
                        char* tok = std::strtok(kb, ",");
                        while (tok && s_tk_n < 32) {
                            const int prof = (tok[0] >= '0' && tok[0] <= '9')
                                                 ? (tok[0] - '0') : 0;
                            for (const char* q = tok + 1; *q && s_tk_n < 32; ++q) {
                                s_tk[s_tk_n].profile = prof;
                                s_tk[s_tk_n].col = (*q == 'u' || *q == 'U') ? 0 : 1;
                                ++s_tk_n;
                            }
                            tok = std::strtok(nullptr, ",");
                        }
                    }
                }
                if (s_tk_n > 0 && s_tk_i < s_tk_n && ++s_tk_f % 30 == 0) {
                    const Tap t = s_tk[s_tk_i++];
                    const std::uintptr_t rec = static_cast<std::uintptr_t>(t.profile) * 0x4c;
                    reinterpret_cast<std::uint8_t*>(0x007f1044 + rec)[t.col] = 1;
                    reinterpret_cast<std::uint8_t*>(0x007f1504 + rec)[t.col] = 0;
                }
                if (team) {
                    MenuTeamSelectTick();             // 0x0042fa00
                } else {
                    // 0x0042f7b0. Instrument the handler's own early-out rather
                    // than assume it is clear: it returns immediately while
                    // DAT_0067eab0 != 0, so a silent no-move on screen 15 would
                    // otherwise be indistinguishable from a wiring bug. Logged
                    // once, with the ability table alongside it.
                    static bool s_ab_logged = false;
                    if (!s_ab_logged) {
                        s_ab_logged = true;
                        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                            std::fprintf(lf,
                                "ABIL_TICK eab0=%d abil=%d,%d,%d,%d slots=%d,%d,%d,%d\n",
                                *reinterpret_cast<const std::int32_t*>(0x0067eab0),
                                *reinterpret_cast<const std::int32_t*>(0x0067e850 + 0 * 12),
                                *reinterpret_cast<const std::int32_t*>(0x0067e850 + 1 * 12),
                                *reinterpret_cast<const std::int32_t*>(0x0067e850 + 2 * 12),
                                *reinterpret_cast<const std::int32_t*>(0x0067e850 + 3 * 12),
                                *reinterpret_cast<const std::int32_t*>(0x007f1a14 + 0 * 16),
                                *reinterpret_cast<const std::int32_t*>(0x007f1a14 + 1 * 16),
                                *reinterpret_cast<const std::int32_t*>(0x007f1a14 + 2 * 16),
                                *reinterpret_cast<const std::int32_t*>(0x007f1a14 + 3 * 16));
                            std::fclose(lf);
                        }
                    }
                    {
                        static const bool s_abilMatched =
                            (std::getenv("MASHED_ABILITY_CURSOR_MATCHED") != nullptr);
                        if (s_abilMatched) FrontendCursorUpdate();        // matched body (MATCH-S07-FU knob)
                        else               FrontendCursorUpdatePreSwap(); // pre-swap step (default)
                    }
                }
                // consume cols 0 and 1 for every profile the tick could have
                // read, mirroring the original's post-consume latch. Both
                // handlers read the same two columns of the same 12 records, so
                // one consume step serves both arms.
                for (int i = 0; i < 12; ++i) {
                    std::uint8_t* const act =
                        reinterpret_cast<std::uint8_t*>(0x007f1044 + i * 0x4c);
                    std::uint8_t* const prc =
                        reinterpret_cast<std::uint8_t*>(0x007f1504 + i * 0x4c);
                    prc[0] = act[0];
                    prc[1] = act[1];
                }
                if (team)
                    g_team_balance = MenuTeamBalance();   // derives 0x007f1a18[n]
            }
            // Plate alpha 0x7f, NOT 0xa0. FUN_0042f8d0 builds the plate colour
            // byte-by-byte on its stack slot and HALVES the caller's alpha:
            //   0x0042f8d9  mov bl, al        ; bl = caller alpha
            //   0x0042f8e0  mov cl, bl
            //   0x0042f8e7  shr cl, 1         ; <-- alpha >> 1
            //   0x0042f8e9  mov [esp+0x13], cl
            //   0x0042f8ed  mov [esp+0x10], 0xf0
            //   0x0042f8f2  mov [esp+0x11], 0x6e
            //   0x0042f8f7  mov [esp+0x12], 0x14   ; -> 0x{a>>1}146ef0
            // We never replicated the halving, so our plates rendered at alpha
            // 0xa0: orange f06e14 * 0xa0/0xff = (150.5, 69, 12.5), and the
            // 1024x768 capture measures our flat fill at exactly (151, 69, 13).
            // The original's flat fill measures (120, 52, 8); 120/240*255 =
            // 127.5 => effective alpha 0x7f, i.e. a caller passing 0xff halved.
            // [UNCERTAIN] 0x7f on f06e14 predicts (120, 55, 10) — R lands exact,
            // G is +3 and B is +2 against the capture. The residual is NOT
            // explained by this constant alone (a single alpha on f06e14 cannot
            // produce (120,52,8): the per-channel ratios are 0.500/0.473/0.400).
            // Not fudged to fit; the gap is filed rather than tuned away.
            const std::uint32_t hdrFill = 0x7f146ef0u;   // bridge-swapped -> orange
            const std::uint32_t hdrBord = 0xff1050b4u;
            const std::uint32_t rowFill = 0x7f146ef0u;
            const std::uint32_t rowBord = 0xff1050b4u;
            const float bt = 1.0f * kVScale;
            // Column headers BY MESSAGE ID, not by literal (2026-09-04 text
            // audit, Finding 34). The ids are the ones both renderers pass to
            // FUN_00427e00: ability 0xe3/0xd2/0xd3/0xd4, team 0x9f/0xa0 (see
            // Frontend/SetupScreenRenderers.cpp). Against the table the game
            // actually reads -- Font36.piz/ENGLISH.DAT, which g_msg_dat holds
            // -- they decode to Elite/Pro/Amateur/Rookie and Team 1/Team 2, so
            // the literals that used to sit here were right; they were just
            // unsourced, and an unsourced label is the class of defect U-9083
            // came from. The literals stay only as a fallback for a failed
            // table load.
            static const int kColIds4[4] = { 0xe3, 0xd2, 0xd3, 0xd4 };
            static const int kColIds2[2] = { 0x9f, 0xa0 };
            static const wchar_t* kCols4[4] = { L"Elite", L"Pro", L"Amateur", L"Rookie" };
            static const wchar_t* kCols2[2] = { L"Team 1", L"Team 2" };
            const int ncol = team ? 2 : 4;
            const wchar_t* const* cols = team ? kCols2 : kCols4;
            const int* const colIds = team ? kColIds2 : kColIds4;
            // Header text cell: the literal scale pushes of both renderers
            // (0.75 ability, 0.8 team; see the label call below). The 0.752 ink
            // fit (cap-height ratio 1.3675 x 0.55) that both used to share is gone.
            // Header plates, now EXACT from both renderers rather than measured:
            //   team    (FUN_0043aa30) 2 plates x 250.0 / 430.0, w 140.0
            //   ability (FUN_0043a610) 4 plates x 65.0 + c * 130.0, w 120.0
            // both y 140.0 h 28.0 (the four FUN_0042f8d0(x, 140.0, w, 28.0)
            // calls at 0x0043a610 + the two in FUN_0043aa30). The measured
            // values were 248/428 w144 and 63/128-pitch w124 -- within a couple
            // of px, so this tightens rather than overturns them, and the
            // ability pitch 130 is the SAME constant the row sprite slides by.
            const float hy = 140.0f * kVScale, hh = 28.0f * kVScale;
            for (int c = 0; c < ncol; ++c) {
                const float hx = (team ? (250.0f + c * 180.0f)
                                       : (65.0f  + c * 130.0f)) * kVScale;
                const float hw = (team ? 140.0f : 120.0f) * kVScale;
                HudIm2DQuad(0, hx, hy, hw, hh, hdrFill, uv_full);
                HudIm2DQuad(0, hx, hy, hw, bt, hdrBord, uv_full);
                HudIm2DQuad(0, hx, hy + hh - bt, hw, bt, hdrBord, uv_full);
                if (g_font.ready()) {
                    wchar_t hdr[48];
                    const wchar_t* lbl =
                        (GetMenuMessage(colIds[c], hdr, 48) > 0) ? hdr : cols[c];
                    // Ability (screen 15, FUN_0043a610): the original's four
                    // FUN_00427e00(id, x, y, colour, scale, 2) calls at
                    // 0x0043a989..0x0043aa07 push y 0x431c0000 = 156.0
                    // (0x0043a9a1) and scale 0x3f400000 = 0.75 (0x0043a98b), x
                    // 125/255/385/515 (= hx + hw/2 here).
                    // Team (screens 9 and 16, FUN_0043aa30): two calls
                    // FUN_00427e00(id, x, 0x431a0000 = 154.0, colour,
                    // 0x3f4ccccd = 0.8, 2) at 0x0043ab5e..0x0043ab75 (id 0x9f,
                    // x 0x43a00000 = 320.0) and 0x0043ab98..0x0043abaf (id 0xa0,
                    // x 0x43fa0000 = 500.0). x and y already land there (hx +
                    // hw/2, hy + hh/2); the cell was the 0.752 ink fit.
                    const float ty = (team ? 154.0f : 156.0f) * kVScale;
                    const float tcell = (team ? 0.8f : 0.75f) * 0.0708f * 480.f * kVScale;
                    DrawMashedString(lbl, hx + hw * 0.5f, ty,
                                     tcell, 0xff000000u /*black, centered*/);
                }
            }
            // Player rows. For TEAM SELECT these are now read out of the
            // original renderer FUN_0043aa30 rather than measured off a
            // jumped-to capture, so the geometry below is exact for that screen:
            //
            //   plate      x 70.0  w 510.0  h 28.0, first y 200.0
            //              (uStack_74 / uStack_30 / uStack_2c / fStack_70)
            //   row pitch  40.0    (_DAT_005cd274, added per DRAWN row)
            //   car sprite 48 x 48 at x = team * 180.0 + 82.0, y = rowY - 10.0
            //              (fStack_64 = iVar4 * 0xb4 + _DAT_005cd95c = 82.0;
            //               fStack_60 = (fStack_70 - 2.0) - 8.0)
            //
            // Two of those independently confirm the old measurements rather
            // than overturning them: the fitted carX was 81 against the code's
            // 82, and the fitted vertical centring `ry + rowH/2 - h/2` is
            // exactly `ry - 10` once h is the code's 48. The fitted sprite SIZE
            // (51.5 x 47, from a red-ink bbox with a scale fudge) is superseded
            // by the literal 48 x 48 -- an ink bbox was never going to recover
            // the quad, which is the point of preferring the emitter.
            //
            // ROW COUNT: one row per ASSIGNED SLOT, in PROFILE order -- not a
            // fixed four. FUN_0043aa30 loops 12 profiles outer, the 4 slot
            // records inner, and draws only where a slot's profile index at
            // +0x00 equals the current profile; the Y cursor advances only on a
            // drawn row. So an unassigned slot (profile index -1, which is what
            // CarSlotAssign leaves for a 2-player game) contributes NO row, and
            // the rows are ordered by profile rather than by slot.
            //
            // ABILITY SELECT (screen 15) keeps the old fixed-4 measured layout:
            // it has a different renderer that has not been read, and there is
            // no evidence its loop shares this shape.
            // Row plate, exact for BOTH screens now:
            //   team    x 70.0 w 510.0   (FUN_0043aa30 uStack_74 / uStack_30)
            //   ability x 60.0 w 523.0   (FUN_0043a610 local_38 / local_28)
            // both h 28.0, first y 200.0, pitch 40.0 (_DAT_005cd274).
            // [UNCERTAIN] the ability row plate's 4th argument decompiles as a
            // reused register (uVar4, clobbered by the FUN_0042fab0 call on the
            // next line), so its height is taken as 28.0 by analogy with the
            // headers and the team rows rather than read off the listing.
            const float rowX  = (team ? 70.0f  : 60.0f)  * kVScale;
            const float rowW  = (team ? 510.0f : 523.0f) * kVScale;
            const float carX  = (team ? 82.0f  : 64.0f)  * kVScale;
            const float rowH  = 28.0f * kVScale;
            const float rowY0 = 200.0f * kVScale, rowDY = 40.0f * kVScale;
            const float ncell = 0.55f * 0.0708f * 480.f * kVScale;
            // Draw order: profile-major for team select, slot order otherwise.
            // BOTH screens use the same loop shape -- outer over 12 profiles,
            // inner over the 4 slot records, a row only where the slot's
            // profile index matches, and the Y cursor advancing only on a drawn
            // row. FUN_0043aa30 walks DAT_0067e938 (bound 0x67e9c7) and
            // FUN_0043a610 walks DAT_0067e850 (bound 0x67e8e0); both are 12
            // entries at stride 12 and both inner loops run &DAT_007f1a1c to
            // 0x7f1a5c. So the row count is the number of ASSIGNED slots on
            // Ability Select too, and the old fixed-four there was the same
            // jumped-to-default artefact.
            int drawSlot[4] = {0, 1, 2, 3};
            int drawN = 0;
            for (int prof = 0; prof < 12 && drawN < 4; ++prof)
                for (int sl = 0; sl < 4 && drawN < 4; ++sl)
                    if (*reinterpret_cast<const std::int32_t*>(0x007f1a14 + sl * 16) == prof)
                        drawSlot[drawN++] = sl;
            if (drawN == 0) { drawSlot[0] = 0; drawN = 1; }   // never draw nothing
            for (int r = 0; r < drawN; ++r) {
                const int   slot = drawSlot[r];
                const float ry = rowY0 + r * rowDY;
                HudIm2DQuad(0, rowX, ry, rowW, rowH, rowFill, uv_full);
                HudIm2DQuad(0, rowX, ry, rowW, bt, rowBord, uv_full);
                HudIm2DQuad(0, rowX, ry + rowH - bt, rowW, bt, rowBord, uv_full);
                // player car 0 (red devil) at the row's left.
                // Size 50 virtual, NOT rowH-2 (=25). MEASURED from the 1024x768
                // parity capture (kVScale 1.6), masking bright red only
                // (R>185,G<55,B<55) so neither side's orange plate contaminates
                // the blob:
                //   original  devil bbox x 111..158 (w=47)  y 309..372 (h=63)
                //   ours      devil bbox x 117..140 (w=23)  y 325..357 (h=32)
                // Ratios 23/47 = 0.489 and 32/63 = 0.508, i.e. our quad was a
                // uniform ~1/2 scale. The red bbox occupies 0.125..0.70 of the
                // quad width, so the original's quad is 47/0.575 = ~80 device =
                // 50 virtual, and its vertical centre (302..381 -> 341.5) sits on
                // the row centre (bar 320..364 -> 342) exactly as ours does.
                // Left edge back-solved from the same bbox: quad_left =
                // 111 - 0.125*80 = 101 device = 63 virtual (team: 140 - 10 = 130
                // device = 81 virtual), which is why carX drops by 7 in both.
                // [UNCERTAIN] the ratio is 2.00 within measurement error but the
                // MECHANISM is not identified — no ASM cited for a factor-2 on
                // this quad, so this is a measured geometry match, not a ported
                // constant. Do not promote past C2 on this evidence.
                //
                // Dimensions solved from the red-bbox transfer ratios, measured
                // with an 80x80-device quad (cs = 50 virtual, round 1):
                //   ours   body blob w=34 h=67   -> red/quad = 0.425 w, 0.8375 h
                //   target body blob w=35 h=63   (original, same mask)
                // => quad = 35/0.425 = 82.4 device = 51.5 virtual (w)
                //           63/0.8375 = 75.2 device = 47.0 virtual (h)
                // Two measurements, two unknowns, so this is solved rather than
                // fitted. [UNCERTAIN] it implies the original's quad is slightly
                // LANDSCAPE (w/h = 1.097) where ours was square; that asymmetry
                // is unexplained and could equally be a texture-sampling
                // difference, so it is recorded, not rationalised.
                const float csw = 48.0f * kVScale;   // both renderers: 48 x 48
                const float csh = 48.0f * kVScale;
                // On Team Select the sprite SLIDES horizontally with the pick:
                // x = team * 180 + 82 (FUN_0043aa30 `iVar4 * 0xb4 + 82.0`,
                // where iVar4 is the raw 0/1/2 table value, not the -1-biased
                // team id). That slide IS the original's marker -- the thing
                // the scaffold letter was standing in for.
                // Both screens slide the sprite between their columns:
                //   team    x = pick    * 180.0 + 82.0   (0xb4, _DAT_005cd95c)
                //   ability x = ability * 130.0 + 64.0   (0x82, _DAT_005cd6d4)
                // 130 is exactly the ability header pitch, and 180 the team
                // header spacing -- the sprite lands in the chosen column.
                const float cxv = team
                    ? (static_cast<float>(TeamPick(slot))    * 180.0f + 82.0f)
                    : (static_cast<float>(AbilityPick(slot)) * 130.0f + 64.0f);
                const float cx = cxv * kVScale;
                // Sprite is the PLAYER'S COLOUR, not car 0: the original draws
                // FUN_0042fab0(*piVar5) where piVar5 is the slot's +0x08 field,
                // i.e. the Player Colour CarSlotAssign wrote as pick - 1
                // (Finding 26). kHandleCar0 + colour is the same NFL* range the
                // colour-select screen already uses at exe_main.cpp:4739.
                // This also retires the [UNCERTAIN] a few lines below about the
                // per-player mapping being unmeasurable: it was unmeasurable
                // only because every row was car 0 at the jumped-to default.
                HudIm2DQuad(kHandleCar0 + SlotColour(slot),
                            cx, ry + rowH * 0.5f - csh * 0.5f,
                            csw, csh, white, uv_full);
                // joypad icon (device[order=0]==joypad) then the number "1".
                // TINTED by the player's colour, not white. MEASURED: the
                // original's joypad pixels contain ZERO neutral greys — modal
                // (96,36,40) with a bright (152,56,56) — while ours rendered
                // pure grey. The s4 colour swatch for car 0 is 0xff3d3a98,
                // which unpacks (A | B<<16 | G<<8 | R) to device (152,58,61),
                // matching that bright value to within 2/5. All four rows are
                // player 1 / car 0 at the jumped-to default, which is why every
                // row reads the same red.
                // [UNCERTAIN] the per-player mapping itself is still
                // unmeasurable here: forcing the order array to {0,1,2,3} left
                // rows 0-2 byte-identical because DAT_0067e938 is all zeros at
                // a bare nav push, so only car 0's colour is confirmed.
                const std::uint32_t joyTint = kPlayerSwatch[0];
                // Size and x MEASURED against orig_s15: the original's joypad
                // ink is 38x36 device at x=185, ours was <=31.8 wide with its
                // right edge at 187 — so ~1.195x too small and ~30 device px
                // too far left. 28 -> 33.5 / 22 -> 26.3 virtual, and the x
                // offset 34 -> 52 moves the sprite right into place.
                // Round 2: ours carried 278 ink px against the original's 532,
                // so linear scale sqrt(532/278) = 1.383 -> 33.5*1.383 = 46.3,
                // 26.3*1.383 = 36.4; taken SQUARE at 41 (geometric mean) because
                // every sheet in SFX.piz's INTERFACE.TXD is 256x256 and a
                // non-square quad distorts the sprite -- the same mistake the VS
                // separator made in its first round.
                // 48x26, NOT square. Round 3 measurement of the rendered ink:
                //   ORIGINAL 28x30 at x193 (aspect 0.933)
                //   ours     24x47 at x206 (aspect 0.511) -- too tall, too narrow
                // so width x1.167 and height x0.638 off the 41x41 quad =
                // 47.8 x 26.2. Squaring this quad was WRONG: unlike the VS
                // sheet, the joypad cell's content is wider than it is tall.
                // Round 3: ours 29x33 ink (aspect 0.879, 266 px) against the
                // original's 28x30 (0.933, 318 px) -- slightly too tall and
                // 16% short on ink. Widen and shorten toward 0.933, and lift
                // the area ~5%.
                const float jw = 52.0f * kVScale, jh = 26.5f * kVScale;
                const float jx = carX + 44.0f * kVScale;  // ink x206 -> 193
                const float jy = ry + (rowH - jh) * 0.5f;
                if (g_inputicons_ready)
                    HudIm2DQuad(kHandleInputJoy, jx, jy, jw, jh, joyTint, uv_full);
                else
                    HudIm2DQuad(0, jx, jy, jw, jh, 0xff202020u, uv_full);
                // The number: FUN_00427f00(str, x, y, colour, 0.6, 0), off the
                // sprite's own sliding x (cxv) and the row y, both renderers:
                //   ability FUN_0043a610, 0x0043a810..0x0043a8ec:
                //     x = _ftol2(FUN_004282a0(0x36, 0.9)) / 2 + (pick*0x82 + 64.0) + 65.0
                //     (0x3f666666 @0x0043a87b, cdq/sub/sar 0x0043a88f..0x0043a892,
                //      [0x005cd6d4] 64.0 @0x0043a831, [0x005cda6c] 65.0 @0x0043a8d7)
                //   team    FUN_0043aa30, 0x0043adb5..0x0043ae70:
                //     x = (_ftol2(FUN_004282a0(0x36, 0.9)) / 2 + 4.0) + (pick*0xb4 + 82.0) + 65.0
                //     ([0x005cc35c] 4.0 @0x0043ae1f, fadd [esp+0x30] @0x0043ae4f)
                //   y = (rowY - 2.0) + 15.0 on both ([0x005cc574] @0x0043a843 /
                //       [0x005cc9b0] @0x0043a84d, fadd 15.0 @0x0043adbc)
                //   scale 0x3f19999a (0x0043a8d2 / 0x0043ae55), align 0.
                // The old jx + 34 (static carX + 78) / plate-centre anchor /
                // 0.55 cell were ink fits; the original's number also slides with
                // the pick. The string stays "1": the original builds '1' + the
                // profile index (0x0043a8b6 / 0x0043ae47), which is "1" for the
                // profile-0 rows this port draws.
                if (g_font.ready()) {
                    const int numW = static_cast<int>(MeasureMenuMessage(0x36, 0.9f));
                    float px1 = static_cast<float>(numW / 2);
                    if (team) px1 = px1 + 4.0f;
                    px1 = (px1 + cxv) + 65.0f;
                    const float ryv = 200.0f + 40.0f * static_cast<float>(r);  // rowY0 / rowDY, virtual
                    const float py1 = (ryv - 2.0f) + 15.0f;
                    DrawMashedString(L"1", px1 * kVScale, py1 * kVScale,
                                     0.6f * 0.0708f * 480.f * kVScale, 0xff000000u, true);
                }
                // ---- the per-row team marker: DROPPED 2026-09-05 -----------
                // This used to draw an A / B / - letter at the right edge of
                // each row, added when no capture of a populated Team Select
                // screen existed and the original's marker was unknown. It was
                // [SCAFFOLD] with no counterpart anywhere in FUN_0043aa30 -- no
                // message id, no draw call, no string in the image.
                //
                // The original's marker is now known and is already ported,
                // twice over, so the letter was inventing output on top of
                // faithful output:
                //   * the row's car sprite SLIDES to the picked column,
                //     x = pick * 180.0 + 82.0 (drawn above; Finding 27), and
                //   * a second copy of that sprite is stacked into the picked
                //     team's roster panel at y = 108.0 (drawn below).
                // Nothing is drawn here now, matching FUN_0043aa30.
            }
            // ---- team roster stacks (PORTED, FUN_0043aa30) -----------------
            // When a player has picked, the original draws a SECOND copy of
            // their car sprite into that team's panel at the top of the screen:
            //   team 1 (pick 1): x = 250.0 + n * 34.0
            //   team 2 (pick 2): x = 430.0 + n * 34.0
            //   both:            y = 108.0, 48 x 48, n counted per team
            // (`iStack_48 = iStack_40 * 0x22 + 0xfa`, `iStack_44 = iStack_3c *
            // 0x22 + 0x1ae`, drawn at uStack_24 = 108.0). The two bases are the
            // same 250 / 430 as the panel headers, so the rosters grow rightward
            // underneath them. Counted in the same profile order as the rows.
            if (team) {
                int n1 = 0, n2 = 0;
                for (int r = 0; r < drawN; ++r) {
                    const int pick = TeamPick(drawSlot[r]);
                    float rx;
                    if      (pick == 1) rx = 250.0f + static_cast<float>(n1++) * 34.0f;
                    else if (pick == 2) rx = 430.0f + static_cast<float>(n2++) * 34.0f;
                    else                continue;
                    HudIm2DQuad(kHandleCar0 + SlotColour(drawSlot[r]),
                                rx * kVScale, 108.0f * kVScale,
                                48.0f * kVScale, 48.0f * kVScale, white, uv_full);
                }
            }
            // Balance verdict. MEASURED 2026-09-04 (Finding 32) -- the wording
            // is no longer invented. The original does NOT annotate this
            // screen: it validates on CONFIRM and, on a rejection, posts a
            // modal and refuses to advance. FUN_0043dfd0 @0x0043f396:
            //   call 0x42bb60                      ; MenuTeamBalance
            //   cmp eax, 0x1000 / jne 0x43f3e2     ; legal -> reset abilities,
            //                                      ;   FUN_0046dc00 x4,
            //                                      ;   FUN_0043d2a0(0xf) = screen 15
            //   0x0043f3e2  eax == 0 -> FUN_0042bf30(0xd6, 0, 1, 0x2d, 0, 0)
            //   0x0043f3ff  eax == 1 -> FUN_0042bf30(0xd7, ...)
            //   0x0043f41c  eax == 2 -> FUN_0042bf30(0xd8, ...)
            //   0x0043f43a  eax == 3 -> FUN_0042bf30(0xd9, ...)
            //   otherwise (-1)       -> nothing at all
            // FUN_0042bf30 posts the request block at 0x0067eab4.. and raises
            // DAT_0067eab0; FUN_00433f40 renders it: body = DAT_0067eab4 drawn
            // by FUN_004278d0, prompt = p4 = 0x2d ". Continue", layout = p3 = 1.
            // (Same DAT_0067eab0 the ability input step early-outs on, so a
            // posted modal freezes setup input.)
            //
            // U-9083 RESOLVED 2026-09-04, and it was not an id-space
            // question at all: the port was reading the WRONG FILE. The game
            // streams "english.dat" (FUN_004274e0 -> FUN_004cc230(2,1,name))
            // into &DAT_0066d828 verbatim and FUN_00427780 resolves
            // `base + *(int*)(base + id*4)`, so there is no bias anywhere in
            // the path. The copy that stream delivers is the one inside
            // Font36.piz (677 ids), while this port's MenuStringTable had
            // loaded the loose FONT/English.dat (449 ids). The two agree up to
            // id 0x15 and are shifted from 0x16 on. Against the PIZ copy the
            // four codes map with NO offset:
            //   0 (2 participants, not 1v1) 0xd6 "Both Players Must Select A Team"
            //   1 (team A empty)            0xd7 "Team 1 Does Not Have Enough Players"
            //   2 (team B empty)            0xd8 "Team 2 Does Not Have Enough Players"
            //   3 (illegal, both non-empty) 0xd9 "All Players Must Select A Team"
            if (team && g_font.ready()) {
                // Port-side PLACEMENT (the original has no such line); the TEXT
                // is the original's, pulled from the game's own table.
                static wchar_t s_verdict[64];
                const wchar_t* v = nullptr;
                if (g_team_assign != 0x1000) {
                    v = L"slots unassigned";        // port-side: no such state
                } else if (g_team_balance != 0x1000 && g_team_balance >= 0 &&
                           g_team_balance <= 3) {
                    const int id = 0xd6 + g_team_balance;
                    const int n = g_menu_str.Decode(id, s_verdict, 63);
                    if (n > 0) { s_verdict[n] = 0; v = s_verdict; }
                }
                if (v)
                    DrawMashedString(v, rowX, (rowY0 + 4 * rowDY) + 8.0f * kVScale,
                                     ncell, 0xffffffffu, true);
            }
        }

        // --- Challenge Select (screens 6/7): port of FUN_00439210 and of the FUN_004368e0 it calls first
        // (0x0043926c), replacing the hand-built list + "Multi Player" checklist + four car-0 devils that drew the
        // same thing in every game mode (playtest 2026-11-22: "these indicators look different from original", and
        // the arrows "not doing anything" because nothing on screen followed the tier selection DAT_0067f184).
        // Read from Ghidra (Mashed_pool10, analyzeHeadless DecompPC) plus capstone over MASHED.exe.unpatched, checked
        // against draw-list + text captures of the original on this screen (log/chalsel/o_s6_m3*.json, cup flow,
        // stock save, Bronze row 0 and Silver row 0).
        //   FUN_004368e0: plate (32,300,576,96) black alpha a*2/3 (0x00436996), divider (319,308,2,80) white
        //     (0x004369d8); then FUN_00430760() == 0 (modes outside {2,3,4,5,10}) -> LAB_004375d5, one icon per
        //     joined player in each slot's own colour FUN_0042fab0(*(0x007f1a1c + k*0x10)); else switch on the mode:
        //     2 Time Trial text + the player's car, 3/4/5 the cup event description and the player's car against the
        //     event's opponents (FUN_00430670), 10 not ported here (see "Not ported" below).
        //   FUN_00439210: the mode-6/7/8 checklist only when FUN_00430760() == 0 (0x0043930a); the list of rows
        //     the predicates FUN_00436810 / FUN_0042ebe0 report; the scroll DAT_0067f180; the selection bar; the up and
        //     down triangles FUN_00472dc0 (0x00439b2c / 0x00439b5d); per row the Star (0x00439c0e) and, for the
        //     selected row, the three tier slots FUN_00430a10 / FUN_00430a60 / FUN_00430ab0 with the selected tier
        //     DAT_0067f184 drawn pulsing (0x0043a153 / 0x0043a315 / 0x0043a4e8) and the cell icon FUN_004391b0
        //     (0x0043a1a9 / 0x0043a375 / 0x0043a548); other rows get FUN_0042ee00(cell) at alpha a>>2.
        // a (DAT_0067e7bc, the screen alpha) is taken as the settled 0xff. Vertex colours are passed in the bridge's
        // pre-swap order (HudIm2DQuad swaps R and B), so the stream holds the original's buffer dwords.
        if ((Nav_ScreenId() == 6 || Nav_ScreenId() == 7) && g_carsel_ready) {
            using namespace mashed_re::Race;
            const int gm   = Nav_GameModeWord();                 // DAT_0067e9fc
            const int row  = Nav_ChallengeRow();                 // DAT_0067f17c (U-9667)
            const int f184 = Nav_GameState().sel_f184;           // DAT_0067f184
            // DAT_0067ea64: the frontend's word, or the real address MASHED_TEAM_PLAY writes at boot.
            const int ea64 = (Nav_GameState().flag_ea64 != 0 ||
                              *reinterpret_cast<const std::int32_t*>(0x0067ea64) != 0) ? 1 : 0;
            const int ea7c = Nav_GameState().ea7c;               // DAT_0067ea7c
            const std::int32_t* const tbl = reinterpret_cast<const std::int32_t*>(0x007f0a40);   // 13 x 12 cells
            const std::uint8_t*  const vul = reinterpret_cast<const std::uint8_t*>(0x007f0e50);  // FUN_0042ef40 bytes
            {
                // Launch-side track selection, unchanged: the cup scaffold row (clamped) the launch reads.
                const Cup& cup = Campaign_CurrentCup();
                int sel = row;
                if (sel < 0) sel = 0;
                if (sel >= cup.trackCount) sel = cup.trackCount - 1;
                Campaign_SetSelectedTrack(sel);
            }
            const auto V = [&](float v) { return v * kVScale; };
            const auto quad = [&](int h, float x, float y, float w, float hh, std::uint32_t c) {
                HudIm2DQuad(h, V(x), V(y), V(w), V(hh), c, uv_full);
            };
            const auto text = [&](int id, float x, float y, std::uint32_t c, float scale) {
                if (!g_font.ready()) return;
                wchar_t b[96];
                if (GetMenuMessage(id, b, 96) > 0)
                    DrawMashedString(b, V(x), V(y), scale * 0.0708f * 480.f * kVScale, c, true);
            };
            const auto carIcon = [&](int colour, float x, float y, float w) {   // FUN_0042fab0 -> NFL* sprite
                if (colour < 0 || colour > 9) return;
                quad(kHandleCar0 + colour, x, y, w, w, 0xffffffffu);
            };
            const auto vsIcon = [&](float x, float y, float w) {                // FUN_0040bb90(&DAT_005cda30) "vs"
                if (g_vs_ready) quad(kHandleVs, x, y, w, w, 0xffffffffu);
            };
            const auto chal = [&](int s, float x, float y, float w, float hh, std::uint32_t c) {
                if (s >= 0 && s < kChalSpriteCount && g_chal_sprite_ready[s]) quad(kHandleChal0 + s, x, y, w, hh, c);
            };
            const auto cupFlow = [](int m) {                                    // FUN_00430760
                return m == 2 || m == 3 || m == 4 || m == 5 || m == 10;
            };
            const int tier = (gm == 4) ? 1 : (gm == 5) ? 2 : 0;                 // 0x00436b0e.. (iVar9)
            const bool cupMode = (gm == 3 || gm == 4 || gm == 5);
            // DAT_005f65c8[tier + row*3] (RaceModes kCupEvent holds the high word; the low two bits are the
            // opponent-count field the description reads, .data 0x005f65c8 of MASHED.exe.unpatched).
            static const std::uint8_t kCupEventLo[39] = {
                1, 3, 2,  2, 2, 3,  3, 0, 1,  3, 2, 0,  2, 3, 1,  2, 3, 0,  3, 3, 3,
                3, 3, 0,  3, 3, 3,  2, 2, 1,  3, 1, 3,  3, 3, 3,  3, 0, 0 };
            const int evHi = cupMode ? mashed_re::Race::RaceModes::EventType(gm, row) : -1;   // entry >> 16
            const int evLo = (cupMode && row >= 0 && row < 13) ? kCupEventLo[tier + row * 3] : 0;
            // FUN_00430670(k) on the cup modes: l[0] = DAT_007f1a1c, l[i+1] = the event group's colour i
            // (FUN_00413f90 table, kOppColourTable), a colour equal to the player's replaced by the first 0..5 not
            // used by the player or the group (0x00430670 body, re/match/s07/00430670.c).
            const std::int32_t pcol = *reinterpret_cast<const std::int32_t*>(0x007f1a1c);
            const auto opp = [&](int k) -> int {
                if (!cupMode || row < 0 || row >= 13 || k < 1 || k > 3) return -1;
                const std::int32_t* g = kOppColourTable[row][tier];
                const int cnt = g[0];
                if (k > cnt) return -1;
                std::int32_t v = g[k];
                if (v == pcol) {
                    for (std::int32_t j = 0; j < 6; ++j)
                        if (j != pcol && j != g[1] && j != g[2] && j != g[3]) { v = j; break; }
                }
                return v;
            };

            // The track preview (unchanged from the previous block; the original's shell draws it at 0x0042eafa as two
            // 135x180 halves inside a 2 px black frame, before FUN_004368e0, so its rows stay open in the diff).
            if (g_previews_ready) quad(kHandlePreview0, 330.f, 96.f, 290.f, 160.f, 0xffffffffu);
            // ---------------- FUN_004368e0 ----------------
            quad(0, 32.f, 300.f, 576.f, 96.f, 0xaa000000u);       // 0x00436996, alpha (a*2)/3
            quad(0, 319.f, 308.f, 2.f, 80.f, 0xffffffffu);        // 0x004369d8
            int strip = 0;   // uVar18 after the mode switch (0 = straight to the switch's caseD_6 exit)
            if (!cupFlow(gm)) {
                // LAB_004375d5 (0x004375d5): players with a profile at 0x007f1a14 + k*0x10 != -1.
                const auto slotI = [](std::uintptr_t a, int k) {
                    return *reinterpret_cast<const std::int32_t*>(a + static_cast<std::uintptr_t>(k) * 0x10u);
                };
                int np = 0;
                for (int k = 0; k < 4; ++k) if (slotI(0x007f1a14, k) != -1) ++np;
                const auto col = [&](int k) { return (k >= 0 && k < 4) ? slotI(0x007f1a1c, k) : -1; };
                const auto team = [&](int k) { return slotI(0x007f1a18, k); };
                if (ea64 == 0) {
                    if (np == 2) {
                        carIcon(col(0), 40.f, 292.f, 112.f);
                        carIcon(col(1), ea7c ? 148.f : 196.f, 292.f, 112.f);
                        vsIcon(ea7c ? 108.f : 132.f, 300.f, 88.f);
                        if (ea7c) {
                            chal(kChalQuestion, 262.f, 304.f, 48.f, 48.f, 0xffffffffu);
                            chal(kChalQuestion, 262.f, 348.f, 48.f, 48.f, 0xffffffffu);
                            vsIcon(232.f, 324.f, 48.f);
                        }
                    } else if (np == 3) {
                        carIcon(col(0), 40.f, 308.f, 80.f);
                        carIcon(col(1), ea7c ? 112.f : 136.f, 308.f, 80.f);
                        carIcon(col(2), ea7c ? 184.f : 232.f, 308.f, 80.f);
                        vsIcon(ea7c ? 88.f : 100.f, 316.f, 64.f);
                        vsIcon(ea7c ? 160.f : 196.f, 316.f, 64.f);
                        if (ea7c) {
                            chal(kChalQuestion, 262.f, 316.f, 64.f, 64.f, 0xffffffffu);
                            vsIcon(232.f, 324.f, 48.f);
                        }
                    } else if (np == 4) {
                        static const float kX[4] = {40.f, 104.f, 168.f, 232.f};
                        for (int k = 0; k < 4; ++k) carIcon(col(k), kX[k], 308.f, 72.f);
                        vsIcon(72.f, 316.f, 56.f); vsIcon(136.f, 316.f, 56.f); vsIcon(200.f, 316.f, 56.f);
                    }
                } else {
                    // Team Play. Team members in slot order: team 0 = A0 A1 A2, team 1 = B0 B1 B2 (team word
                    // 0x007f1a18 + k*0x10 == 0 -> team 0), as the assignment chain 0x0043766a.. builds them.
                    if (np == 2) {
                        carIcon(col(0), 40.f, 292.f, 112.f);
                        carIcon(col(1), 196.f, 292.f, 112.f);
                        vsIcon(132.f, 300.f, 88.f);
                    } else if (np == 3) {
                        // The decomp's literal choice of the lone player (iVar13) and the pair (iVar9, iVar14).
                        int lone, p1, p2;
                        if (team(0) == 0) {
                            if (team(1) == 0) { lone = 2; p1 = 0; p2 = 1; }
                            else              { lone = 0; p1 = 1; p2 = 2; }
                        } else {
                            if (team(1) == 0) {
                                if (team(2) == 0) { lone = 0; p1 = 1; p2 = 2; }
                                else              { lone = 1; p1 = 0; p2 = 2; }
                            } else { lone = 2; p1 = 0; p2 = 1; }
                        }
                        carIcon(col(lone), 56.f, 292.f, 112.f);
                        carIcon(col(p1), 216.f, 288.f, 64.f);
                        carIcon(col(p2), 216.f, 340.f, 64.f);
                        vsIcon(144.f, 304.f, 88.f);
                    } else if (np == 4) {
                        int A[3] = {-1, -1, -1}, B[3] = {-1, -1, -1}, na = 0, nb = 0;
                        for (int k = 0; k < 4; ++k) {
                            if (team(k) == 0) { if (na < 3) A[na++] = k; }
                            else              { if (nb < 3) B[nb++] = k; }
                        }
                        if (na == 2 && nb == 2) {
                            carIcon(col(A[0]), 74.f, 296.f, 64.f);  carIcon(col(B[0]), 220.f, 296.f, 64.f);
                            carIcon(col(A[1]), 74.f, 340.f, 64.f);  carIcon(col(B[1]), 220.f, 340.f, 64.f);
                            vsIcon(127.f, 300.f, 96.f);
                        } else {
                            const int* trio = (na == 3) ? A : B;
                            const int  lone = (na == 3) ? B[0] : A[0];
                            carIcon(col(lone), 56.f, 292.f, 112.f);
                            carIcon(col(trio[0]), 202.f, 288.f, 64.f);
                            carIcon(col(trio[1]), 232.f, 316.f, 64.f);
                            carIcon(col(trio[2]), 202.f, 344.f, 64.f);
                            vsIcon(144.f, 304.f, 88.f);
                        }
                    }
                }
            } else if (gm == 2) {
                // case 2 (0x00436aa2..): 0x24 at (330,316) 0.6, 0x13a at (330,334) 0.55, 0x12a at (330,350) 0.55.
                // Not ported: the best-time string FUN_00427f00(auStack_14, 508, 350) formats DAT_007f0db4[row]
                // with two ftol results whose operands the decomp drops (FUN_004a2c48); it needs the disassembly.
                text(0x24, 330.f, 316.f, 0xffffffffu, 0.6f);
                text(0x13a, 330.f, 334.f, 0xffffffffu, 0.55f);
                text(0x12a, 330.f, 350.f, 0xffffffffu, 0.55f);
                strip = 1;
            } else if (cupMode) {
                // case 3/4/5 (0x00436b0e..): title, then the event's lines at x 326 (0x43a30000), y 334 / 350 / 366.
                int title = (gm == 3) ? 0x115 : (gm == 4) ? 0x116 : 0x117;
                if (row > 9) {
                    title = (row == 0xb) ? 0x257 : (row == 0xc) ? 0x25a : 0x254;
                    title += tier;
                }
                text(title, 326.f, 316.f, 0xffffffffu, 0.55f);
                const auto L = [&](int id334, int id350, int id366) {
                    text(id334, 326.f, 334.f, 0xffffffffu, 0.6f);
                    text(id350, 326.f, 350.f, 0xffffffffu, 0.55f);
                    if (id366 >= 0) text(id366, 326.f, 366.f, 0xffffffffu, 0.55f);
                };
                const int hi = evHi;
                int u17 = 0;
                if (hi == 0x0 || hi == 0x1 || hi == 0xc) {
                    const bool h1c = (hi == 0x1 || hi == 0xc);
                    if (evLo == 1)      L(0xec, 0x118, hi == 0x1 ? 0x121 : -1);
                    else if (evLo == 2) { if (h1c) L(0x206, 0x207, 0x208); else L(0x203, 0x204, 0x205); }
                    else                { if (h1c) L(0x209, 0x20a, 0x20b); else L(0x20c, 0x20d, 0x20e); }
                    u17 = 2;
                }
                if (hi == 0x9 || hi == 0xa) {
                    L(0xec, evLo == 1 ? 0x118 : evLo == 2 ? 0x119 : 0x11a, hi == 0xa ? 0x121 : -1);
                    u17 = 2;
                }
                if (hi == 0x2 || hi == 0x3 || hi == 0xb) { L(0x11f, 0x120, hi != 0x2 ? 0x121 : -1); u17 = 2; }
                if (hi == 0x4)      { L(0xf2, 0xf7, 0xf8); strip = 0x40000; }
                else if (hi == 0x5) { L(0xf0, 0xf5, 0xf6); strip = 0x50000; }
                else if (hi == 0x6) { L(0xef, 0xf9, 0xfa); strip = 2000; }
                else if (hi == 0x7) { L(0xee, 0xf3, 0xf4); strip = 0x70000; }
                else if (hi == 0x8) { L(0xf1, 0xfb, 0xfc); strip = 2; }   // LAB_00436cf8
                else                strip = u17;                          // 0 -> caseD_6
            }
            // Not ported: mode 10 (Quick Race, case 10 0x00436c10.. and the LAB_004382e3 mode-10 arms), which reads
            // DAT_0067ea94..DAT_0067eaac; the frontend's copies of those are not tied to the original's addresses
            // here. Mode 10 draws only the plate and divider.
            if (strip != 0) {
                // After the switch (0x00437f6f..): the player's car at (40 | 128 when uVar18 == 1, 292, 112).
                carIcon(pcol, strip == 1 ? 128.f : 40.f, 292.f, 112.f);
                if ((strip == 2 || strip == 2000) && cupMode) {
                    const int o1 = opp(1), o2 = opp(2), o3 = opp(3);
                    if (evHi == 0x9 || evHi == 0xa) {
                        // LAB_004382e3 (0x004382e3)
                        int n = (o1 != -1) ? 1 : 0;
                        if (o2 != -1) n = 2;
                        float w = 112.f;
                        if (o3 == -1) { if (n == 2) w = 64.f; else if (n == 3) w = 56.f; }
                        else          { n = 3; w = 56.f; }
                        if (o1 != -1) {
                            const float x = (n == 1) ? 196.f : (n == 2) ? 164.f : 142.f;
                            const float y = (n == 1) ? 292.f : (n == 2) ? 316.f : 320.f;
                            carIcon(o1, x, y, w);
                        }
                        if (o2 != -1) carIcon(o2, n == 2 ? 242.f : 192.f, n == 2 ? 316.f : 320.f, w);
                        if (o3 != -1) carIcon(o3, 252.f, 320.f, w);
                        if (n == 1) vsIcon(132.f, 300.f, 88.f);
                        else if (n == 2) { vsIcon(128.f, 320.f, 56.f); vsIcon(206.f, 320.f, 56.f); }
                        else if (n == 3) { vsIcon(116.f, 324.f, 48.f); vsIcon(166.f, 324.f, 48.f);
                                           vsIcon(216.f, 324.f, 48.f); }
                    } else {
                        // 0x0043837a..: cVar21 from FUN_00430670(2) / (3)
                        int n = 1;
                        if (o2 != -1) n = 2;
                        if (o3 != -1) n = 3;
                        const float w = (n == 2 || n == 3) ? 64.f : 112.f;
                        if (o1 != -1) {
                            const float x = (n == 1) ? 196.f : (n == 2) ? 216.f : 202.f;
                            const float y = (n == 1) ? 292.f : 288.f;
                            carIcon(o1, x, y, w);
                        }
                        if (o2 != -1) carIcon(o2, n == 2 ? 216.f : 232.f, n == 2 ? 340.f : 316.f, w);
                        if (o3 != -1) carIcon(o3, 202.f, 344.f, w);
                        vsIcon(132.f, 300.f, 88.f);
                        if (strip == 2000) carIcon(9, 104.f, 356.f, 48.f);   // FUN_0042fab0(9) 0x004388d6
                    }
                } else if (strip == 0x70000 || strip == 0x40000 || strip == 0x50000) {
                    // LAB_00438916: FUN_0042fab0(6 | 7 | 8) at (196,292,112), "vs" (132,300,88).
                    carIcon(strip == 0x70000 ? 6 : strip == 0x40000 ? 7 : 8, 196.f, 292.f, 112.f);
                    vsIcon(132.f, 300.f, 88.f);
                }
            }
            // caseD_6 (0x00438973..): the cup event's power-up row, five columns of DAT_007f0cb0[col + row*5]
            // (event 0x70000: column 0 id 9, column 1 id 0xb, the rest none). Placement from the Silver row-0
            // capture (log/chalsel/o_s6_m3_right.json): Powerupshadow (548 - 40*col, 372, 48) then the icon
            // (552 - 40*col, 376, 32), x step (W*col*0x28)/0x280.
            // Not ported: events 0xb0000 / 0xc0000 take the animated branch (fsin zoom, a random id from
            // DAT_005f6668 via FUN_004a2c48); nothing is drawn for them.
            if (cupMode && g_powerups_ready &&
                (evHi == 0x1 || evHi == 0xa || evHi == 0x3 || evHi == 0x7 || evHi == 0x6) && row >= 0 && row < 13) {
                const std::int32_t* const pu = reinterpret_cast<const std::int32_t*>(
                    mashed_re::Frontend::Nav_SaveSpanData() + 0x270);          // 0x007f0cb0 - 0x007f0a40
                for (int c = 0; c < 5; ++c) {
                    std::int32_t id = pu[c + row * 5];
                    if (id < 0) continue;
                    if (evHi == 0x7) id = (c == 0) ? 9 : (c == 1) ? 0xb : -1;
                    if (id < 0 || id > 22) continue;
                    const int icon = kPowerupIdToIcon[id];
                    if (icon < 0) continue;                                     // FUN_00458630 NULL
                    if (g_pushadow_ready)
                        quad(kHandlePowerupShadow, 548.f - 40.f * c, 372.f, 48.f, 48.f, 0xffffffffu);
                    quad(kHandlePowerup0 + icon, 552.f - 40.f * c, 376.f, 32.f, 32.f, 0xffffffffu);
                }
            }
            // Not ported: the rotated "Challenge Completed" / "Challenge Locked" stamp (FUN_0042ed70, ids 0xeb /
            // 0x263, 0x00438f07..) and the row > 9 reward stamp (0x253), text through the trig text path.

            // ---------------- FUN_00439210 ----------------
            // DAT_0067ed30 += DAT_007f1004 (0x00439245): the phase advances by the frame time on each frame this
            // screen draws. Port stand-in for the frame time: the DetTicks delta to the previous drawn frame, not
            // counted when the screen was not drawn in between (a gap over 0.5 s), so a re-entry continues the phase.
            static float s_ed30 = 0.f;
            static DWORD s_ed30T = 0;
            {
                const DWORD now = DetTicks();
                if (s_ed30T && now - s_ed30T < 500u) s_ed30 += static_cast<float>(now - s_ed30T) * 0.001f;
                s_ed30T = now;
            }
            const float pulse = (std::sin(s_ed30 * 10.0f) + 1.0f) * 12.0f;
            // Right panel checklists, FUN_00430760() == 0 only (0x0043930a).
            if (!cupFlow(gm) && (gm == 6 || gm == 7 || gm == 8)) {
                const auto badge = [&](bool on, int k) {         // FUN_0040bb50("check" | "lock") (520, 320+16k, 24)
                    const int  h  = on ? kHandleCheck : kHandleLock;
                    const bool rd = on ? g_check_ready : g_lock_ready;
                    if (rd) quad(h, 520.f, 320.f + 16.f * k, 24.f, 24.f, 0xffffffffu);
                };
                const int r = (row >= 0 && row < 13) ? row : 0;
                if (gm == 6) {
                    text(ea64 ? 0x140 : 0x22, 330.f, 316.f, 0xffffffffu, 0.6f);
                    text(0x56,  330.f, 334.f, 0xffffffffu, 0.6f); badge(tbl[r * 12 + 4] != 0, 0);
                    text(0x24b, 330.f, 350.f, 0xffffffffu, 0.6f); badge(tbl[r * 12 + 6] != 0, 1);
                    text(0x141, 330.f, 366.f, 0xffffffffu, 0.6f); badge(tbl[r * 12 + 7] != 0 && ea64 == 0, 2);
                } else {
                    text(gm == 7 ? 0x142 : 0x143, 330.f, 316.f, 0xffffffffu, 0.6f);
                    text(0x151, 332.f, 334.f, 0xffffffffu, 0.6f); badge(true, 0);
                    text(0x152, 332.f, 350.f, 0xffffffffu, 0.6f); badge(true, 1);
                    text(0x24b, 332.f, 366.f, 0xffffffffu, 0.6f); badge(true, 2);
                    text(0x141, 332.f, 382.f, 0xffffffffu, 0.6f); badge(true, 3);
                }
            }
            // Row predicates. FUN_00436810 (byte-matched source re/match/s08/00436810.c): cup flow -> rows with
            // column 1 (0x007f0a44) == 2 counted, the row's column 1 must be non-zero; otherwise rows with column 3
            // (0x007f0a4c) != 0 counted. FUN_0042ebe0 (rows 10..12): column 1 / 2 / 5 of rows 0..9 all non-zero and
            // the row's column 1 non-zero.
            const auto rowOk = [&](int i) -> bool {          // FUN_00436810
                if (i == 0xc) return false;
                int n = 0;
                if (cupFlow(gm)) {
                    for (int k = 0; k < 12; ++k) if (tbl[k * 12 + 1] == 2) ++n;
                    if (tbl[i * 12 + 1] == 0) return false;
                    return n >= i;
                }
                for (int k = 0; k < 12; ++k) if (tbl[k * 12 + 3] != 0) ++n;
                return n - 1 >= i;
            };
            const auto bonusOk = [&](int p) -> bool {        // FUN_0042ebe0
                const int c = (p == 10) ? 1 : (p == 11) ? 2 : (p == 12) ? 5 : -1;
                bool locked = false;
                if (c >= 0) for (int k = 0; k < 10; ++k) if (tbl[k * 12 + c] == 0) { locked = true; break; }
                return tbl[p * 12 + 1] != 0 && !locked;
            };
            const auto unlockByte = [&](int i, int m) -> bool {   // FUN_0042ef40 (0x0042ef40)
                int off;
                switch (m) {
                    case 2: case 1000: off = 0; break;
                    case 3: case 1001: off = 1; break;
                    case 4: case 1002: off = 2; break;
                    case 5: case 1005: off = 5; break;
                    case 10: case 1011: off = 0xb; break;
                    default: return false;
                }
                return vul[i * 12 + off] == 1;
            };
            int nrow = 0;
            for (int i = 0; i < 13; ++i) {
                if (i >= 10) { if (bonusOk(i)) ++nrow; }
                else if (i <= 0 || rowOk(i)) ++nrow;
            }
            float base = 118.0f;                              // [0x005cda68] 0x42ec0000
            if (nrow < 7) base = static_cast<float>(((7 - nrow) * 20) / 2) + 118.0f;
            static int s_f180 = 0;                            // DAT_0067f180
            const float top = static_cast<float>(s_f180) + base;
            {
                const int t = row * 0x16 + s_f180;            // 0x004397ae..0x004397c8
                if (t > 0x84) s_f180 -= 3;
                if (t < 0)    s_f180 += 3;
            }
            const float y0 = top - 11.0f;
            {
                const float bw = (gm == 2 || gm == 10 || gm == 6) ? 270.f : 310.f;
                const float by = static_cast<float>(row) * 22.0f + y0;
                const bool blue = row > 9;
                quad(0, 0.f, by, bw, 22.f, blue ? 0x7ff7941du : 0x7f1d94f7u);     // (f7,94,1d,a>>1) 0x00439871
                const std::uint32_t bc = blue ? 0xffb4640fu : 0xff0f64b4u;        // (b4,64,0f,a)
                quad(0, 0.f, by, bw, 2.f, bc);                                     // 0x004398bf
                quad(0, 0.f, by + 20.f, bw, 2.f, bc);                              // 0x004398db
                quad(0, bw, by, 2.f, 22.f, bc);                                    // 0x00439939
            }
            {
                // FUN_00472dc0 triangles in the shade colour, black alpha (a*0xa0)/0xff.
                const auto tri = [&](float x1, float y1, float x2, float y2, float x3, float y3) {
                    const std::uintptr_t g = *reinterpret_cast<const std::uintptr_t*>(0x007d3ff8);
                    if (!g) return;
                    float* vb = reinterpret_cast<float*>(0x00898a20);
                    const float xs[3] = {V(x1), V(x2), V(x3)}, ys[3] = {V(y1), V(y2), V(y3)};
                    const std::uint32_t z = *reinterpret_cast<const std::uint32_t*>(g + 0x18);
                    for (int k = 0; k < 3; ++k) {
                        float* p = vb + k * 7;
                        p[0] = xs[k]; p[1] = ys[k];
                        reinterpret_cast<std::uint32_t*>(p)[2] = z;
                        reinterpret_cast<std::uint32_t*>(p)[3] = 0x3f800000u;
                        reinterpret_cast<std::uint32_t*>(p)[4] = 0xa0000000u;
                    }
                    using SetSt = void(__cdecl*)(int, int);
                    using Draw  = void(__cdecl*)(int, void*, int);
                    (*reinterpret_cast<SetSt*>(g + 0x20))(1, 0);
                    (*reinterpret_cast<SetSt*>(g + 0x20))(0xc, 1);
                    (*reinterpret_cast<SetSt*>(g + 0x20))(10, 5);
                    (*reinterpret_cast<SetSt*>(g + 0x20))(0xb, 6);
                    // The original calls (+0x30)(4 = tristrip, &DAT_00898a20, 3). The bridge's Bridge_DrawPrimitive
                    // takes its vertex count from the FIRST argument (every reimpl passes 4, buf, 4), so 3 here.
                    (*reinterpret_cast<Draw*>(g + 0x30))(3, vb, 3);
                };
                if (row != 0)        tri(152.f, 96.f, 200.f, 96.f, 176.f, 72.f);
                if (row < nrow - 1)  tri(152.f, 272.f, 200.f, 272.f, 176.f, 296.f);
            }
            // First row loop (0x004399a0..): names, the Star, the row > 9 medal.
            const int m3 = (gm == 4 || gm == 5) ? 3 : gm;
            for (int i = 0, yy = 0; yy < 0x11e; yy += 0x16, ++i) {
                const float fy = static_cast<float>(yy), fa = fy + top;
                const int t = static_cast<int>(fa);
                int alpha = 0x100;
                if (t < 0x76) { int d = 0x76 - t; if (d > 0x16) d = 0x16; alpha = ((0x16 - d) * 0x100) / 0x16; }
                if (t > 0xfa) { int d = t - 0xfa; if (d > 0x16) d = 0x16; alpha = ((0x16 - d) * 0x100) / 0x16; }
                int kind = 2;
                if (yy >= 0xdc) { if (!bonusOk(i)) kind = 0; }
                else if (yy > 0 && !rowOk(i)) kind = 1;
                if (kind != 2) continue;
                const std::uint32_t txt = static_cast<std::uint32_t>((alpha * 0xff) / 0x100) << 24;
                text(i + 0x49, 64.f, fa, txt, i == row ? 0.6f : 0.58f);
                if (unlockByte(i, m3) && yy < 0xdc) {
                    const float sa = ((std::sin(s_ed30 * 8.0f) + 1.0f) * 0.33333334f + 0.333f) * 0xff;
                    const std::uint32_t a8 = static_cast<std::uint32_t>(
                        (static_cast<int>(static_cast<std::uint8_t>(static_cast<int>(sa))) * alpha) / 0x100);
                    if (g_star_ready) quad(kHandleStar, 32.f, top - 20.f + fy, 32.f, 32.f, (a8 << 24) | 0xffffffu);
                }
                if (m3 == 3 && yy > 0xc6) {
                    const float p = (i == row) ? (std::sin(s_ed30 * 8.0f) + 1.0f) * 12.0f : 0.0f;
                    // FUN_0042ee40(i + 0x3de) = 1000..1002: the medal compares at 0x0042ee6c.. test the raw
                    // param (0/1/2) and miss, then 0x0042eea7 subtracts 1000 -> BronzeCup / SilverCup / GoldCup.
                    const int s = (i >= 10 && i <= 12) ? kChalBronzeCup + (i - 10) : -1;
                    chal(s, 36.f - p * 0.5f, top - 12.f + fy - p * 0.5f, p + 20.f, p + 20.f, 0xffffffffu);
                }
            }
            // Second row loop (0x00439d4d..): the tier slots. which = 1 when f184 == FUN_00430a60(), 2 when
            // f184 == FUN_00430ab0(); pass 0 draws the other slots, pass 1 the selected one on top.
            const int vA = (gm == 2) ? 0 : cupMode ? 1 : (gm >= 6 && gm <= 9) ? 3 : (gm == 10) ? 0xb : -1;  // 0x00430a10
            const int vB = cupMode ? 2 : 0;                                                                 // 0x00430a60
            const int vC = cupMode ? 5 : 0;                                                                 // 0x00430ab0
            int which = 0;
            if (f184 == vB) which = 1;
            if (f184 == vC) which = 2;
            std::uint8_t wa = 0xff;                           // the white colour's alpha, carried across slots
            if (gm >= 2 && gm <= 10 && vA >= 0) {
                for (int i = 0, yy = 0; yy < 0x11e; yy += 0x16, ++i) {
                    if (yy >= 0xdc && !bonusOk(i)) continue;
                    int kind = 2;
                    if (yy >= 0xdc) { if (!bonusOk(i)) kind = 0; }
                    else if (yy > 0 && !rowOk(i)) kind = 1;
                    const int t = static_cast<int>(static_cast<float>(yy) + top);
                    int alpha = 0x100;
                    if (t < 0x76) { int d = 0x76 - t; if (d > 0x16) d = 0x16; alpha = ((0x16 - d) * 0x100) / 0x16; }
                    if (t > 0xfa) { int d = t - 0xfa; if (d > 0x16) d = 0x16; alpha = ((0x16 - d) * 0x100) / 0x16; }
                    int sa = 0xff >> 2;
                    if (!rowOk(i) && sa > 0x20) sa = 0x20;
                    const std::uint32_t shade = static_cast<std::uint32_t>((sa * alpha) >> 8) << 24;
                    const float rowy = static_cast<float>(i) * 22.0f + y0;
                    const auto cupSprite = [&](int k) -> int {          // FUN_0042ee40(k)
                        if (gm == 2) return kChalTimeTrial;
                        if (gm == 10) return kChalQuickRace;
                        if (gm >= 6 && gm <= 9) return (k == 0) ? -2 : -1;   // -2 = MultiPlayer
                        if (row > 9) return kChalBronzeMedal + k;
                        return kChalBronzeCup + k;
                    };
                    const auto iconFor = [&](int cell) -> int {          // FUN_004391b0(cell)
                        if (cell == 0) return kChalLock;
                        if (cell == 1 || cell == 3) return -3;           // -3 = Star
                        if (cell == 2 && cupFlow(gm) && gm != 10 && gm != 2) return kChalTick;
                        return -1;
                    };
                    const auto drawSprite = [&](int s, float x, float y, float w, std::uint32_t c) {
                        if (s == -2) { if (g_category_mp_ready) quad(kHandleCategoryMP, x, y, w, w, c); }
                        else if (s == -3) { if (g_star_ready) quad(kHandleStar, x, y, w, w, c); }
                        else chal(s, x, y, w, w, c);
                    };
                    const auto badgeFor = [&](int cell) -> int {          // FUN_0042ee00(cell): lock / dot / check
                        return cell == 0 ? 0 : cell == 1 ? 1 : cell == 2 ? 2 : -1;
                    };
                    for (int j = 0; j < 2; ++j) {
                        float sx = 220.0f;                                     // (W*0xdc)/0x280
                        const float sy = rowy;
                        for (int k = 0; k < 3; ++k) {
                            const int v = (k == 0) ? vA : (k == 1) ? vB : vC;
                            const bool drawNow = (j == 0) ? (which != k) : (which == k);
                            if (drawNow && (k == 0 || v != 0)) {
                                const int cell = tbl[i * 12 + v];
                                if (i == row) {
                                    if (k != 0 && cell == 0) wa = static_cast<std::uint8_t>(wa >> 1);
                                    const std::uint32_t wc = (static_cast<std::uint32_t>(wa) << 24) | 0xffffffu;
                                    if (f184 == v)
                                        drawSprite(cupSprite(k), sx - 11.f - pulse * 0.5f, sy - 11.f - pulse * 0.5f,
                                                   44.f + pulse, wc);
                                    else
                                        drawSprite(cupSprite(k), sx - 11.f, sy - 11.f, 44.f, wc);
                                    if (k != 0 && cell == 0) wa = static_cast<std::uint8_t>(wa << 1);
                                    const std::uint32_t wc2 = (static_cast<std::uint32_t>(wa) << 24) | 0xffffffu;
                                    if (unlockByte(i, v + 1000) || cell != 1) {
                                        const int ic = iconFor(cell);
                                        if (ic != -1) drawSprite(ic, sx, sy, 44.f, wc2);
                                    }
                                } else if (kind != 1) {
                                    const int b = badgeFor(cell);
                                    const int h = b == 0 ? kHandleLock : b == 1 ? kHandleDot : kHandleCheck;
                                    const bool rd = b == 0 ? g_lock_ready : b == 1 ? g_dot_ready : g_check_ready;
                                    if (b >= 0 && rd) quad(h, sx, sy, 22.f, 22.f, shade);
                                }
                            }
                            sx += 30.0f;                                       // (W*0x1e)/0x280
                        }
                    }
                }
            }
        }

        // --- Game Mode setup (18 MP / 24 SP): the nav item list (above) draws
        // each option row's plate + LABEL; this overlay adds the right-aligned
        // "value" text per row. The value's message id is computed from the
        // LIVE game-setup state (Nav_GameState(), edited by Nav_ConfigEditWrap
        // on LEFT/RIGHT — U-9013) via the VERBATIM FUN_0043af10 per-row switch
        // (the iStack_38==0x18 SP branch vs the MP else-branch). kFreshState
        // equals the probed jumped-to defaults (re/frida/probe_gamemode_state.py
        // 2026-06-14: ea74=1 ea7c=0 ea80=0 ea88=0 ea90=1 ea94=0 ea98=4 ea9c=2
        // eaa0=3 ea78=0), so first-entry rendering is unchanged vs the parity
        // references. Opponent names come from the local_1c msgid table in
        // FUN_0043af10; Vehicle stays the slot-0 msgid 0x104 (the slot->msgid
        // 0x5f6748 table is runtime-populated — U-8979 — so the dynamic ea94
        // mapping remains a residual, see the vehicle-preview note below).
        // Strings render through GetMenuMessage (ENGLISH.DAT) so they are the
        // real localized values (0x5b=Standard, 0xd4=Rookie, 0x104=Hammerhead,
        // 0x7c/7a/7b=Gold/Bluejay/Melon, 0x25e=One-against-all). Value right
        // edge + row Y come from the nav records so the value tracks the label.
        if ((Nav_ScreenId() == 18 || Nav_ScreenId() == 24) && g_bridge_installed) {
            const bool sp = (Nav_ScreenId() == 24);
            const auto& gs = Nav_GameState();
            const int ea74 = gs.ea74, ea7c = gs.ea7c, ea80 = gs.ea80,
                      ea88 = gs.ea88, ea90 = gs.ea90;
            const int ea98 = gs.ea98, ea9c = gs.ea9c, eaa0 = gs.eaa0,
                      ea78 = gs.ea78, eaac = gs.eaac;
            static const int local_1c[7] = {0x7f, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e};
            // (label msgid, value msgid; value -1 = action row, no value). Value
            // msgids are the VERBATIM FUN_0043af10 per-row switch (0x18 SP branch
            // for s24 / else-branch for s18) evaluated on the probed default
            // state; all confirmed against Font36.piz/ENGLISH.DAT (0x5b=Standard,
            // 0xd4=Rookie, 0x104=Hammerhead, 0x7c/7a/7b=Gold/Bluejay/Melon,
            // 0x25e=One-against-all, 0xe0=5 mins, 0x59=Off, 0xec=Battle Game).
            struct GmRow { int label; int value; };
            const GmRow s24rows[8] = {
                {0x150, -1},                                                  // Play Game
                {0x56,  ea74 == 2 ? 0x5c : ea74 == 1 ? 0x5b : 0x59},          // Power Ups
                {0xfd,  ea90 == 4 ? 0xe3 : ea90 == 3 ? 0xd2 : ea90 == 2 ? 0xd3 : 0xd4}, // Difficulty
                {0xfe,  0x104},                                               // Vehicle
                {0x100, local_1c[ea98 & 7]}, {0x101, local_1c[ea9c & 7]},     // Opp 1/2
                {0x102, local_1c[eaa0 & 7]}, {0x24d, 0x25e - (eaac ? 1 : 0)}};// Opp 3, Game Mode
            const GmRow s18rows[7] = {
                {0x150, -1},                                                  // Play Game
                {0x56,  ea74 == 2 ? 0x5c : ea74 == 1 ? 0x5b : 0x59},          // Power Ups
                {0x24c, ea80 == 2 ? 0xe2 : ea80 == 1 ? 0xe1 : 0xe0},          // Game Length
                {0x103, ea7c == 4 ? 0xe3 : ea7c == 3 ? 0xd2 : ea7c == 2 ? 0xd3 : ea7c == 1 ? 0xd4 : 0x59}, // Extra Opp
                {0xfe,  0x104},                                               // Vehicle
                {0xdb,  (ea78 ? 1 : 0) + 0x59},                               // Air Strike
                {0x24d, ea88 == 2 ? 0x141 : ea88 == 1 ? 0x24b : 0xec}};       // Game Mode
            const GmRow* rows = sp ? s24rows : s18rows;
            const int nrows = sp ? 8 : 7;
            // Row Y from the VERBATIM list layout in FUN_004325c0's settle path.
            // Every record first gets Q_ListBaseY(count, 0x1e) + 0x1e*row
            // (`mov ecx,0x1e` 0x004326bb, `imul eax,eax,0x1e` 0x004326e1, store
            // 0x004326f2). Table 0x005f7370 (s24) recomputes with 0x1c and -58
            // (0x004326f7..0x0043271c, [0x005cd900] = 58.0); table 0x005f72a0
            // (s18) keeps pitch 0x1e and takes -58 at 0x0043272e. Q_ListBaseY
            // (FUN_0042ac50): odd count 240 - ((n-1)>>1)*p, even 240 - p/2 -
            // ((n-1)>>1)*p. So s24 (8 rows) = 142 - 58 + 28r = 84 + 28r and s18
            // (7 rows) = 150 - 58 + 30r = 92 + 30r. Matches the original's pens
            // (s18 y 92..272, s24 84..280). s18 was 98 + 28r here before.
            const float y0 = sp ? 84.0f : 92.0f, pitch = sp ? 28.0f : 30.0f;
            // Row plates: the original draws these rows through its generic
            // record path FUN_0043c5b0 (the same one the list rows above port),
            // which picks a narrower plate for these two tables. All literals:
            //   y = rec.y - 13.0 + 1.0   0x0043c766 fsub [0x005cd8d8] (13.0),
            //                            0x0043c77e fadd [0x005cc320] (1.0)
            //   x 60.0                   0x0043c7a1 (0x42700000)
            //   table 0x5f72a0 (s18) / 0x5f7370 (s24), 0x0043c78b..0x0043c7b0:
            //     solid w 166.0 (0x43260000 @0x0043c7e3), fade x 226.0
            //     (0x43620000 @0x0043c7f3), fade w 84.0 (0x42a80000 @0x0043c7eb)
            //     (the other tables take 210 / 270 / 100, 0x0043c7c9..0x0043c7d9)
            //   h 26.0                   0x0043c80c (0x41d00000)
            //   borders only when h > 2.0 (0x0043cd0a / 0x0043cf35), each 2.0
            //   thick (0x40000000 @0x0043cd43 / 0x0043cf6b): top at y, bottom at
            //   y + ftol(h) - 2 (0x0043cd86 / 0x0043cfb6), left at x - 2.0
            //   (0x0043cdfb / 0x0043d02b), w 2.0, h ftol(h) (0x0043ce05).
            // Settled plates in the original draw list (dl_orig18/24.json,
            // verify/scr19_parity_20261012/text2/) sit at x 60..226..310, tops
            // 80 + 30r (s18) / 72 + 28r (s24). The old 62.5 / 169 + 81 / 1 px
            // values were fitted to backbuffer ink and put each plate 1 px high.
            const float plateX = 60.0f, plateSolidW = 166.0f;
            const float plateFadeX = 226.0f, plateFadeW = 84.0f;
            const float plateH = 26.0f, bt = 2.0f * kVScale;
            // FUN_0043af10's value column. Per row, 0x0043b0fd..0x0043b17c:
            //   A = W * 0.484375  ([0x005cda78] 0x3ef80000, 0x0043b10d)
            //   ay = H * (y - 6.0) * 0.00208333344  ([0x005cd0a0] 6.0,
            //        [0x005cc560] 0x3b088889, 0x0043b12b..0x0043b139)
            //   aw = W * 0.01875  ([0x005cda74] 0x3c99999a, 0x0043b14d)
            //   ah = H * 0.025    ([0x005cc9a4] 0x3ccccccd, 0x0043b176)
            // W / H are the screen-dim words [0x0067ea54] / [0x0067ea56]
            // (FUN_0042b8b0 / FUN_0042b8c0), 640 x 480 on the parity frame:
            // the original's own quads put the right arrow at x 310 = A.
            // The value is right-aligned at x = (A - 1.0) / W * 640.0
            // (0x0043b4f2..0x0043b520 s18, 0x0043b2f4..0x0043b322 s24) = 309.0,
            // the 0x439a8000 the s18 capture passes. The label is the record's
            // own x, 0x42800000 = 64.0 (FUN_0043c5b0 arg [esi-0x14], 0x0043cc68;
            // orig_frame18.json raw). The old 66 / 312.5 were ink fits.
            auto bitsF = [](std::uint32_t b) { float f; std::memcpy(&f, &b, 4); return f; };
            const float kScrW = 640.0f, kScrH = 480.0f;
            const float colA = kScrW * bitsF(0x3ef80000u);                    // 310.0
            const float arrW = kScrW * bitsF(0x3c99999au);                    // 12.0
            const float arrH = kScrH * bitsF(0x3ccccccdu);                    // 12.0
            const float labelX = 64.0f;
            const float valRight = ((colA - 1.0f) / kScrW) * 640.0f;          // 309.0
            std::uint32_t uvf[4] = {0u, 0u, 0x3f800000u, 0x3f800000u};
            // Right arrow: u mirrored, (0x3f7ff972, 0) .. (0, 1.0), pushed at
            // 0x0043b3bb..0x0043b3c6 (s18) / 0x0043b1de..0x0043b1e9 (s24).
            std::uint32_t uvr[4] = {0x3f7ff972u, 0u, 0u, 0x3f800000u};
            // Selected row follows the live nav cursor (fresh entry = 0, same
            // as the parity references).
            const int selRow = (Nav_Cursor() >= 0) ? Nav_Cursor() : 0;
            for (int r = 0; r < nrows; ++r) {
                const float cy = y0 + r * pitch;                 // row centre (virtual)
                const float pt = (cy - 13.0f + 1.0f) * kVScale;  // plate top, 0x0043c766..0x0043c77e
                const float px = plateX * kVScale;
                // Fill bytes f0 6e 14 a0 (selected, 0x0043cef5..0x0043cf04) /
                // the idle record colour, passed packed as the generic path does.
                const std::uint32_t fill = (r == selRow) ? 0xa0146ef0u   // selected = orange
                                                         : 0x40f8d0e8u;  // idle = blue
                // Solid body, then the right-hand alpha fade — same construction
                // as the generic list-row path above (solid HudIm2DQuad + a
                // HudIm2DQuadCorners band whose right corners drop alpha to 0).
                // [UNCERTAIN] peak brightness still disagrees: the original's
                // selected plate maxes at R=176, ours at R=151 (this fill's
                // 0xa0 on f06e14). 176 implies an effective alpha of 0xbb, which
                // CANNOT come from FUN_0042f8d0's alpha>>1 (0x0042f8e7) since
                // that would need a caller alpha of 0x176. A double-blend of two
                // 0x7f plates predicts R=179.6, close to 176 but not exact, and
                // no ASM is cited for a second draw here. Left at 0xa0 rather
                // than tuned to hit 176 — the gap is real and unexplained.
                const float psw = plateSolidW * kVScale;
                const float pfx = plateFadeX  * kVScale;
                const float pfw = plateFadeW  * kVScale;
                const std::uint32_t fill0 = fill & 0x00ffffffu;
                // Border: selected b4 50 10 ff (0x0043cf3e..0x0043cf4f), idle
                // 13 15 50 (0x0043cd13..0x0043cd1d) at alpha 0xff, which
                // FUN_0042aad0 (0x0042aad0: byte [eax+3] = 0x30) drops to 0x30
                // on a row whose avail slot reads 0 (0x0043ccaf..0x0043ccbd).
                const bool rowOffPlate = !Nav_ItemEnabled(r);
                const std::uint32_t bord  = (r == selRow) ? 0xff1050b4u
                                          : rowOffPlate   ? 0x30501513u
                                                          : 0xff501513u;
                const std::uint32_t bord0 = bord & 0x00ffffffu;
                const float ph = plateH * kVScale;
                HudIm2DQuad(0, px, pt, psw, ph, fill, uvf);
                HudIm2DQuadCorners(0, pfx, pt, pfw, ph,
                                   fill, fill0, fill, fill0, uvf);
                HudIm2DQuad(0, px, pt, psw, bt, bord, uvf);
                HudIm2DQuadCorners(0, pfx, pt, pfw, bt,
                                   bord, bord0, bord, bord0, uvf);
                HudIm2DQuad(0, px, pt + ph - bt, psw, bt, bord, uvf);
                HudIm2DQuadCorners(0, pfx, pt + ph - bt, pfw, bt,
                                   bord, bord0, bord, bord0, uvf);
                HudIm2DQuad(0, px - 2.0f * kVScale, pt, bt, ph, bord, uvf);  // left, 0x0043ce19 / 0x0043d049
                // Selected row: the "Button" cap (0x005cda7c) through
                // FUN_004739f0 (0x0043d0b0) at x - 2.0 - 13.0 (0x0043d02b,
                // 0x0043d063), w 13.0 (0x41500000 @0x0043d08b), plate height.
                // Same sprite and u0 crop as the list-row path's Button above;
                // the original passes the full 0..1 UV.
                if (r == selRow && g_menu_badge_ready) {
                    std::uint32_t uv_badge[4] = {
                        0x3e000000u /*0.125*/, 0u, 0x3f800000u, 0x3f800000u };
                    HudIm2DQuad(kHandleMenuBadge, (plateX - 2.0f - 13.0f) * kVScale, pt,
                                13.0f * kVScale, ph, bord, uv_badge);
                }
                if (!g_font.ready()) continue;
                // The SELECTED row's label is drawn larger than the idle rows
                // (earlier ink fit: 0.776 selected, 0.6 idle, from cap heights on
                // the 1024x768 capture).
                // Mechanism now read: the label goes through the record draw at
                // 0x0043d145..0x0043d15f, whose scale arg is the record's own
                // [esi-0x18] (+0x14 scale). The original's settled s18 AND s24
                // frames pass 0x3f4ccccd (0.8) on the cursor row and 0x3f147ae1
                // (0.58) on the rest (call args at ret 0x0043d164 / 0x0043d10c,
                // verify/scr19_parity_20261012/scr32_texty_recheck/
                // orig_frame{18,24}.json). 0.8 is the record init value
                // (MenuNavSM.cpp, 0x3f4ccccd). The 0.776 / 0.6 pair was an ink fit.
                const float labCell =
                    ((r == selRow) ? 0.8f : 0.58f) * 0.0708f * 480.f * kVScale;
                // DISABLED rows draw BLACK AT ALPHA 0x30, not full black. This
                // block previously ignored availability entirely and drew every
                // label/value at 0xff000000, so nothing ever greyed here.
                // MEASURED on the original at screen 18 (Frida, arg3 of
                // 0x00427e00 is the colour): greyed rows come through as
                // 0x30000000 against 0xff000000 for the rest, and the avail
                // array for that screen -- found by scanning 0x0067ec00..+0x600
                // for the pattern rather than trusting an offset -- sits at
                // 0x0067edc4 reading [1,1,1,0,1,1,0]. Zeros at rows 3 and 6,
                // exactly the two rows that render grey.
                // CORRECTS my own earlier claim that this was NOT the avail
                // path: that came from probing 0x0067ed84 with no depth offset,
                // i.e. the depth-0 slot, which is trivially all ones.
                // Disabled rows: the LABEL and the VALUE use DIFFERENT alphas.
                // Traced on the original at s18 by hooking both draw entries and
                // keying on the row Y (keying on X collapses the row-6 label into
                // the screen title, which is what hid this the first time):
                //   labels  FUN_00428140   y182 0x103 -> 80000000
                //                          y272 0x24d -> 80000000   (rest ff000000)
                //   values  FUN_00427e00   y182 0x59  -> 30000000
                //                          y272 0xec  -> 30000000   (rest ff000000)
                // So greyed label = alpha 0x80, greyed value = alpha 0x30, and it
                // is perfectly consistent across both greyed rows. We used
                // 0x30000000 for BOTH, which left our labels twice as faint as
                // the original's.
                // RETRACTS the "original uses two dim levels per row" note I put
                // here earlier: that came from a contrast measurement over a fixed
                // x66..190 window, in which "Extra Opponents" overflows and "Game
                // Mode" does not, so the two rows sampled different glyph
                // fractions. There is ONE label level and ONE value level.
                const bool rowOff = !Nav_ItemEnabled(r);
                const std::uint32_t labInk = rowOff ? 0x80000000u : 0xff000000u;
                wchar_t lab[64];
                if (GetMenuMessage(rows[r].label, lab, 64) > 0)
                    DrawMashedString(lab, labelX * kVScale, cy * kVScale, labCell,
                                     labInk, /*anchor_left*/ true);
            }
            // Draw order below follows the original frame, read from the bytes
            // (text3, verify/scr19_parity_20261012/text3/):
            //   FUN_0043c5b0's record loop 0x0043c730..0x0043d266 draws every
            //   record's plate, borders, Button and label (the loop above), then
            //   0x0043d26c calls FUN_0043bf30, which calls FUN_0043af10 at
            //   0x0043bf63 when [0x0067e7f0] != 0. FUN_0043af10 first calls
            //   FUN_004368e0 at 0x0043af8e (preview frame 0x00436921, panel box
            //   0x00436991, divider 0x004369d3, then the car icons 0x00438144.. and
            //   "vs" 0x00438242.. through the jump table at 0x00436a9b), and only
            //   then runs the per-row value/arrow loop (0x0043b1bc..), the
            //   power-up row (0x0043b9c3..) and the vehicle sprite (0x0043bcf3).
            // The standalone drew each row's value and arrows inside the plate
            // loop and the vehicle sprite before the panel. Same draws, same
            // arguments, moved into that order.
            // FUN_004368e0's alpha byte is [0x0067e7f4] (pushed at 0x0043af87..
            // 0x0043af8d). Its writer 0x0043c206..0x0043c23a ramps it from
            // [0x0067e840] while [0x0067e7f0] is 1 or 2 and otherwise stores bl.
            // The settled capture has the panel at 0xaa = 2*0xff/3, so a = 0xff
            // there. The ramp is not modelled, as for the rest of this overlay.
            const int ovA = 0xff;
            // Preview frame, FUN_0042e8b0 at 0x00436921 (text4).
            DrawPreviewFrame(ovA);
            // Panel box, FUN_00472c60(32, 300, 576, 96, colour) at 0x00436991:
            // x 0x42000000 (0x00436974), y 0x43960000 (0x00436968), w 0x44100000
            // (0x0043695b), h 0x42c00000 (0x0043694e); colour bytes 0,0,0 and
            // alpha (2a)/3 (0x00436926..0x00436944, 0x55555556 multiply).
            HudIm2DQuad(0, 32.0f * kVScale, 300.0f * kVScale, 576.0f * kVScale,
                        96.0f * kVScale,
                        static_cast<std::uint32_t>((2 * ovA) / 3) << 24, uvf);
            // 4 red-devil "vs" car icons + separator at the bottom-left (the
            // FUN_004368e0 active-player car row; all car0/red at the default).
            // Geometry RE-MEASURED from the 1024x768 capture (kVScale 1.6). The
            // s24 and s18 icon-row regions are byte-identical, so one set of
            // constants serves both. Mask R>185,G<55,B<55 (excludes the plate,
            // which is (120,52,8) on the original).
            //   original  4 icons, each ~70x96 dev, x 77/179/282/384, y 498..595
            //   ours      4 icons, each ~53x78 dev, x 88/189/290/391, y 505..583
            // Ratio ours/orig 0.754 w, 0.811 h -- NOT the ~2.0 factor the s15
            // player icon needed, so that fix does NOT generalise here.
            // Two independent solves agree: red-bbox transfer gives w=71.92
            // (sd 0.68) and H=72.13 virtual; an IoU fit over anisotropic scale
            // with FFT alignment gives sx=1.330, sy=1.250 -> 54*1.330=71.82 and
            // 58*1.250=72.50. Pitch measured 63.83..64.02 -> 64.
            // [UNCERTAIN] y: the red-bbox transfer solves 307.21 but the
            // separator's hard edge solves 308.13, and the two do not overlap
            // within their 1px quantisation bands. 308 is taken from the
            // separator, which is an untextured quad with no sprite-alpha
            // ambiguity. [UNCERTAIN] 72x72 being square is consistent with the
            // measurements (w 71.92+-0.68, h 72.13) but is not demonstrated.
            // Image-derived only -- no disassembly was read for these values.
            // "vs" between adjacent car icons, 3 for 4 cars, drawn after the cars.
            // Divider, FUN_00472c60(319.0, 308, 2, 80, colour) at 0x004369d3:
            // x 0x439f8000 (0x004369c5), y 0x439a0000 (0x004369b9), w 0x40000000
            // (0x004369ac), h 0x42a00000 (0x0043699f), colour ff,ff,ff,a
            // (0x00436996). Was 319.5 from an ink measurement.
            // Drawn before the car icons: FUN_004368e0 draws its divider
            // ahead of the jump table (0x00436a9b) that reaches the
            // car icons (0x00438144..) and "vs" (0x00438242..).
            HudIm2DQuad(0, 319.0f * kVScale, 308.0f * kVScale,
                        2.0f * kVScale, 80.0f * kVScale,
                        (static_cast<std::uint32_t>(ovA) << 24) | 0xffffffu, uvf);
            for (int c = 0; c < 4; ++c)
                HudIm2DQuad(kHandleCar0, (40.0f + c * 64.0f) * kVScale,
                            308.0f * kVScale, 72.0f * kVScale, 72.0f * kVScale,
                            0xffffffffu, uvf);
            if (g_vs_ready) {
                // FUN_004739f0(FUN_0040bb90("vs" 0x005cda30), x, 316, 56, 56,
                // colour, u 0..1, v 0..1, 1, 1) at 0x00438242 / 0x00438275 /
                // 0x004382a8: x 0x42900000 (72, 0x00438203), 0x43080000 (136,
                // 0x00438261), 0x43480000 (200, 0x0043829a); y 0x439e0000
                // (0x0043820b); w = h = 0x42600000 (0x004381ee / 0x004381fb).
                // Replaces the ink-fitted 63x63 centred at 104.5 + 64c, 340.5.
                static const float kVsX[3] = {72.0f, 136.0f, 200.0f};
                for (int c = 0; c < 3; ++c)
                    HudIm2DQuad(kHandleVs, kVsX[c] * kVScale, 316.0f * kVScale,
                                56.0f * kVScale, 56.0f * kVScale, 0xffffffffu, uvf);
            }
            // Per-row values and arrows, FUN_0043af10's row loop (0x0043b1bc..),
            // after FUN_004368e0 returns (0x0043af8e).
            // Value scale is a literal push: 0x3f051eb8 (0.52) on s18 at
            // 0x0043b502 (call 0x00427e00 ret 0x0043b529), 0x3f147ae1 (0.58)
            // on s24 at 0x0043b304 (ret 0x0043b32b). The same constant feeds
            // the arrow call FUN_004282a0 right after each (0x0043b529 /
            // 0x0043b32b), so the arrow measures with it too.
            const float valScale = sp ? 0.58f : 0.52f;
            const float valCell = valScale * 0.0708f * 480.f * kVScale;
            for (int r = 0; r < nrows && g_font.ready(); ++r) {
                if (rows[r].value < 0) continue;
                const float cy = y0 + r * pitch;                 // row centre (virtual)
                // Disabled value ink 0x30, see the label note in the loop above.
                const std::uint32_t valInk = !Nav_ItemEnabled(r) ? 0x30000000u : 0xff000000u;
                // Two "Arrow" sprites (0x005cd828, BADGES.TXD kHandleMenuArrow)
                // per value row, in the value's colour (edi: the same dword
                // the value text gets). Order as in FUN_0043af10: right arrow,
                // value, left arrow. s24 row 3 draws both only when
                // FUN_00430830(1) != 0 (0x0043b186..0x0043b199 and
                // 0x0043b35f..0x0043b388); s18 has no such test.
                const bool arrows = g_menu_arrow_ready &&
                    !(sp && r == 3 &&
                      SplitScreenArrowsLocked());
                const float ay = (kScrH * (cy - 6.0f)) * bitsF(0x3b088889u);
                // Right arrow: FUN_004739f0("Arrow", A, ay, aw, ah, colour,
                // mirrored u) at 0x0043b3d5 (s18) / 0x0043b1f8 (s24).
                if (arrows)
                    HudIm2DQuad(kHandleMenuArrow, colA * kVScale, ay * kVScale,
                                arrW * kVScale, arrH * kVScale, valInk, uvr);
                wchar_t val[64];
                if (GetMenuMessage(rows[r].value, val, 64) > 0)
                    DrawMashedString(val, valRight * kVScale, cy * kVScale, valCell,
                                     valInk, false, 1.0f, /*anchor_right*/ true);
                // Left arrow: FUN_00473870("Arrow", x, ay, aw, ah, colour, 1)
                // at 0x0043b590, x from the value's measured width at the
                // scale it is drawn at (0x0043b529 / 0x0043b32b):
                //   w = _ftol2(FUN_004282a0(id, s))       0x0043b537 (0x004a2c48 truncates)
                //   D = (W * (w + 0x12)) / 640            0x0043b53e..0x0043b55f
                //       (0x66666667 multiply, sar 8, sign fix = int division)
                //   x = (A - D) + 2.0                     0x0043b568..0x0043b573 ([0x005cc574])
                // Same at 0x0043b339..0x0043b372 on s24. The old x
                // (valRight - MeasureMashedString(val, 0.6 cell) - 12.5 - 3)
                // was fitted on orig_s24 ink and measured the value at 0.6.
                if (arrows) {
                    const int mw = static_cast<int>(
                        MeasureMenuMessage(rows[r].value, valScale));
                    const int d  = static_cast<int>(kScrW) * (mw + 0x12) / 640;
                    const float ax = (colA - static_cast<float>(d)) + 2.0f;
                    HudIm2DQuad(kHandleMenuArrow, ax * kVScale, ay * kVScale,
                                arrW * kVScale, arrH * kVScale, valInk, uvf);
                }
            }
            // --- power-up preview row, bottom right. VERBATIM against the
            // original's own table rather than a hardcoded set.
            // The original's loop (inside FUN_0043af10) is:
            //   0x0043b9c3  cmp dword ptr [0x67ea74], 1   ; Standard only
            //   0x0043b9da  jne 0x43be4a                  ; Off / Chaos branch
            //   0x0043b9e5  add edx, ecx                  ; edx = esi + edi*5
            //   0x0043b9e7  mov eax, [edx*4 + 0x7f0cb0]   ; the LIST
            //   0x0043b9ee  cmp eax, -1 / jle             ; -1 -> skip slot
            //   0x0043b9f8  call 0x458630                 ; id -> sprite
            //   0x0043bbf7  cmp esi, 5                    ; five columns
            // so: int32[row][5] at 0x007f0cb0, row from DAT_0067f17c, -1 empty.
            // Read live on the original at s24 (row selector 0):
            //   row0 [9,19,12,7,-1]  row1 [9,19,12,7,11]
            //   row2 [9,18,12,7,11]  row3 [9,17,16,19,7]
            // The table lives INSIDE the save span (0x007f0a40..0x007f0f60) at
            // +0x270, so our restored span carries it; DAT_0067f17c sits outside
            // the span and is 0 on both sides.
            // X law: the original fills RIGHT-TO-LEFT -- esi 0..3 drew ids
            // 9/19/12/7 at x 562/524/486/448, i.e. x = 562 - col*38. Icon 32x32,
            // pitch 38, y 376 virtual, all confirmed at 1024x768 AND 640x480.
            // GATE: ea74 must be 1. Off (0) draws nothing, and Chaos (2) is
            // RANDOMISED -- two captures gave [depthcharge,oil,depthcharge] and
            // [machinegun,machinegun,depthcharge], with the table unchanged, so
            // Chaos is generated in the 0x0043be4a branch. Drawing the table
            // under Chaos would be a fixed answer to a random question.
            // [UNCERTAIN] the Chaos branch is not ported.
            if (g_powerups_ready && gs.ea74 == 1) {
                // Read the span MODEL, not the literal address. Our port does
                // NOT mirror the save span back to 0x007f0a40..0x007f0f60 --
                // Nav_GameStateLoadSave copies it into a private g_save_span
                // ("stands in for live 0x007f0a40", MenuNavSM.cpp:1386) exposed
                // as Nav_SaveSpanData(). Reading 0x007f0cb0 directly returned
                // zeroed .bss, every id resolved to 0 -> kPowerupIdToIcon[0] =
                // -1, and nothing drew. Table offset = 0x007f0cb0 - 0x007f0a40.
                const std::int32_t* const puTable =
                    reinterpret_cast<const std::int32_t*>(
                        mashed_re::Frontend::Nav_SaveSpanData() + 0x270);
                // Row selector is OUTSIDE the span (0x0067f17c < 0x007f0a40) and
                // measured 0 on the original at s24; our .bss default is 0 too.
                const int puRow = 0;
                const float pz = 32.0f * kVScale;
                if (puRow >= 0 && puRow < 4) {
                    for (int col = 0; col < 5; ++col) {
                        const std::int32_t id = puTable[puRow * 5 + col];
                        if (id < 0 || id > 22) continue;          // -1 terminator
                        const int icon = kPowerupIdToIcon[id];
                        if (icon < 0) continue;                   // NULL sprite
                        // Frame first, under the same id/sprite gates
                        // (0x0043b9ee, 0x0043ba0c): FUN_00473870(
                        // FUN_0040bb90("Powerupshadow"), x, y, w, h, colour, 0)
                        // at 0x0043bae9. In Standard the zoom [esp+0x1c] is 0
                        // (0x0043b9fd), so 0x0043ba12..0x0043bacb give
                        //   x = W*0.878125 [0x005cda70] - (W*col*0x26)/640 - 4.0
                        //   y = H*0.783333 [0x005cda1c] - 4.0 [0x005cc35c]
                        //   w = W*0.075 [0x005cd988], h = H*0.1 [0x005cc56c]
                        // = (558 - 38*col, 372, 48, 48) at 640x480. Last arg 0 =
                        // point filter (render state 9 = 1, FUN_00473870).
                        if (g_pushadow_ready)
                            HudIm2DQuad(kHandlePowerupShadow,
                                        (558.0f - col * 38.0f) * kVScale,
                                        372.0f * kVScale, 48.0f * kVScale,
                                        48.0f * kVScale, 0xffffffffu, uvf);
                        HudIm2DQuad(kHandlePowerup0 + icon,
                                    (562.0f - col * 38.0f) * kVScale,
                                    376.0f * kVScale, pz, pz, 0xffffffffu, uvf);
                    }
                }
            }
            // Selected vehicle preview (center-right): the "car<N>" render incl.
            // its "<NAME> V8" caption. Default slot -> Hammerhead = car1
            // (kHandleVehPrev0).
            // [residual: the dynamic vehicle->sprite index needs the runtime
            // 0x5f6748 table / FUN_0042a980; default shows car1.]
            // Last quad of the frame, after the power-up row (0x0043b9c3..
            // 0x0043bbea): FUN_004739f0(FUN_0040bb70(car name), 456, 144, 152,
            // 152, colour, u 0..1, v 0..1, 1, 0) at 0x0043bc77 (s24, table
            // 0x5f7370) / 0x0043bcf3 (s18, table 0x5f72a0). x 0x43e40000, y
            // 0x43100000, w = h 0x43180000. Was 458, 147, 145x141 from an ink
            // measurement. The last arg 0 selects the point filter (render state
            // 9 = 1), set on these handles at load.
            if (g_vehprev_ready)
                HudIm2DQuad(kHandleVehPrev0, 456.0f * kVScale, 144.0f * kVScale,
                            152.0f * kVScale, 152.0f * kVScale, 0xffffffffu, uvf);
        }

        // --- bottom prompt strip: F4 CLOSED 2026-06-11. FUN_00432b30 is now
        // VERBATIM-ported in MenuNavSM.cpp (PromptStripAppend; jump tables from
        // binary dwords 0x433060/0x433088..178; C4 twin diff GREEN 264/264) and
        // its rows are appended to g_records by the Nav() Phase-7 call sites.
        // The rows render in the record walk above under the bit-verified
        // prim/sec type rule — nothing left to draw here. (The 2026-06-10
        // "Français" misrender was the 0xff080000 SCREEN-KIND code being
        // decoded as a string id; the kind now indexes the ported key tables
        // exactly as the original does.)
    }

    // MASHED logo (Font36.piz/MASHEDNEWLOGO.PNG) — FUN_00428760 sprite pipe,
    // drawn at virtual (80, 80, 480x240) full-white, after the menu loop.
    // TITLE ONLY (clean-baseline correction 2026-06-12): the frame dispatcher
    // FUN_00492e90 calls the title layer FUN_00403050 (logo + press-button)
    // iff the current screen global DAT_0067ecb0 == 0x21 — the title IS nav
    // screen 33. The earlier "logo draws on menu screens too" conclusion came
    // from a POLLUTED capture: the synthetic nav-push left DAT_0067ecb0 at
    // 0x21, so the title layer kept compositing over the pushed menu. The
    // clean baseline (harness fix + verify/orig_backbuffer_f2100.bmp) shows
    // NO logo at settled scr1. Our phase 1 == the title (screen 33).
    if (g_frontend_phase == 1 &&
        g_bridge_installed && g_menu_logo_ready && g_menu_logo_w > 0 && g_menu_logo_h > 0) {
        HudIm2DQuad(kHandleMenuLogo, 80.f * kVScale, 80.f * kVScale,
                    480.f * kVScale, 240.f * kVScale, 0xffffffffu, uv_full);
    }

    // B15: prove the RW Im2D -> D3D9 bridge by drawing through MASHED's actual
    // C3 HudIm2DQuad reimpl. One untextured semi-transparent quad (top-left) and
    // one textured quad (the title texture, bottom-right) — both submitted via
    // the fake RW device at *(0x007d3ff8).
    if constexpr (kBridgeDemo) {
        if (g_bridge_installed) {
            // Full-texture UV [0,0]..[1,1] as float32 bit patterns.
            std::uint32_t uv_full[4] = { 0x00000000u, 0x00000000u,
                                         0x3f800000u, 0x3f800000u };
            // Untextured: bright semi-transparent magenta rectangle, top-left.
            HudIm2DQuad(0, 40.f, 40.f, 220.f, 140.f, 0x80ff20ffu, uv_full);
            // Textured: the title texture (registered under kBridgeTitleHandle),
            // bottom-right, opaque white modulate.
            if (g_atlas_slot_count > 0) {
                HudIm2DQuad(kBridgeTitleHandle, 520.f, 380.f, 200.f, 180.f,
                            0xffffffffu, uv_full);
            }
        }
    }

    // #8 confirm-dialog modal (VERBATIM layout from FUN_00433f40, pool0 decomp
    // 2026-06-12): drawn on top of the frozen menu when active. Three stacked
    // panels (black top 130,120,380x42 / dark-gray 0x202020 body 130,162,380x166
    // / black bottom 130,328,380x32) + white border, title 'MASHED' (id 0x41)
    // @140,142 scale 0.8, body text centered, button (id) @140,345 scale 0.4.
    // Alpha fades in (DAT_0067eab8 ramp). Coords virtual 640x480 -> x1.25.
    if (g_bridge_installed && g_modal_step != 0) {
        // Fade IN normally; fade OUT during a modal->modal transition.
        if (g_modal_fadeout) {
            g_modal_alpha -= 0x11;
            if (g_modal_alpha <= 0) {
                // The loading modal has fully unloaded — now load the next one
                // (it fades in from 0), giving the brief two-modal animation the
                // original shows between "Loading saved game data." and "Load
                // Successful." (user 2026-06-14).
                g_modal_alpha = 0; g_modal_fadeout = false;
                ModalGo(11); g_boot_loadsuccess = true;
                g_modal_timer_ms = DetTicks();
            }
        } else if (g_modal_alpha < 0xff) {
            g_modal_alpha += 0x11; if (g_modal_alpha > 0xff) g_modal_alpha = 0xff;
        }
        // #18/#19: the 'Saving game data.' step auto-advances to 'Save successful.'
        if (g_modal_step == 21 && g_modal_timer_ms != 0 &&
            DetTicks() - g_modal_timer_ms > 800u) {
            ModalGo(22); g_modal_alpha = 0xff;
        }
        // Loading modal (step 30) shows ~800ms, then FADES OUT; once unloaded the
        // "Load Successful." modal fades IN (handled in the fadeout branch above).
        if (g_modal_step == 30 && !g_modal_fadeout && g_modal_timer_ms != 0 &&
            DetTicks() - g_modal_timer_ms > 800u) {
            g_modal_fadeout = true;
        }
        // Boot "Load Successful." holds until confirm (UpdateMenuSelection, step
        // 11; FUN_0043d7c0 case 0xb). It used to auto-dismiss after 1.1 s here,
        // which the original never does (playtest 2026-11-22).
        const std::uint32_t A = static_cast<std::uint32_t>(g_modal_alpha) << 24;
        const float S = kVScale;
        std::uint32_t uvf[4] = { 0u, 0u, 0x3f800000u, 0x3f800000u };
        // #8: DARKEN the rest of the UI behind the modal (full-screen black at
        // ~65% of the fade alpha) so the dialog reads as modal.
        const std::uint32_t dimA =
            (static_cast<std::uint32_t>(g_modal_alpha * 0xa6 / 0xff) << 24);
        HudIm2DQuad(0, 0.f, 0.f, 640.f, 480.f, dimA, uvf);
        // VERBATIM FUN_00433f40 layout: 3 panels (FUN_0042c010) — black top
        // 130,120,380x42 / gray 0x202020 body 130,162,380x166 / black bottom
        // 130,328,380x32; then SIX white border lines (FUN_0042c090): 4
        // horizontal at y=120/162/328/360 + 2 vertical at x=130/510 (the
        // y=162 & y=328 dividers between bars were missing). Title id 0x41
        // WHITE; body + buttons LIGHT-GRAY 0xdcdcdc; all LEFT-aligned (align 0).
        HudIm2DQuad(0, 130.f*S, 120.f*S, 380.f*S, 42.f*S,  A | 0x000000u, uvf); // top black
        HudIm2DQuad(0, 130.f*S, 162.f*S, 380.f*S, 166.f*S, A | 0x202020u, uvf); // body gray
        HudIm2DQuad(0, 130.f*S, 328.f*S, 380.f*S, 32.f*S,  A | 0x000000u, uvf); // bottom black
        const std::uint32_t W = A | 0xffffffu;
        const float t = 1.5f*S, lx0 = 130.f*S, rx0 = 510.f*S, lw = 380.f*S;
        auto hline = [&](float y){ HudIm2DQuad(0, lx0, y*S, lw, t, W, uvf); };
        hline(120.f); hline(162.f); hline(328.f); hline(360.f);          // 4 H lines
        HudIm2DQuad(0, lx0, 120.f*S, t, 240.f*S, W, uvf);                 // left V
        HudIm2DQuad(0, rx0, 120.f*S, t, 240.f*S, W, uvf);                 // right V
        if (g_font.ready()) {
            const std::uint32_t kBody = A | 0xdcdcdcu;     // local_218
            wchar_t tt[64];
            if (GetMenuMessage(0x41, tt, 64) > 0)       // title "MASHED", white, left
                DrawMashedString(tt, 140.f*S, 142.f*S, 0.8f*0.0708f*480.f*S, W, true);
            // Body: word-wrapped, left-anchored at x=140 (FUN_004278d0 draws
            // into the rect from the panel's left edge).
            wchar_t bt[160];
            if (GetMenuMessage(g_modal_body_id, bt, 160) > 0) {
                const float bh2 = 0.6f*0.0708f*480.f*S;
                DrawWrappedLeft(bt, 140.f*S, 195.f*S, bh2, bh2 + 6.f*S, kBody, 36);
            }
            // Buttons (FUN_00427e00 align 0 = LEFT): Continue at (140,345);
            // Yes (140,345) + No (270,345) for confirm steps. scale 0.55.
            const float byb = 345.f*S, bhh = 0.55f*0.0708f*480.f*S;
            if (g_modal_yesno) {
                wchar_t y1[32], n1[32];
                if (GetMenuMessage(0x2e, y1, 32) > 0)   // "(glyph) Yes"
                    DrawMashedString(y1, 140.f*S, byb, bhh, kBody, true, 1.0f, false, 0xff10ec00u);
                if (GetMenuMessage(0x2f, n1, 32) > 0)   // "(glyph) No"
                    DrawMashedString(n1, 270.f*S, byb, bhh, kBody, true, 1.0f, false, 0xff10ec00u);
            } else {
                wchar_t cb[48];
                if (GetMenuMessage(g_modal_button_id, cb, 48) > 0) // "(glyph) Continue"
                    DrawMashedString(cb, 140.f*S, byb, bhh, kBody, true, 1.0f, false, 0xff10ec00u);
            }
        }
    }
    g_device->EndScene();

    hr = g_device->Present(nullptr, nullptr, nullptr, nullptr);
    if (hr == D3DERR_DEVICELOST) {
        return true; // recoverable; try next frame
    }
    return SUCCEEDED(hr);
}

// Load Frontend.piz at startup and write a directory listing to mashed_re.log.
// Updates g_windowTitle with a status string. Returns true if the archive was
// loaded with at least one entry; false otherwise (we don't bail the exe on
// failure — Milestone B1's contract is "try to load and report", not "must
// have assets to start").
bool LoadFrontendPiz() {
    // Appends; the per-run truncate happens once at WinMain entry so the
    // log accumulates entries from all earlier phases (e.g. the wedge
    // walk) without being clobbered here.
    std::FILE* log = std::fopen(kLogPath, "a");

    bool ok = g_frontend_piz.Load(kFrontendPiz);
    if (!ok) {
        std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                      "Mashed RE (Milestone B1 - %s: %s)",
                      kFrontendPiz, g_frontend_piz.last_error());
        if (log) {
            std::fprintf(log, "Frontend.piz LOAD FAILED: %s\n", g_frontend_piz.last_error());
            std::fclose(log);
        }
        return false;
    }

    std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                  "Mashed RE (Milestone B1 - Frontend.piz: %u entries, %s mode)",
                  g_frontend_piz.count(),
                  g_frontend_piz.mode() == mashed_re::Piz::OffsetMode::Raw ? "raw" : "sector");

    if (log) {
        std::fprintf(log, "Frontend.piz loaded OK\n");
        std::fprintf(log, "  path:    %s\n", kFrontendPiz);
        std::fprintf(log, "  size:    %zu bytes\n", g_frontend_piz.data_size());
        std::fprintf(log, "  version: %u\n", g_frontend_piz.version());
        std::fprintf(log, "  entries: %u\n", g_frontend_piz.count());
        std::fprintf(log, "  mode:    %s\n",
                     g_frontend_piz.mode() == mashed_re::Piz::OffsetMode::Raw ? "raw" : "sector");
        std::fprintf(log, "\n");
        std::fprintf(log, "  %-60s %10s %10s %10s\n", "name", "offset", "length", "id");
        std::fprintf(log, "  %-60s %10s %10s %10s\n",
                     "------------------------------------------------------------",
                     "----------", "----------", "----------");
        for (std::uint32_t i = 0; i < g_frontend_piz.count(); ++i) {
            const auto& e = g_frontend_piz.entry(i);
            std::fprintf(log, "  %-60s 0x%08X 0x%08X 0x%08X\n",
                         e.name, e.offset_bytes, e.length, e.id);
        }
        std::fclose(log);
    }
    return true;
}

// Write the blob backing entry `i` of the loaded Frontend.piz to disk at
// `out_path`. Returns true on success.
bool ExtractBlobToFile(std::uint32_t entry_index, const char* out_path) {
    if (!g_frontend_piz.valid()) return false;
    std::uint32_t length = 0;
    const std::uint8_t* bytes = g_frontend_piz.blob(entry_index, &length);
    if (!bytes) return false;

    std::FILE* fp = std::fopen(out_path, "wb");
    if (!fp) return false;
    std::size_t wrote = std::fwrite(bytes, 1, length, fp);
    std::fclose(fp);
    return wrote == length;
}

// Counter context for the walker callback.
struct ChunkCounter {
    std::FILE*    log;
    std::uint32_t total;
    std::uint32_t containers;
};

bool ChunkCallback(const mashed_re::Rws::ChunkInfo& info, void* user) {
    auto* ctx = static_cast<ChunkCounter*>(user);
    ctx->total += 1;
    if (mashed_re::Rws::IsKnownContainer(info.section_id)) ctx->containers += 1;
    if (ctx->log) {
        const char* name = mashed_re::Rws::IdName(info.section_id);
        // Indent two spaces per depth level for readability.
        for (std::uint32_t d = 0; d < info.depth; ++d) std::fputs("  ", ctx->log);
        std::fprintf(ctx->log,
                     "[%u] 0x%08X (%s) size=0x%08X version=0x%08X @ 0x%08zX\n",
                     info.depth, info.section_id,
                     name ? name : "?", info.size, info.version,
                     info.offset_in_buffer);
    }
    return true;
}

// Extracts TEXTURES.TXD (Frontend.piz entry 0) to extracted/TEXTURES.TXD next
// to the exe, then walks its RWS chunk tree and appends the result to the
// existing mashed_re.log. Updates g_windowTitle with the chunk count.
// Returns true if extraction + walk succeeded.
bool ExtractAndWalkTexturesTxd() {
    if (!g_frontend_piz.valid() || g_frontend_piz.count() == 0) return false;

    // Sanity: entry 0 in Frontend.piz is TEXTURES.TXD (verified in B1 log).
    constexpr std::uint32_t kEntryIdx = 0;
    const char* kOutDir  = "extracted";
    const char* kOutPath = "extracted/TEXTURES.TXD";

    CreateDirectoryA(kOutDir, nullptr); // OK if it already exists

    if (!ExtractBlobToFile(kEntryIdx, kOutPath)) {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log, "\nTEXTURES.TXD extract FAILED to %s\n", kOutPath);
            std::fclose(log);
        }
        return false;
    }

    std::uint32_t length = 0;
    const std::uint8_t* bytes = g_frontend_piz.blob(kEntryIdx, &length);
    if (!bytes) return false;

    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log, "\nTEXTURES.TXD extracted to %s (%u bytes)\n", kOutPath, length);
        std::fprintf(log, "RWS chunk tree:\n");
    }

    ChunkCounter ctx{};
    ctx.log = log;
    std::int32_t result = mashed_re::Rws::Walk(bytes, length, ChunkCallback, &ctx);

    if (log) {
        if (result < 0) {
            std::fprintf(log, "\n  ! walk reported parse error\n");
        } else {
            std::fprintf(log, "\n  total chunks: %u (containers: %u)\n",
                         ctx.total, ctx.containers);
        }
        std::fclose(log);
    }

    // Refine window title to include chunk count (B2 line; B3 overwrites it
    // below if decode succeeds).
    std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                  "Mashed RE (Milestone B2 - %u piz entries, TEXTURES.TXD = %u chunks)",
                  g_frontend_piz.count(), ctx.total);
    return result >= 0;
}

// B3: Decode the proprietary chunk-0x23 TXD container from TEXTURES.TXD into a
// flat list of Texture records and dump a per-texture summary to mashed_re.log.
// Refines the window title to include the decoded texture count.
bool DecodeAndDumpTexturesTxd() {
    if (!g_frontend_piz.valid() || g_frontend_piz.count() == 0) return false;

    constexpr std::uint32_t kEntryIdx = 0; // entry 0 = TEXTURES.TXD (verified in B1)
    std::uint32_t length = 0;
    const std::uint8_t* bytes = g_frontend_piz.blob(kEntryIdx, &length);
    if (!bytes) return false;

    bool ok = g_txd.Decode(bytes, length);

    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log, "\nTXD decode (Milestone B3):\n");
        if (!ok) {
            std::fprintf(log, "  FAILED: %s\n", g_txd.last_error());
            std::fclose(log);
            return false;
        }
        std::fprintf(log, "  OK: %u textures, deviceId=%u\n",
                     g_txd.count(), g_txd.device_id());
        std::fprintf(log, "\n");
        std::fprintf(log,
            "  %-3s %-20s %5s %5s %4s %-5s %4s %-7s\n",
            "#", "name", "w", "h", "bpp", "fmt", "mips", "palette");
        std::fprintf(log,
            "  %-3s %-20s %5s %5s %4s %-5s %4s %-7s\n",
            "---", "--------------------", "-----", "-----",
            "----", "-----", "----", "-------");
        for (std::uint32_t i = 0; i < g_txd.count(); ++i) {
            const auto& t = g_txd.texture(i);
            const auto fmt = t.format();
            const std::uint8_t* pal = t.mip_count ? t.mips[0].palette : nullptr;
            std::fprintf(log,
                "  %-3u %-20s %5u %5u %4u %-5s %4u %-7s\n",
                i, t.name, t.width(), t.height(), t.depth(),
                mashed_re::Txd::PixelFormatName(fmt),
                t.mip_count, pal ? "yes" : "-");
        }
        std::fclose(log);
    }

    if (!ok) return false;

    // Refine window title with decoded texture count (B4 overwrites this
    // once a texture is uploaded successfully).
    std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                  "Mashed RE (Milestone B3 - %u textures decoded)",
                  g_txd.count());
    return true;
}

// B6: upload the 'main' texture to slot 0 for the title-screen MVP. Looks up
// the texture by name in the decoded TXD; if not found, falls back to texture 0.
// Updates g_atlas_slot_count (set to 1 on success) + window title.
bool UploadTitleTextureForLogo() {
    if (!g_device || !g_txd.valid()) return false;

    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log, "\nMilestone B6: title-screen mode — uploading '%s'\n",
                     kTitleTexName);
    }

    if (!g_quad_renderer.Init(g_device, kWidth, kHeight)) {
        if (log) {
            std::fprintf(log, "\nMilestone B6: QuadRenderer.Init failed: %s\n",
                         g_quad_renderer.last_error());
            std::fclose(log);
        }
        return false;
    }

    // Locate the title texture by name. Linear scan over the 8 TXD entries —
    // negligible cost on a one-shot init path.
    std::uint32_t title_idx = UINT32_MAX;
    for (std::uint32_t i = 0; i < g_txd.count(); ++i) {
        const auto& t = g_txd.texture(i);
        // Case-sensitive match. Names in Mashed's TXDs are stored as written.
        bool eq = true;
        for (std::size_t k = 0; k < sizeof(kTitleTexName); ++k) {
            if (t.name[k] != kTitleTexName[k]) { eq = false; break; }
        }
        if (eq) { title_idx = i; break; }
    }
    if (title_idx == UINT32_MAX) {
        if (log) {
            std::fprintf(log, "  '%s' not found in TXD; falling back to texture 0\n",
                         kTitleTexName);
        }
        title_idx = 0;
    }

    const auto& tex = g_txd.texture(title_idx);
    if (!g_quad_renderer.UploadFromTextureToSlot(kTitleSlotIndex, tex)) {
        if (log) {
            std::fprintf(log,
                         "  slot %u upload FAILED: '%s' %ux%u %s — %s\n",
                         kTitleSlotIndex, tex.name, tex.width(), tex.height(),
                         mashed_re::Txd::PixelFormatName(tex.format()),
                         g_quad_renderer.last_error());
            std::fclose(log);
        }
        return false;
    }

    g_atlas_slot_count = 1;

    if (log) {
        std::fprintf(log,
                     "  slot %u: '%s' %ux%u %s mips=%u OK (title-screen quad)\n",
                     kTitleSlotIndex, tex.name, tex.width(), tex.height(),
                     mashed_re::Txd::PixelFormatName(tex.format()),
                     tex.mip_count);
        std::fclose(log);
    }

    std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                  "Mashed RE (Milestone B6 - title screen: '%s' %ux%u)",
                  tex.name, tex.width(), tex.height());
    if (g_hwnd) SetWindowTextA(g_hwnd, g_windowTitle);
    return true;
}

// B5: upload every decoded TXD texture into a separate QuadRenderer slot so
// the frame loop can draw them all as an atlas. Retained as fallback when
// kTitleMode is false. Stops at kMaxSlots (8 cells for the 4x2 layout).
// Per-texture upload failures are logged but don't abort the rest.
// Updates g_atlas_slot_count + window title.
bool UploadAllTexturesForAtlas() {
    if (!g_device || !g_txd.valid()) return false;

    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log, "\nMilestone B5: uploading %u textures for atlas\n",
                     g_txd.count());
    }

    if (!g_quad_renderer.Init(g_device, kWidth, kHeight)) {
        if (log) {
            std::fprintf(log, "\nMilestone B5: QuadRenderer.Init failed: %s\n",
                         g_quad_renderer.last_error());
            std::fclose(log);
        }
        return false;
    }

    const std::uint32_t cap = kAtlasCols * kAtlasRows;
    std::uint32_t uploaded = 0;
    for (std::uint32_t i = 0; i < g_txd.count() && i < cap; ++i) {
        const auto& tex = g_txd.texture(i);
        if (g_quad_renderer.UploadFromTextureToSlot(i, tex)) {
            ++uploaded;
            if (log) {
                std::fprintf(log,
                             "  slot %u: '%s' %ux%u %s mips=%u OK\n",
                             i, tex.name, tex.width(), tex.height(),
                             mashed_re::Txd::PixelFormatName(tex.format()),
                             tex.mip_count);
            }
        } else if (log) {
            std::fprintf(log,
                         "  slot %u: '%s' %ux%u %s upload FAILED: %s\n",
                         i, tex.name, tex.width(), tex.height(),
                         mashed_re::Txd::PixelFormatName(tex.format()),
                         g_quad_renderer.last_error());
        }
    }

    g_atlas_slot_count = uploaded;

    if (log) {
        std::fprintf(log,
                     "  Milestone B5: %u/%u textures uploaded into atlas\n",
                     uploaded, g_txd.count());
        std::fclose(log);
    }

    std::snprintf(g_windowTitle, sizeof(g_windowTitle),
                  "Mashed RE (Milestone B5 - atlas: %u textures)",
                  uploaded);
    if (g_hwnd) SetWindowTextA(g_hwnd, g_windowTitle);
    return uploaded > 0;
}

// s24/s18 power-up preview row. Loads the four STANDARD-mode icons from
// POWERUPS/Powerups.piz :: POWERUPICONS.TXD (11 textures, PAL8, 7 mips) into
// kSlotPowerup0.. / kHandlePowerup0.. Order is the on-screen left-to-right
// order MEASURED on the original, not the dictionary order.
bool LoadPowerupIcons() {
    // All 11, in POWERUPICONS.TXD dictionary order. kPowerupIdToIcon below maps
    // the original's power-up IDs onto these indices.
    static const char* kNames[kPowerupIconCount] = {
        "Airstrike", "Chaos", "flare", "shotgun", "missile", "depthcharge",
        "mortar", "mine", "machinegun", "flamethrower", "oil" };
    mashed_re::Piz::Archive piz;
    if (!piz.Load("original/TOASTART/Common/POWERUPS/Powerups.piz")) {
        if (std::FILE* lg = std::fopen(kLogPath, "a")) {
            std::fprintf(lg, "powerup icons: piz.Load FAILED\n"); std::fclose(lg); }
        return false;
    }
    const std::uint8_t* blob = nullptr;
    std::uint32_t blen = 0;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        if (_stricmp(piz.entry(i).name, "POWERUPICONS.TXD") == 0) {
            blob = piz.blob(i, &blen);
            break;
        }
    }
    if (!blob) return false;
    mashed_re::Txd::Dictionary dict;
    if (!dict.Decode(blob, blen)) {
        if (std::FILE* lg = std::fopen(kLogPath, "a")) {
            std::fprintf(lg, "powerup icons: dict.Decode FAILED\n"); std::fclose(lg); }
        return false;
    }
    int loaded = 0;
    for (int n = 0; n < kPowerupIconCount; ++n) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, kNames[n]) != 0) continue;
            const std::uint32_t slot = kSlotPowerup0 + static_cast<std::uint32_t>(n);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandlePowerup0 + n, g_quad_renderer.slot_texture(slot));
                ++loaded;
            }
            break;
        }
    }
    g_powerups_ready = (loaded == kPowerupIconCount);
    if (std::FILE* lg = std::fopen(kLogPath, "a")) {
        std::fprintf(lg, "powerup icons: dict=%u loaded=%d ready=%d\n",
                     dict.count(), loaded, g_powerups_ready ? 1 : 0);
        std::fclose(lg);
    }
    return g_powerups_ready;
}

// Finding 14 port: load N named textures from one .piz::<TXD> into the standings
// texture block (slot kSlotStand0 + idxs[k], handle kHandleStand0 + idxs[k]).
// Mirrors LoadPowerupIcons / LoadTrackPreviews exactly (Archive + Dictionary are
// local; UploadFromTextureToSlot copies pixels into the D3D9 texture in-scope).
// Returns the count actually decoded+registered. A texture that fails to decode
// is logged and left unregistered so its draw is SKIPPED, never substituted.
static int LoadStandTexList(const char* piz_path, const char* txd_entry,
                            const char* const* names, const int* idxs, int n) {
    mashed_re::Piz::Archive piz;
    if (!piz.Load(piz_path)) {
        if (std::FILE* lg = std::fopen(kLogPath, "a")) {
            std::fprintf(lg, "standings: %s load FAILED: %s\n",
                         piz_path, piz.last_error()); std::fclose(lg); }
        return 0;
    }
    const std::uint8_t* blob = nullptr;
    std::uint32_t blen = 0;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        if (_stricmp(piz.entry(i).name, txd_entry) == 0) {
            blob = piz.blob(i, &blen); break; }
    }
    if (!blob) {
        if (std::FILE* lg = std::fopen(kLogPath, "a")) {
            std::fprintf(lg, "standings: %s not found in %s\n",
                         txd_entry, piz_path); std::fclose(lg); }
        return 0;
    }
    mashed_re::Txd::Dictionary dict;
    if (!dict.Decode(blob, blen)) {
        if (std::FILE* lg = std::fopen(kLogPath, "a")) {
            std::fprintf(lg, "standings: %s::%s Decode FAILED: %s\n",
                         piz_path, txd_entry, dict.last_error()); std::fclose(lg); }
        return 0;
    }
    int loaded = 0;
    for (int k = 0; k < n; ++k) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, names[k]) != 0) continue;
            const std::uint32_t slot =
                kSlotStand0 + static_cast<std::uint32_t>(idxs[k]);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandleStand0 + idxs[k], g_quad_renderer.slot_texture(slot));
                ++loaded;
            }
            break;
        }
    }
    return loaded;
}

bool LoadStandingsAssets() {
    // Car badges (+ drop shadow) — SFX.piz :: INTERFACE.TXD, 128x128 PAL8.
    static const char* kIface[]  = {"NFLShadow","NFLPink","NFLRed",
                                    "NFLBluejay","NFLMelon","NFLGold"};
    static const int   kIfaceI[] = {kStandShadow,kStandPink,kStandRed,
                                    kStandBluejay,kStandMelon,kStandGold};
    // Point circles — Panel.piz :: ENDPOINTPANEL.TXD, 64x64 PAL8.
    static const char* kEpp[]    = {"NewZero","NewPlusOne","NewPlusTwo",
                                    "NewMinusOne","NewMinusTwo"};
    static const int   kEppI[]   = {kStandZero,kStandPlusOne,kStandPlusTwo,
                                    kStandMinusOne,kStandMinusTwo};
    // Score-bar display + leader crown — Panel.piz :: PANEL.TXD.
    static const char* kPnl[]    = {"OrangeDisplay","NewPanelCrown"};
    static const int   kPnlI[]   = {kStandBar,kStandCrown};
    int a = LoadStandTexList("original/TOASTART/Common/SFX.piz",
                             "INTERFACE.TXD", kIface, kIfaceI, 6);
    int b = LoadStandTexList("original/TOASTART/Common/PANEL/Panel.piz",
                             "ENDPOINTPANEL.TXD", kEpp, kEppI, 5);
    int c = LoadStandTexList("original/TOASTART/Common/PANEL/Panel.piz",
                             "PANEL.TXD", kPnl, kPnlI, 2);
    g_standings_ready = (a + b + c) == kStandTexCount;
    if (std::FILE* lg = std::fopen(kLogPath, "a")) {
        std::fprintf(lg, "standings assets: iface=%d/6 epp=%d/5 panel=%d/2 "
                     "ready=%d\n", a, b, c, g_standings_ready ? 1 : 0);
        std::fclose(lg);
    }
    return g_standings_ready;
}

// R2-5: load sfx.piz/BADGES.TXD (the named-sprite dictionary MASHED loads at
// FUN_0040bbb0 via FUN_0042a6b0("badges.txd",0,0) into DAT_0063b8fc), decode it
// with Txd::Dictionary, and upload the "Button" texture (16x32 PAL8 — the
// rounded left cap of the menu highlight bar, SpriteLookupC name @0x005cda7c)
// into kSlotMenuBadge / kHandleMenuBadge. The Archive and Dictionary are local:
// UploadFromTextureToSlot copies the pixels into the D3D9 texture in-scope.
// F2: load the 24 track-preview textures (slot table 0x005f79d8 names) from
// SFX.piz/TRACKIMAGES.TXD into slots 20..43 / bridge handles 10..33.
bool LoadTrackPreviews() {
    static const char* kNames[24] = {
        "Training1","Training2","Egypt1","Egypt2","Neustein1","Neustein2",
        "Timgidski1","Timgidski2","Highway1","Highway2","KeisterBay1",
        "KeisterBay2","SuperG1","SuperG2","TierraPiedra1","TierraPiedra2",
        "Storm1","Storm2","Forest1","Forest2","Landfill1","Landfill2",
        "Nukov1","Nukov2"};
    mashed_re::Piz::Archive piz;
    if (!piz.Load("original/TOASTART/Common/sfx.piz")) return false;
    const std::uint8_t* blob = nullptr;
    std::uint32_t blen = 0;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        if (_stricmp(piz.entry(i).name, "TRACKIMAGES.TXD") == 0) {
            blob = piz.blob(i, &blen);
            break;
        }
    }
    if (!blob) return false;
    mashed_re::Txd::Dictionary dict;
    if (!dict.Decode(blob, blen)) return false;
    int loaded = 0;
    for (int n = 0; n < 24; ++n) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, kNames[n]) != 0) continue;
            const std::uint32_t slot = kSlotPreview0 + static_cast<std::uint32_t>(n);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandlePreview0 + n, g_quad_renderer.slot_texture(slot));
                ++loaded;
            }
            break;
        }
    }
    // Vehicle preview sprites car1..car8 (same TRACKIMAGES.TXD) -> kHandleVehPrev0.
    int veh = 0;
    char cn[8];
    for (int n = 0; n < 8; ++n) {
        std::snprintf(cn, sizeof(cn), "car%d", n + 1);
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, cn) != 0) continue;
            const std::uint32_t slot = kSlotVehPrev0 + static_cast<std::uint32_t>(n);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandleVehPrev0 + n, g_quad_renderer.slot_texture(slot));
                // FUN_0043af10 draws these with FUN_004739f0's last arg 0
                // (0x0043bc77 / 0x0043bcf3) = render state 9 (filter) 1.
                mashed_re::D3d9Render::RwIm2DBridge_SetTexturePointFilter(
                    kHandleVehPrev0 + n, true);
                ++veh;
            }
            break;
        }
    }
    g_vehprev_ready = (veh > 0);
    std::FILE* lf = std::fopen(kLogPath, "a");
    if (lf) { std::fprintf(lf, "F2 track previews: %d/24 loaded; veh %d/8\n", loaded, veh); std::fclose(lf); }
    return loaded > 0;
}

bool LoadBadgeSprites() {
    std::FILE* log = std::fopen(kLogPath, "a");
    mashed_re::Piz::Archive piz;
    if (!piz.Load("original/TOASTART/Common/sfx.piz")) {
        if (log) { std::fprintf(log, "\nR2-5: sfx.piz load FAILED: %s\n", piz.last_error()); std::fclose(log); }
        return false;
    }
    const std::uint8_t* blob = nullptr;
    std::uint32_t blen = 0;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        if (std::strcmp(piz.entry(i).name, "BADGES.TXD") == 0) {
            blob = piz.blob(i, &blen);
            break;
        }
    }
    if (!blob) {
        if (log) { std::fprintf(log, "\nR2-5: BADGES.TXD not found in sfx.piz\n"); std::fclose(log); }
        return false;
    }
    mashed_re::Txd::Dictionary dict;
    if (!dict.Decode(blob, blen)) {
        if (log) { std::fprintf(log, "\nR2-5: BADGES.TXD decode FAILED: %s\n", dict.last_error()); std::fclose(log); }
        return false;
    }
    // DEBUG (MASHED_DBG_DUMPBADGE=1): dump Button/SemiC decoded RGBA to a raw
    // file so the sprite content (esp. alpha) is verifiable offline — pins
    // whether the cap sprite decodes as the expected black ◖ shape (#13).
    if (GetEnvironmentVariableA("MASHED_DBG_DUMPBADGE", nullptr, 0) != 0) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& t = dict.texture(i);
            if (std::strcmp(t.name,"Button") && std::strcmp(t.name,"SemiC") &&
                std::strcmp(t.name,"SemiC2")) continue;
            const auto fmt = t.format(); const auto& mp = t.mips[0];
            char path[160];
            std::snprintf(path, sizeof(path), "%s", VOut2("badge_%s.raw", t.name));
            if (std::FILE* bf = std::fopen(path, "wb")) {
                std::fprintf(bf, "P7 %u %u\n", t.width(), t.height()); // w h header
                for (std::uint32_t y=0; y<mp.height; ++y)
                for (std::uint32_t x=0; x<mp.width; ++x) {
                    std::uint8_t rgba[4]={0,0,0,0};
                    if (fmt==mashed_re::Txd::PixelFormat::ARGB8888) {
                        const std::uint8_t* s=mp.pixels+(std::size_t)y*mp.stride+x*4;
                        rgba[0]=s[0];rgba[1]=s[1];rgba[2]=s[2];rgba[3]=s[3];
                    } else if ((fmt==mashed_re::Txd::PixelFormat::Paletted8 ||
                                fmt==mashed_re::Txd::PixelFormat::Paletted4) && mp.palette) {
                        // PAL4 added 2026-09-10 alongside the QuadRenderer fix
                        // (re/analysis/pal4_quad_upload_20260910.md). Both are one
                        // byte per pixel; PAL4 uses only the low nibble. Without
                        // this arm a PAL4 sprite dumped as all-zero RGBA, which
                        // reads as "decoded to nothing" rather than "not handled".
                        const std::uint8_t mask =
                            (fmt==mashed_re::Txd::PixelFormat::Paletted4) ? 0x0Fu : 0xFFu;
                        std::uint8_t idx=mp.pixels[(std::size_t)y*mp.stride+x] & mask;
                        const std::uint8_t* p=mp.palette+idx*4;
                        rgba[0]=p[0];rgba[1]=p[1];rgba[2]=p[2];rgba[3]=p[3];
                    }
                    std::fwrite(rgba,1,4,bf);
                }
                std::fclose(bf);
                if (log) std::fprintf(log, "DBG dumped %s %ux%u fmt=%s -> %s\n",
                    t.name, t.width(), t.height(),
                    mashed_re::Txd::PixelFormatName(fmt), path);
            }
        }
    }
    bool ok = false;
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (std::strcmp(tex.name, "Button") == 0) {
            ok = g_quad_renderer.UploadFromTextureToSlot(kSlotMenuBadge, tex);
            if (ok) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandleMenuBadge, g_quad_renderer.slot_texture(kSlotMenuBadge));
            }
            if (log) {
                std::fprintf(log, "\nR2-5: badges.txd 'Button' %ux%u upload %s "
                             "(dict has %u textures)\n",
                             tex.width(), tex.height(), ok ? "OK" : "FAILED",
                             dict.count());
            }
            break;
        }
    }
    // #17: also upload the "Arrow" sprite (slider/toggle side arrows).
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (std::strcmp(tex.name, "Arrow") != 0) continue;
        if (g_quad_renderer.UploadFromTextureToSlot(kSlotMenuArrow, tex)) {
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kHandleMenuArrow, g_quad_renderer.slot_texture(kSlotMenuArrow));
            g_menu_arrow_ready = true;
        }
        if (log) std::fprintf(log, "R2-5: badges.txd 'Arrow' %ux%u upload %s\n",
                              tex.width(), tex.height(), g_menu_arrow_ready ? "OK" : "FAILED");
        break;
    }
    // Finding 38: the Challenge-Select mode-checklist icons. Both names are
    // resolved by the original through FUN_0040bb50, i.e. out of THIS
    // dictionary — "lock" for a locked row, "check" for an unlocked one. Both
    // are 16x16 PAL4 here; the port previously drew INTERFACE.TXD's 32x32
    // "Lock" for locked rows and nothing at all for unlocked ones.
    struct { const char* name; std::uint32_t slot; int handle; bool* ready; }
    const kChalIcons[3] = {
        { "lock",  kSlotLock,  kHandleLock,  &g_lock_ready  },
        { "check", kSlotCheck, kHandleCheck, &g_check_ready },
        // "dot" is the BADGES gate's slot-1 arm (col-3 == 1) for non-selected
        // Challenge-Select rows. Same 16x16 PAL4 family as lock/check.
        { "dot",   kSlotDot,   kHandleDot,   &g_dot_ready   },
    };
    for (const auto& want : kChalIcons) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, want.name) != 0) continue;
            if (g_quad_renderer.UploadFromTextureToSlot(want.slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    want.handle, g_quad_renderer.slot_texture(want.slot));
                *want.ready = true;
            }
            // Log the uploader's reason, not just OK/FAILED. A bare "FAILED"
            // here hid a PAL4 rejection in QuadRenderer for the whole life of
            // this feature (2026-09-10): the names matched, the dictionary was
            // fine, and nothing said why.
            if (log) std::fprintf(log, "F38: badges.txd '%s' %ux%u fmt=%s upload %s (%s)\n",
                                  want.name, tex.width(), tex.height(),
                                  mashed_re::Txd::PixelFormatName(tex.format()),
                                  *want.ready ? "OK" : "FAILED",
                                  g_quad_renderer.last_error());
            break;
        }
    }
    if (log) std::fclose(log);
    return ok;
}

// #25: load SFX.piz/INTERFACE.TXD (the global frontend sprite dict
// DAT_0063b904 that FUN_0040bb90/FUN_004c5c00 resolve named sprites from) and
// upload the 10 NFL* car-color previews + the "vs" separator into the bridge.
// These are the sprites FUN_0042fab0(carIdx)/&DAT_005cda30 hand to FUN_004739f0
// on the Player Color Select screen (nav screen 4 / FUN_004368e0 LAB_004375d5).
bool LoadCarColorSprites() {
    std::FILE* log = std::fopen(kLogPath, "a");
    mashed_re::Piz::Archive piz;
    if (!piz.Load("original/TOASTART/Common/sfx.piz")) {
        if (log) { std::fprintf(log, "\n#25: sfx.piz load FAILED: %s\n", piz.last_error()); std::fclose(log); }
        return false;
    }
    const std::uint8_t* blob = nullptr;
    std::uint32_t blen = 0;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        if (_stricmp(piz.entry(i).name, "INTERFACE.TXD") == 0) {
            blob = piz.blob(i, &blen);
            break;
        }
    }
    if (!blob) {
        if (log) { std::fprintf(log, "\n#25: INTERFACE.TXD not found in sfx.piz\n"); std::fclose(log); }
        return false;
    }
    mashed_re::Txd::Dictionary dict;
    if (!dict.Decode(blob, blen)) {
        if (log) { std::fprintf(log, "\n#25: INTERFACE.TXD decode FAILED: %s\n", dict.last_error()); std::fclose(log); }
        return false;
    }
    int cars = 0;
    for (int n = 0; n < 10; ++n) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, kCarColorNames[n]) != 0) continue;
            const std::uint32_t slot = kSlotCar0 + static_cast<std::uint32_t>(n);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandleCar0 + n, g_quad_renderer.slot_texture(slot));
                ++cars;
            }
            break;
        }
    }
    bool vs_ok = false;
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (_stricmp(tex.name, "vs") != 0) continue;
        if (g_quad_renderer.UploadFromTextureToSlot(kSlotVs, tex)) {
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kHandleVs, g_quad_renderer.slot_texture(kSlotVs));
            vs_ok = true;
            g_vs_ready = true;
        }
        break;
    }
    // s18/s24 power-up frame "Powerupshadow" (0x005cda04), resolved through
    // FUN_0040bb90 at 0x0043bae0, i.e. this dictionary. FUN_00473870's last
    // arg is 0 there (0x0043bab6), the point filter.
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (_stricmp(tex.name, "Powerupshadow") != 0) continue;
        if (g_quad_renderer.UploadFromTextureToSlot(kSlotPowerupShadow, tex)) {
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kHandlePowerupShadow, g_quad_renderer.slot_texture(kSlotPowerupShadow));
            mashed_re::D3d9Render::RwIm2DBridge_SetTexturePointFilter(
                kHandlePowerupShadow, true);
            g_pushadow_ready = true;
        }
        if (log) std::fprintf(log, "text4: interface.txd 'Powerupshadow' %ux%u upload %s\n",
                              tex.width(), tex.height(),
                              g_pushadow_ready ? "OK" : "FAILED");
        break;
    }
    // Challenge-select gold "Star" sprite (same INTERFACE.TXD).
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (_stricmp(tex.name, "Star") != 0) continue;
        if (g_quad_renderer.UploadFromTextureToSlot(kSlotStar, tex)) {
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kHandleStar, g_quad_renderer.slot_texture(kSlotStar));
            g_star_ready = true;
        }
        break;
    }
    // Challenge-Select SELECTED-row category sprite (Finding 38): "MultiPlayer"
    // from THIS dictionary — FUN_00439210 draws it on the selected row via the
    // screen-dispatch gate 0x0042ee40, which returns "MultiPlayer" on screen 6.
    for (std::uint32_t i = 0; i < dict.count(); ++i) {
        const auto& tex = dict.texture(i);
        if (_stricmp(tex.name, "MultiPlayer") != 0) continue;
        if (g_quad_renderer.UploadFromTextureToSlot(kSlotCategoryMP, tex)) {
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kHandleCategoryMP, g_quad_renderer.slot_texture(kSlotCategoryMP));
            g_category_mp_ready = true;
        }
        if (log) std::fprintf(log, "F38: interface.txd 'MultiPlayer' %ux%u upload %s\n",
                              tex.width(), tex.height(),
                              g_category_mp_ready ? "OK" : "FAILED");
        break;
    }
    // Challenge Select sprites (kChalSpriteNames, see kSlotChal0). FUN_004c5c00 folds case (Finding 38).
    for (int s = 0; s < kChalSpriteCount; ++s) {
        for (std::uint32_t i = 0; i < dict.count(); ++i) {
            const auto& tex = dict.texture(i);
            if (_stricmp(tex.name, kChalSpriteNames[s]) != 0) continue;
            const std::uint32_t slot = kSlotChal0 + static_cast<std::uint32_t>(s);
            if (g_quad_renderer.UploadFromTextureToSlot(slot, tex)) {
                mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                    kHandleChal0 + s, g_quad_renderer.slot_texture(slot));
                g_chal_sprite_ready[s] = true;
            }
            break;
        }
        if (log) std::fprintf(log, "chalsel: interface.txd '%s' upload %s\n", kChalSpriteNames[s],
                              g_chal_sprite_ready[s] ? "OK" : "MISSING/FAILED");
    }
    // NOTE: the challenge-select per-mode lock icon used to be loaded here from
    // INTERFACE.TXD's "Lock". It is NOT that texture — FUN_00439210 resolves it
    // through FUN_0040bb50, which only ever searches the BADGES dictionary, so
    // it is BADGES.TXD's 16x16 "lock". Moved into LoadMenuBadgeSprite()
    // alongside its "check" sibling. See the kSlotLock comment for the evidence.
    if (log) {
        std::fprintf(log, "\n#25 color-select: INTERFACE.TXD cars %d/10, vs %s, "
                     "star %s (dict has %u textures)\n", cars,
                     vs_ok ? "OK" : "MISSING", g_star_ready ? "OK" : "MISSING",
                     dict.count());
        std::fclose(log);
    }
    return cars > 0;
}

// #10: load the "keyboard"/"joypad" input-device icons from the LOOSE PC.TXD
// (original/TOASTART/PC/PC.TXD = the dict FUN_00402750 binds to DAT_00636ac8).
// Not in a piz, so read the file directly + Txd::Dictionary decode.
bool LoadInputIcons() {
    std::FILE* log = std::fopen(kLogPath, "a");
    std::FILE* f = std::fopen("original/TOASTART/PC/PC.TXD", "rb");
    if (!f) {
        if (log) { std::fprintf(log, "\n#10: PC.TXD open FAILED\n"); std::fclose(log); }
        return false;
    }
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz <= 0) { std::fclose(f); if (log) std::fclose(log); return false; }
    std::uint8_t* buf = static_cast<std::uint8_t*>(std::malloc(static_cast<size_t>(sz)));
    if (!buf) { std::fclose(f); if (log) std::fclose(log); return false; }
    const size_t rd = std::fread(buf, 1, static_cast<size_t>(sz), f);
    std::fclose(f);
    mashed_re::Txd::Dictionary dict;
    bool ok = dict.Decode(buf, static_cast<std::uint32_t>(rd));
    int n = 0;
    if (ok) {
        struct { const char* name; std::uint32_t slot; int handle; } want[2] = {
            { "keyboard", kSlotInputKbd, kHandleInputKbd },
            { "joypad",   kSlotInputJoy, kHandleInputJoy } };
        for (int w = 0; w < 2; ++w) {
            for (std::uint32_t i = 0; i < dict.count(); ++i) {
                const auto& tex = dict.texture(i);
                if (_stricmp(tex.name, want[w].name) != 0) continue;
                if (g_quad_renderer.UploadFromTextureToSlot(want[w].slot, tex)) {
                    mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                        want[w].handle, g_quad_renderer.slot_texture(want[w].slot));
                    ++n;
                }
                break;
            }
        }
    }
    std::free(buf);
    if (log) {
        std::fprintf(log, "\n#10 input icons: PC.TXD decode %s, %d/2 (kbd+joypad)\n",
                     ok ? "OK" : "FAILED", n);
        std::fclose(log);
    }
    return n > 0;
}

// B19a: load a PNG asset from a .piz by entry name, decode it via WIC, upload to
// a QuadRenderer slot, and register it with the RW Im2D bridge under `handle` so
// HudIm2DQuad(handle, ...) draws it. Writes the decoded dims on success. The piz
// is loaded into a local Archive (freed on return) — the pixels are copied into
// the D3D9 texture before that, so the blob lifetime is fine.
bool LoadPngAssetToSlot(const char* piz_path, const char* entry_name,
                        std::uint32_t slot, int handle,
                        std::uint32_t* out_w, std::uint32_t* out_h) {
    std::FILE* log = std::fopen(kLogPath, "a");
    mashed_re::Piz::Archive piz;
    if (!piz.Load(piz_path)) {
        if (log) { std::fprintf(log, "\nB19a: %s load FAILED: %s\n", piz_path, piz.last_error()); std::fclose(log); }
        return false;
    }
    std::uint32_t idx = UINT32_MAX;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        const char* n = piz.entry(i).name;
        if (n && std::strcmp(n, entry_name) == 0) { idx = i; break; }
    }
    if (idx == UINT32_MAX) {
        if (log) { std::fprintf(log, "\nB19a: %s not found in %s\n", entry_name, piz_path); std::fclose(log); }
        return false;
    }
    std::uint32_t blen = 0;
    const std::uint8_t* blob = piz.blob(idx, &blen);
    if (!blob || blen == 0) {
        if (log) { std::fprintf(log, "\nB19a: %s blob empty\n", entry_name); std::fclose(log); }
        return false;
    }
    std::uint32_t w = 0, h = 0;
    std::uint8_t* bgra = mashed_re::D3d9Render::DecodeImageToBGRA(blob, blen, &w, &h);
    if (!bgra) {
        if (log) { std::fprintf(log, "\nB19a: WIC decode FAILED for %s (%u bytes)\n", entry_name, blen); std::fclose(log); }
        return false;
    }
    bool ok = g_quad_renderer.UploadBGRAToSlot(slot, w, h, bgra);
    std::free(bgra);
    if (ok) {
        mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(handle, g_quad_renderer.slot_texture(slot));
        if (out_w) *out_w = w;
        if (out_h) *out_h = h;
    }
    if (log) {
        std::fprintf(log, "\nB19a: %s :: %s decode+upload %s (%ux%u) -> slot %u handle %d\n",
                     piz_path, entry_name, ok ? "OK" : "FAILED", w, h, slot, handle);
        std::fclose(log);
    }
    return ok;
}

// Load the "loadicon" spinning-disc texture, resource RWTEXDICTIONARY/404.
// MASHED.exe carries it (FUN_004921d0 -> FUN_004997b0(0x194,"RWTEXDICTIONARY")).
// D5-ICON-ASSET (L-64 (b), 2026-10-30): the bytes are copied once by
// re/tools/extract_loadicon_asset.py into mashedmod/assets/loadicon_404.txd and
// embedded in this exe by assets/mashed_re.rc under the same type and id, so
// the lookup runs on our own module and original\MASHED.exe is never opened
// (it used to be LoadLibraryExA(..., LOAD_LIBRARY_AS_DATAFILE)).
// The resource is the 0x23 TXD variant: 256x128 8bpp direct-intensity, pixels
// at +0x3c, then the 256-entry RGBA palette. Expanded through the palette to
// BGRA (colour and alpha). Returns true on success.
bool LoadLoadIconResource() {
    std::FILE* log = std::fopen(kLogPath, "a");
    HMODULE hExe = GetModuleHandleA(nullptr);
    bool ok = false;
    HRSRC hr = FindResourceA(hExe, MAKEINTRESOURCEA(404), "RWTEXDICTIONARY");
    if (hr) {
        HGLOBAL hg = LoadResource(hExe, hr);
        const std::uint8_t* d = static_cast<const std::uint8_t*>(LockResource(hg));
        const DWORD sz = SizeofResource(hExe, hr);
        if (d && sz > 0x43c) {
            auto rd32 = [&](std::size_t o) {
                std::uint32_t v; std::memcpy(&v, d + o, 4); return v; };
            const std::uint32_t w = rd32(0x2c), h = rd32(0x30), depth = rd32(0x34);
            const std::uint32_t stride = rd32(0x38);
            // CORRECTED 2026-08-28, same bug as MashedFont carried: the PALETTE
            // FOLLOWS THE PIXELS (Txd/TxdDecoder.h:6-26, and TxdDecoder.cpp:169
            // does it right). Pixels start at 0x3c, palette at 0x3c+stride*h.
            // Reading pixels at 0x43c both skipped the palette and started the
            // image 1024 bytes late. FGDC20 showed how much that costs: the
            // palette is NOT identity (pal[67]=253, pal[192]=13), so using the
            // index as alpha corrupts every anti-aliased edge.
            const std::size_t pix = 0x3c;
            const std::size_t pal = pix + static_cast<std::size_t>(stride) * h;
            if (depth == 8 && w && h && w <= 1024 && h <= 1024 && stride >= w &&
                pal + 1024 <= sz) {
                std::uint8_t* bgra = static_cast<std::uint8_t*>(
                    std::malloc(static_cast<std::size_t>(w) * h * 4));
                if (bgra) {
                    for (std::uint32_t y = 0; y < h; ++y)
                    for (std::uint32_t x = 0; x < w; ++x) {
                        const std::size_t i = static_cast<std::size_t>(y) * w + x;
                        const std::uint8_t ix = d[pix + static_cast<std::size_t>(y) * stride + x];
                        // FIX 2026-11-22 (playtest "spinning disc not showing its
                        // texture"): the palette is full-colour RGBA (224 of the 255
                        // used entries are not grey: a rainbow CD on the left half,
                        // the MASHED logo in a ring on the right). The original reads
                        // this TXD with RW's own reader (0x004921d0: FUN_004997b0(0x194)
                        // -> FUN_004b3eb0 -> FUN_004c5c00(dict, "LoadIcon")) and
                        // 0x00428450 draws it with a 0xFFFFFFFF modulate, so the palette
                        // colours reach the screen as they are. Forcing RGB to 255 here
                        // drew a flat white silhouette. Entries are R,G,B,A, expanded
                        // the same way as QuadRenderer.cpp:239-246.
                        const std::uint8_t* pe = d + pal + static_cast<std::size_t>(ix) * 4;
                        bgra[i*4+0] = pe[2]; bgra[i*4+1] = pe[1]; bgra[i*4+2] = pe[0];
                        bgra[i*4+3] = pe[3];
                    }
                    ok = g_quad_renderer.UploadBGRAToSlot(kSlotLoadIcon, w, h, bgra);
                    std::free(bgra);
                    if (ok)
                        mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                            kHandleLoadIcon, g_quad_renderer.slot_texture(kSlotLoadIcon));
                    if (log) std::fprintf(log, "\nloadicon: %ux%u decode+upload %s\n",
                                          w, h, ok ? "OK" : "FAILED");
                }
            } else if (log) {
                std::fprintf(log, "\nloadicon: bad header w=%u h=%u depth=%u sz=%lu\n",
                             w, h, depth, static_cast<unsigned long>(sz));
            }
        }
    } else if (log) {
        std::fprintf(log, "\nloadicon: FindResource(404,RWTEXDICTIONARY) failed\n");
    }
    if (log) std::fclose(log);
    return ok;
}

// B19b: load the language message table (.DAT) from a .piz into a persistent
// buffer (kept for the program lifetime so message pointers stay valid).
bool LoadMessageTable(const char* piz_path, const char* entry_name) {
    mashed_re::Piz::Archive piz;
    if (!piz.Load(piz_path)) return false;
    std::uint32_t idx = UINT32_MAX;
    for (std::uint32_t i = 0; i < piz.count(); ++i) {
        const char* n = piz.entry(i).name;
        if (n && std::strcmp(n, entry_name) == 0) { idx = i; break; }
    }
    if (idx == UINT32_MAX) return false;
    std::uint32_t blen = 0;
    const std::uint8_t* blob = piz.blob(idx, &blen);
    if (!blob || blen < 8) return false;
    g_msg_dat = static_cast<std::uint8_t*>(std::malloc(blen));
    if (!g_msg_dat) return false;
    std::memcpy(g_msg_dat, blob, blen);
    g_msg_dat_len = blen;
    std::FILE* log = std::fopen(kLogPath, "a");
    if (log) {
        std::fprintf(log, "\nB19b: message table %s/%s loaded (%u bytes)\n",
                     piz_path, entry_name, blen);
        std::fclose(log);
    }
    return true;
}

// B19b: resolve a message id to its UTF-16 text. Faithful to FUN_00427780:
//   record = base + *(u32*)(base + id*4); record = [u16 len][len * u16 chars].
// Copies up to cap-1 chars into out (null-terminated). Returns the char count.
int GetMenuMessage(int id, wchar_t* out, int cap) {
    if (out && cap > 0) out[0] = 0;
    if (!g_msg_dat || id < 0 || cap <= 0) return 0;
    const std::uint32_t off_pos = static_cast<std::uint32_t>(id) * 4u;
    if (off_pos + 4 > g_msg_dat_len) return 0;
    std::uint32_t off;
    std::memcpy(&off, g_msg_dat + off_pos, 4);
    if (off + 2 > g_msg_dat_len) return 0;
    std::uint16_t len;
    std::memcpy(&len, g_msg_dat + off, 2);
    if (off + 2 + static_cast<std::uint32_t>(len) * 2u > g_msg_dat_len) return 0;
    int n = 0;
    for (int i = 0; i < len && n < cap - 1; ++i) {
        std::uint16_t ch;
        std::memcpy(&ch, g_msg_dat + off + 2 + i * 2, 2);
        // Item 12 fix: apply the FUN_004277a0 control-code -> FGDC20 nav-glyph
        // remap (verbatim, pool0 decomp 2026-06-12). USA.DAT prompt strings
        // embed control chars 8..0xe that the original rewrites to the extended
        // glyph slots before drawing; without this the nav arrow (8/0xa -> 0x81)
        // and friends rendered as missing/blank (the "select-arrow missing").
        switch (ch) {
            case 0x08: ch = 0x81; break;  // nav arrow
            case 0x09: ch = 0x7f; break;
            case 0x0a: ch = 0x81; break;  // nav arrow
            case 0x0b: ch = 0x8d; break;
            case 0x0c: ch = 0x80; break;
            case 0x0d: ch = 0x87; break;
            case 0x0e: ch = 0x8f; break;
            default: break;
        }
        out[n++] = static_cast<wchar_t>(ch);
    }
    out[n] = 0;
    return n;
}

// B19b: rasterize the main-menu item strings (real message ids) into textures and
// register them with the bridge. Called once after the assets + bridge are up.
void LoadMenuItems() {
    // Main-menu options (DEFINES.TXT ids): Single Player / Multiplayer /
    // Championship / Time Attack / Options. Real strings from the language table.
    static const int kMenuIds[] = { 33, 34, 35, 36, 39 };
    std::FILE* log = std::fopen(kLogPath, "a");
    g_menu_item_count = 0;
    for (int i = 0; i < static_cast<int>(sizeof(kMenuIds) / sizeof(kMenuIds[0])); ++i) {
        wchar_t txt[128];
        int n = GetMenuMessage(kMenuIds[i], txt, 128);
        if (n <= 0) continue;
        std::uint32_t w = 0, h = 0;
        std::uint8_t* bgra = mashed_re::D3d9Render::RenderTextToBGRA(txt, kMenuItemFontPx, &w, &h);
        if (!bgra) continue;
        const std::uint32_t slot = kSlotMenuItem0 + g_menu_item_count;
        const int handle = kHandleMenuItem0 + static_cast<int>(g_menu_item_count);
        bool ok = g_quad_renderer.UploadBGRAToSlot(slot, w, h, bgra);
        std::free(bgra);
        if (!ok) continue;
        mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(handle, g_quad_renderer.slot_texture(slot));
        // Keep the decoded string for faithful-font per-frame drawing.
        int c = 0;
        for (; c < n && c < 63; ++c) g_menu_msgs[g_menu_item_count][c] = txt[c];
        g_menu_msgs[g_menu_item_count][c] = 0;
        g_menu_items[g_menu_item_count] = { handle, w, h, true };
        if (log) {
            char a[128]; int k = 0;
            for (; k < n && k < 127; ++k) a[k] = (txt[k] < 128) ? static_cast<char>(txt[k]) : '?';
            a[k] = 0;
            std::fprintf(log, "B19b: menu item id=%d \"%s\" %ux%u -> slot %u handle %d\n",
                         kMenuIds[i], a, w, h, slot, handle);
        }
        ++g_menu_item_count;
    }
    if (log) { std::fprintf(log, "B19b: %u menu items ready\n", g_menu_item_count); std::fclose(log); }
}

// B17 — the set of 64KB granules the faithful frontend path needs MEM_COMMIT
// at once. Two live BELOW the wedge (the MASHED .text getter/draw granules,
// claimed by Compat/StandaloneRvaThunks); the rest are MASHED .data/.rdata/.bss
// granules inside the wedge range. Kept in one table so the diagnostic dumper,
// the deterministic reservation, and the wedge all agree on the target set.
struct NamedGranule { std::uintptr_t base; const char* what; };
constexpr NamedGranule kNeededGranules[] = {
    { 0x00420000u, ".text getters (0x0042b8b0/c0, credits 0x0042d5a0)" },
    { 0x00470000u, ".text Im2D draws (0x00472c60/2f40, 0x004730b0)"    },
    { 0x005c0000u, ".rdata scale consts (1/640 @5cd5a8, 1/480 @5cc560)" },
    { 0x00630000u, ".data boot params (0x00636ae8) + timer (0x0063d558)" },
    { 0x00670000u, ".data race-state array (0x0067ea10)"                },
    { 0x007d0000u, ".data RW device slot (*(0x007d3ff8)) — B15 bridge"  },
    { 0x007f0000u, ".bss big buffer (0x007f0f60) + input (0x007f1044)"  },
    { 0x00890000u, ".bss menu-entry array + vtx buffer (0x00898a20/ac0)"},
};

// B17 — walk the VirtualQuery region map across the whole low-address arena
// (0x00400000..0x00a00000) and log every region's state/type/protect. Called
// at WinMain entry, immediately before InitD3D9, and immediately after, so the
// cold-start lottery (which granules d3d9 / the heap / DLLs claim, and when)
// becomes a deterministic, diffable record instead of guesswork. Also prints a
// compact one-line state of each kNeededGranules entry, prefixed so a harness
// can grep it per phase.
void DumpRegionMap(const char* tag) {
    std::FILE* log = std::fopen(kLogPath, "a");
    if (!log) return;
    constexpr std::uintptr_t kLo = 0x00400000u;
    constexpr std::uintptr_t kHi = 0x00a00000u;
    std::fprintf(log, "\n=== B17 region map [%s] 0x%08X..0x%08X ===\n",
                 tag, static_cast<unsigned>(kLo), static_cast<unsigned>(kHi - 1));
    std::uintptr_t a = kLo;
    std::size_t free_bytes = 0, commit_bytes = 0, reserve_bytes = 0;
    while (a < kHi) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<LPVOID>(a), &mbi, sizeof(mbi)) == 0) break;
        const std::uintptr_t rbase = reinterpret_cast<std::uintptr_t>(mbi.BaseAddress);
        const std::size_t    rsize = mbi.RegionSize;
        const char* state =
            mbi.State == MEM_COMMIT  ? "COMMIT " :
            mbi.State == MEM_RESERVE ? "RESERVE" :
            mbi.State == MEM_FREE    ? "FREE   " : "?      ";
        const char* type =
            mbi.Type  == MEM_IMAGE   ? "IMAGE"   :
            mbi.Type  == MEM_MAPPED  ? "MAPPED"  :
            mbi.Type  == MEM_PRIVATE ? "PRIVATE" : "-";
        // Only log regions that intersect our arena (clip the trailing one).
        if (rbase < kHi) {
            // For MEM_MAPPED regions, resolve the backing file so we know what
            // is squatting in the arena (NO-GUESSING). GetMappedFileName needs
            // a committed address inside the region.
            char fn[256] = "";
            if (mbi.Type == MEM_MAPPED && mbi.State == MEM_COMMIT) {
                char raw[MAX_PATH] = "";
                if (GetMappedFileNameA(GetCurrentProcess(),
                                       reinterpret_cast<LPVOID>(rbase),
                                       raw, MAX_PATH) > 0) {
                    // Keep just the trailing filename to stay readable.
                    const char* slash = std::strrchr(raw, '\\');
                    std::snprintf(fn, sizeof(fn), "  <%s>", slash ? slash + 1 : raw);
                } else {
                    std::snprintf(fn, sizeof(fn), "  <pagefile/anon-section>");
                }
            }
            std::fprintf(log, "  0x%08X +0x%08X  %s %-7s protect=0x%03lX%s\n",
                         static_cast<unsigned>(rbase),
                         static_cast<unsigned>(rsize),
                         state, type,
                         static_cast<unsigned long>(mbi.Protect), fn);
        }
        if (mbi.State == MEM_FREE)         free_bytes    += rsize;
        else if (mbi.State == MEM_COMMIT)  commit_bytes  += rsize;
        else if (mbi.State == MEM_RESERVE) reserve_bytes += rsize;
        // Advance to the next region; guard against zero-size loops.
        std::uintptr_t next = rbase + rsize;
        if (next <= a) next = a + 0x1000u;
        a = next;
    }
    std::fprintf(log, "  --- totals: free=%zuKB commit=%zuKB reserve=%zuKB ---\n",
                 free_bytes / 1024, commit_bytes / 1024, reserve_bytes / 1024);
    // Per-needed-granule one-liners (greppable: "B17-GRAN [tag]").
    for (const auto& g : kNeededGranules) {
        MEMORY_BASIC_INFORMATION mbi{};
        const char* st = "QUERYFAIL";
        if (VirtualQuery(reinterpret_cast<LPVOID>(g.base), &mbi, sizeof(mbi))) {
            st = mbi.State == MEM_COMMIT  ? "COMMIT"  :
                 mbi.State == MEM_RESERVE ? "RESERVE" :
                 mbi.State == MEM_FREE    ? "FREE"    : "?";
        }
        std::fprintf(log, "  B17-GRAN [%s] 0x%08X %-7s  %s\n",
                     tag, static_cast<unsigned>(g.base), st, g.what);
    }
    std::fclose(log);
}

// B7: VirtualAlloc-map the MASHED data-section address range so reimpls
// dereferencing fixed RVAs (e.g. 0x00898ac4 in MenuEntryArrayInit) succeed
// with zeroed memory instead of AV. Writes a log line on success/failure.
// Failure is non-fatal — the title-screen render still runs without the
// wedge; we just can't call most Boot/Frontend/HUD reimpls from the
// standalone yet.
// ── WEDGE TRAP (MASHED_WEDGE_TRAP=1) ────────────────────────────────────────
// Intent: make stale MASHED-absolute derefs FAULT instead of silently returning
// whatever byte happens to live at that address, so a single run enumerates the
// tunnels that are actually LIVE. See re/analysis/RVA_TUNNEL_AUDIT_2026-08-21.md
// (547 tunnels across 84 exe TUs), motivated by the RwMatrixRotate constants
// (0x005cd7a8 / 0x005cc320) reading 0 for seven weeks and freezing steering.
//
// MEASURED RESULT — this trap does NOT work, and the reason is worth keeping:
// the addresses are not in a runtime wedge at all. MapMashedDataSection() FAILS
// ("wedge status = INACTIVE (VirtualAlloc failed)", 0 granules covered of 80)
// because mashed_re.exe's OWN IMAGE already covers the range: ImageBase
// 0x00010000, SizeOfImage 0xCBD000 (12.74 MB), with an 11.9 MB .data spanning
// 0x00160000..0x00CBDAE8. VirtualQuery on the granules below returns
// State=MEM_COMMIT Type=MEM_IMAGE. So every MASHED address the port derefs
// lands inside our own .data, and PAGE_NOACCESS on them would protect the exe's
// real data. The MEM_IMAGE guard below therefore arms 0 granules by design.
//
// Kept because it is the cheapest way to re-derive that fact, and because the
// handler is the right shape if a future build gives the tunnels their own
// mapping. To actually trap them, the exe must first stop overlapping the MASHED
// range (relink at a base/size that does not span 0x00400000-0x00A00000).
static DWORD g_wedgeProt = PAGE_READWRITE;   // PAGE_NOACCESS when trapping
static long  g_wedgeHits = 0;

static LONG CALLBACK WedgeTrapHandler(EXCEPTION_POINTERS* ep) {
    if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION)
        return EXCEPTION_CONTINUE_SEARCH;
    const std::uintptr_t addr =
        static_cast<std::uintptr_t>(ep->ExceptionRecord->ExceptionInformation[1]);
    if (addr < kMashedDataBase || addr >= kMashedDataBase + kMashedDataSize)
        return EXCEPTION_CONTINUE_SEARCH;      // not ours — let it crash normally

    const std::uintptr_t page = addr & ~static_cast<std::uintptr_t>(0xFFFu);
    DWORD old = 0;
    if (!VirtualProtect(reinterpret_cast<LPVOID>(page), 0x1000, PAGE_READWRITE, &old))
        return EXCEPTION_CONTINUE_SEARCH;      // cannot recover — report normally

    ++g_wedgeHits;
    if (std::FILE* lf = std::fopen("wedge_trap.log", "a")) {
        std::fprintf(lf, "TUNNEL addr=0x%08X page=0x%08X eip=0x%08X op=%s\n",
                     static_cast<unsigned>(addr), static_cast<unsigned>(page),
                     static_cast<unsigned>(ep->ContextRecord->Eip),
                     ep->ExceptionRecord->ExceptionInformation[0] ? "write" : "read");
        std::fclose(lf);
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}

bool MapMashedDataSection() {
    std::FILE* log = std::fopen(kLogPath, "a");
    if (GetEnvironmentVariableA("MASHED_WEDGE_TRAP", nullptr, 0) != 0) {
        g_wedgeProt = PAGE_NOACCESS;
        AddVectoredExceptionHandler(1, WedgeTrapHandler);
        // The granule walk below covers 0 granules in practice (measured: "0
        // covered, 80 blocked") because B17_TlsReserve has already reserved the
        // interesting ones at TLS time, so setting the VirtualAlloc protection
        // alone is inert. Protect the TLS-reserved granules directly instead.
        // Restricted to OUR granules on purpose: blanket-protecting the whole
        // 0x00500000-0x009fffff range would also hit loader/heap pages that are
        // legitimately in use.
        int armed = 0;
        for (std::size_t i = 0;
             i < sizeof(kB17ReserveBases) / sizeof(kB17ReserveBases[0]); ++i) {
            const std::uintptr_t base = kB17ReserveBases[i];
            if (base < kMashedDataBase || base >= kMashedDataBase + kMashedDataSize)
                continue;                       // outside the wedge (handled elsewhere)
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(reinterpret_cast<LPVOID>(base), &mbi, sizeof(mbi)) == 0)
                continue;
            if (log)
                std::fprintf(log, "  wedge-trap: granule 0x%08X state=0x%X type=0x%X "
                                  "prot=0x%X size=0x%X\n",
                             static_cast<unsigned>(base), mbi.State, mbi.Type,
                             mbi.Protect, static_cast<unsigned>(mbi.RegionSize));
            if (mbi.Type == MEM_IMAGE || mbi.Type == MEM_MAPPED)
                continue;                       // never touch image/mapped
            // B17_TlsReserve only RESERVEs, so these arrive MEM_RESERVE and
            // VirtualProtect would fail on uncommitted pages — commit first.
            if (mbi.State == MEM_RESERVE) {
                if (!VirtualAlloc(reinterpret_cast<LPVOID>(base), 0x10000,
                                  MEM_COMMIT, PAGE_READWRITE)) {
                    if (log) std::fprintf(log, "    commit failed (err %lu)\n",
                                          GetLastError());
                    continue;
                }
            } else if (mbi.State == MEM_FREE) {
                if (!VirtualAlloc(reinterpret_cast<LPVOID>(base), 0x10000,
                                  MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) {
                    if (log) std::fprintf(log, "    alloc failed (err %lu)\n",
                                          GetLastError());
                    continue;
                }
            }
            DWORD old = 0;
            if (VirtualProtect(reinterpret_cast<LPVOID>(base), 0x10000,
                               PAGE_NOACCESS, &old)) {
                ++armed;
                if (log) std::fprintf(log, "    -> armed (was prot 0x%X)\n", old);
            } else if (log) {
                std::fprintf(log, "    protect failed (err %lu)\n", GetLastError());
            }
        }
        if (log) std::fprintf(log, "\nWEDGE TRAP ARMED: %d granule(s) PAGE_NOACCESS, "
                                   "faults logged to wedge_trap.log\n", armed);
    }
    // Probe each 64KB allocation-granule and find which ones are free vs
    // already mapped. The MASHED .data spans 0x00500000..0x009fffff but the
    // standalone may have DLL imports / loader-placed pages somewhere in
    // that range. Walk granule-by-granule and allocate each free one
    // separately. Any granule that's already mapped is logged but skipped
    // (a subsequent reimpl that derefs into it may still AV — but at least
    // we'll have covered everything we could).
    constexpr std::uintptr_t kGran = 0x10000u; // 64KB allocation granularity
    std::uintptr_t covered = 0, blocked = 0, blocked_first = 0;
    for (std::uintptr_t a = kMashedDataBase;
         a < kMashedDataBase + kMashedDataSize;
         a += kGran) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<LPVOID>(a), &mbi, sizeof(mbi)) == 0) {
            // Query failed — assume the granule is unavailable.
            ++blocked;
            if (!blocked_first) blocked_first = a;
            continue;
        }
        if (mbi.State == MEM_FREE) {
            void* p = VirtualAlloc(
                reinterpret_cast<LPVOID>(a),
                kGran,
                MEM_RESERVE | MEM_COMMIT,
                g_wedgeProt);
            if (p) ++covered;
            else { ++blocked; if (!blocked_first) blocked_first = a; }
        } else if (mbi.State == MEM_RESERVE) {
            // Lazy-reserved (typically by process heap). Commit on top of
            // the reservation so reimpls can write there.
            void* p = VirtualAlloc(
                reinterpret_cast<LPVOID>(a),
                kGran,
                MEM_COMMIT,
                g_wedgeProt);
            if (p) ++covered;
            else { ++blocked; if (!blocked_first) blocked_first = a; }
        } else {
            // MEM_COMMIT (image / mapped / explicit) — leave alone.
            ++blocked;
            if (!blocked_first) blocked_first = a;
        }
    }
    if (log) {
        std::fprintf(log,
                     "\nMilestone B7: granule walk over 0x%08X..0x%08X — "
                     "%zu granules covered, %zu blocked%s%s\n",
                     static_cast<unsigned>(kMashedDataBase),
                     static_cast<unsigned>(kMashedDataBase + kMashedDataSize - 1),
                     covered, blocked,
                     blocked ? " (first blocked at 0x" : "",
                     blocked ? "" : "");
        if (blocked) {
            std::fprintf(log, "Milestone B7: first blocked granule = 0x%08X\n",
                         static_cast<unsigned>(blocked_first));
        }
    }
    g_mashed_data_mapped = (covered > 0);
    if (log) {
        std::fprintf(log,
                     "Milestone B7: g_mashed_data_mapped = %s\n",
                     g_mashed_data_mapped ? "true (partial)" : "false");
        std::fclose(log);
    }
    return g_mashed_data_mapped;
}

// Forward declarations for reimpls in linked .cpp files. All of these are
// safe to call standalone provided the Phase G wedge covers the MASHED-data
// addresses they touch. Verified bit-identical via Frida diff under the .asi
// path; here they run against our VirtualAlloc'd window instead of MASHED's.
extern "C" void          __cdecl MenuEntryArrayInit();       // Frontend/MenuInit.cpp
extern "C" std::uint32_t __cdecl GameStateFlagGet();         // Boot/GameStateCluster.cpp
extern "C" int           __cdecl StatePhaseIsTwo();          // Boot/GameStateCluster.cpp
extern "C" int           __cdecl RaceEndConstGet();          // Boot/GameStateCluster.cpp
extern "C" void          __cdecl StatePhaseSubSet(std::uint32_t);  // Boot/GameStateCluster.cpp
extern "C" std::uint32_t __cdecl RaceInterruptFlagGet();     // Boot/GameStateCluster.cpp
extern "C" void          __cdecl RaceStateArrayZero();       // Boot/GameStateCluster.cpp
extern "C" void          __cdecl TimerSlotClear();           // Util/TimerInit.cpp
extern "C" void          __cdecl BootDefaultParamsInit();    // Boot/BootLowRvaCluster.cpp
extern "C" void          __cdecl DefaultParam_SetField04();  // Boot/BootLowRvaCluster.cpp
extern "C" void          __cdecl DefaultParam_SetField08();  // Boot/BootLowRvaCluster.cpp
extern "C" void          __cdecl DefaultParam_SetField00();  // Boot/BootLowRvaCluster.cpp
extern "C" int           __cdecl MainLoopInit();             // Boot/FrameDispatch.cpp

// B7: call a single pure-leaf reimpl to verify the data-section wedge works.
// Writes the first and last entry's offset-0 dword via the reimpl, then reads
// them back and confirms they're zero (the reimpl is a zero-fill). If the
// wedge is inactive or the reimpl crashes, the log line is missing.
void VerifyDataSectionWedgeViaReimpl() {
    std::FILE* prelog = std::fopen(kLogPath, "a");
    if (prelog) {
        std::fprintf(prelog,
                     "\nMilestone B7: wedge status = %s\n",
                     g_mashed_data_mapped ? "ACTIVE" : "INACTIVE (VirtualAlloc failed)");
        std::fclose(prelog);
    }
    if (!g_mashed_data_mapped) return;
    // Probe the MenuEntryArrayInit working range BEFORE poisoning to detect
    // blocked granules. If any 64KB granule in 0x00898000..0x008990df is
    // missing, the reimpl will AV. Log the per-granule state so a coverage
    // failure is visible.
    constexpr std::uintptr_t kArrayBase = 0x00898ac0u;
    constexpr std::uintptr_t kArrayEnd  = 0x008990dcu;
    std::FILE* clog = std::fopen(kLogPath, "a");
    if (clog) {
        std::fprintf(clog, "Milestone B7: checking MenuEntryArrayInit range "
                           "0x%08X..0x%08X granule coverage:\n",
                     static_cast<unsigned>(kArrayBase),
                     static_cast<unsigned>(kArrayEnd));
        // 64KB granule boundaries: 0x00890000, 0x008a0000.
        for (std::uintptr_t g = (kArrayBase & ~0xFFFFu);
             g <= ((kArrayEnd - 1) & ~0xFFFFu);
             g += 0x10000) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(reinterpret_cast<LPVOID>(g), &mbi, sizeof(mbi))) {
                const char* state =
                    mbi.State == MEM_COMMIT  ? "COMMIT"  :
                    mbi.State == MEM_RESERVE ? "RESERVE" :
                    mbi.State == MEM_FREE    ? "FREE"    : "?";
                const char* type =
                    mbi.Type  == MEM_IMAGE   ? "IMAGE"   :
                    mbi.Type  == MEM_MAPPED  ? "MAPPED"  :
                    mbi.Type  == MEM_PRIVATE ? "PRIVATE": "-";
                std::fprintf(clog, "  granule 0x%08X: %s/%s (protect=0x%lX)\n",
                             static_cast<unsigned>(g), state, type,
                             static_cast<unsigned long>(mbi.Protect));
            } else {
                std::fprintf(clog, "  granule 0x%08X: VirtualQuery failed\n",
                             static_cast<unsigned>(g));
            }
        }
        std::fclose(clog);
    }
    // Pre-poison the range the reimpl is supposed to zero so we can confirm
    // the writes actually happened. Both the poison write and the reimpl
    // are SEH-wrapped: if a granule in the range is blocked, the AV is
    // caught and the process survives. This used to be fatal back when we
    // committed every MEM_RESERVE granule blindly (which corrupted d3d9's
    // lazy-reserved memory). The current wedge only commits MEM_FREE
    // granules, so we accept that some reimpls will AV here.
    __try {
        for (std::uintptr_t a = kArrayBase; a < kArrayEnd; a += 4) {
            *reinterpret_cast<std::uint32_t*>(a) = 0xDEADBEEFu;
        }
        MenuEntryArrayInit();
        const std::uint32_t v0   = *reinterpret_cast<std::uint32_t*>(0x00898ac0u);
        const std::uint32_t v40  = *reinterpret_cast<std::uint32_t*>(0x00898ae8u);
        const std::uint32_t v29  = *reinterpret_cast<std::uint32_t*>(0x008990acu);
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                         "Milestone B7: MenuEntryArrayInit() returned without AV.\n"
                         "  entry 0 [0x00898ac0] = 0x%08X (expect 0)\n"
                         "  entry 0 [0x00898ae8] = 0x%08X (expect 0)\n"
                         "  entry 29[0x008990ac] = 0x%08X (expect 0)\n",
                         v0, v40, v29);
            std::fclose(log);
        }
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                         "Milestone B7: MenuEntryArrayInit() AV'd (target "
                         "granule 0x00890000 not in wedge — see coverage above).\n");
            std::fclose(log);
        }
    }
}

// B10 (Phase G): execute MASHED's frontend-boot data-init sequence using the
// VirtualAlloc'd wedge. Pure-leaf reimpls that only touch MASHED globals are
// safe; tunnel reimpls (functions whose body just JMPs to MASHED's RVA) are
// either skipped or inlined here with a standalone-safe replacement.
//
// Sequence per re/analysis/skeleton_call_tree.md WinMainEntry path:
//   1. DataZeroFill_StandaloneInline — zero 0xdce9 DWORDs at 0x007f0f60.
//      The packaged reimpl is a tunnel that calls MASHED 0x004924f0; we
//      inline the memset here so the standalone doesn't need to jump
//      into MASHED's code section.
//   2. BootDefaultParamsInit — writes 5 floats to the 0x00636ae8 cluster.
//   3. DefaultParam_SetField00/04/08 — writes 0.7f to 0x007f0f00/04/08.
//   4. RaceStateArrayZero — zeroes 12 DWORDs at 0x0067ea10.
//   5. MenuEntryArrayInit — zeroes 30 entries × 52 bytes at 0x00898ac0.
//   6. TimerSlotClear — zeroes 0x0063d558.
//   7. MainLoopInit — sets game-loop exit flag, game state, frame counters.
//
// Each step writes diagnostics to mashed_re.log. The chain halts on any
// AV (process dies) — log shows last good step.
void ExecuteFrontendBootChain() {
    std::FILE* log = std::fopen(kLogPath, "a");
    if (!log) return;
    std::fprintf(log, "\nMilestone B10: frontend boot chain start\n");
    std::fflush(log);

    // Step 1: DataZeroFill replacement. Original at 0x004924f0 zero-fills
    // 0xdce9 dwords (= ~220 KB) at 0x007f0f60. Reimpl in SubsystemInit.cpp
    // is a tunnel; for standalone we do the memset directly.
    constexpr std::uintptr_t kBigBufBase = 0x007f0f60u;
    constexpr std::size_t    kBigBufDw   = 0xdce9u;        // 56553 dwords
    constexpr std::size_t    kBigBufSz   = kBigBufDw * 4u; // 226212 bytes
    // The 226 KB span (0x007f0f60..+0x373a4) crosses 4 granules; the wedge maps
    // them only partially on most cold-starts (d3d9 placement variance — e.g.
    // 35/80 granules this run). The earlier single-granule VirtualQuery
    // pre-check passed when 0x007f0000 was committed but a LATER granule was
    // blocked, so the memset walked into unmapped memory and AV'd. SEH does not
    // reliably catch hardware faults under /EHsc, so don't rely on it: walk the
    // span granule-by-granule and zero ONLY committed, accessible granules. This
    // cannot AV regardless of EH model.
    {
        // B17: PAGE-granular (4KB), not 64KB-granule. The earlier granule-aware
        // version VirtualQuery'd the granule BASE but memset the whole sub-span —
        // which AV'd when a foreign sub-granule mapping (a READONLY NLS section
        // view spilling into the granule) poisoned a page mid-span (the B17 region
        // maps proved this; it was a remaining ~20% cold-start crash site). Query
        // and zero each 4KB page independently so a poisoned page is skipped, not
        // walked into. SEH-wrapped as belt-and-suspenders.
        std::size_t zeroed = 0, skipped = 0;
        const std::uintptr_t spanEnd = kBigBufBase + kBigBufSz;
        __try {
            for (std::uintptr_t p = kBigBufBase; p < spanEnd; p += 0x1000u) {
                const std::uintptr_t pe = (p + 0x1000u < spanEnd) ? (p + 0x1000u) : spanEnd;
                MEMORY_BASIC_INFORMATION gm{};
                const bool ok =
                    VirtualQuery(reinterpret_cast<LPVOID>(p), &gm, sizeof(gm)) != 0 &&
                    gm.State == MEM_COMMIT &&
                    (gm.Protect & (PAGE_READWRITE | PAGE_WRITECOPY |
                                   PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0 &&
                    (gm.Protect & (PAGE_GUARD | PAGE_NOACCESS)) == 0;
                if (ok) { std::memset(reinterpret_cast<void*>(p), 0, pe - p); zeroed += pe - p; }
                else    { skipped += pe - p; }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            // A page flipped state between query and memset — extremely unlikely,
            // but keep the chain alive.
        }
        std::fprintf(log, "  [1] DataZeroFill (page-granular): zeroed %zu, skipped %zu bytes\n",
                     zeroed, skipped);
    }
    std::fflush(log);

    // Step 2: BootDefaultParamsInit. Writes 5 floats at 0x636ae8 cluster.
    // Probe the target granule before the call so a failure here shows the
    // wedge coverage rather than just AV'ing silently.
    {
        MEMORY_BASIC_INFORMATION mbi2{};
        if (VirtualQuery(reinterpret_cast<LPVOID>(0x00630000u), &mbi2, sizeof(mbi2))) {
            std::fprintf(log, "  [2-pre] 0x00630000 state=0x%08lX protect=0x%08lX\n",
                         static_cast<unsigned long>(mbi2.State),
                         static_cast<unsigned long>(mbi2.Protect));
            std::fflush(log);
        }
    }
    __try {
        BootDefaultParamsInit();
        std::fprintf(log, "  [2] BootDefaultParamsInit OK\n");
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [2] BootDefaultParamsInit AV'd (target 0x00636ae8 not in wedge)\n");
    }
    std::fflush(log);

    // Step 3: DefaultParam_SetField00/04/08. Each writes 0.7f at 0x007f0f0X.
    __try {
        DefaultParam_SetField00();
        DefaultParam_SetField04();
        DefaultParam_SetField08();
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [3] DefaultParam_SetField00/04/08 AV'd\n");
        std::fflush(log);
    }
    std::fprintf(log, "  [3] DefaultParam_SetField00/04/08 OK; readback "
                 "0x007f0f00=0x%08X 04=0x%08X 08=0x%08X (expect 0x3f333333)\n",
                 *reinterpret_cast<std::uint32_t*>(0x007f0f00u),
                 *reinterpret_cast<std::uint32_t*>(0x007f0f04u),
                 *reinterpret_cast<std::uint32_t*>(0x007f0f08u));
    std::fflush(log);

    // Step 4: RaceStateArrayZero. Zeroes 12 dwords at 0x0067ea10.
    __try {
        RaceStateArrayZero();
        std::fprintf(log, "  [4] RaceStateArrayZero OK; readback "
                     "0x0067ea10=0x%08X 0x0067ea14=0x%08X (expect 0)\n",
                     *reinterpret_cast<std::uint32_t*>(0x0067ea10u),
                     *reinterpret_cast<std::uint32_t*>(0x0067ea14u));
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [4] RaceStateArrayZero AV'd (target 0x0067ea10 not in wedge)\n");
    }
    std::fflush(log);

    // Step 5: MenuEntryArrayInit — already verified by B7; call it again
    // here as part of the canonical boot order.
    __try {
        MenuEntryArrayInit();
        std::fprintf(log, "  [5] MenuEntryArrayInit OK; readback "
                     "0x00898ac0=0x%08X (expect 0)\n",
                     *reinterpret_cast<std::uint32_t*>(0x00898ac0u));
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [5] MenuEntryArrayInit AV'd\n");
    }
    std::fflush(log);

    // Step 6: TimerSlotClear. Zeroes 0x0063d558.
    __try {
        TimerSlotClear();
        std::fprintf(log, "  [6] TimerSlotClear OK; readback "
                     "0x0063d558=0x%08X (expect 0)\n",
                     *reinterpret_cast<std::uint32_t*>(0x0063d558u));
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [6] TimerSlotClear AV'd (target 0x0063d558 not in wedge)\n");
    }
    std::fflush(log);

    // Step 7: MainLoopInit. Sets game-loop exit flag, state=1, frame ctrs.
    // Internally calls FUN_00495110, FUN_0042b920, FUN_00433240, etc. via
    // raw RVA. Those land in our wedge but contain zero bytes — interpreted
    // as ADD [EAX],AL (also 00) which usually crashes. Wrap in SEH to keep
    // the chain alive even if MainLoopInit hits a callee tunnel.
    __try {
        const int r = MainLoopInit();
        std::fprintf(log, "  [7] MainLoopInit returned %d\n", r);
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(log, "  [7] MainLoopInit AV'd (expected: tunnels into "
                     "MASHED code section via FUN_00495110 etc.)\n");
    }

    std::fprintf(log, "Milestone B10: frontend boot chain complete\n");
    std::fclose(log);
}

}  // namespace

// [D4-FU-SPANINIT-WRITERS] bind points for Race/GameFlow.cpp's MASHED_SAVE_FIRSTRUN_WRITERS: the slot
// types FUN_00497450 tests ([0x007e96fc + i*0x200] != 0), and a window-less derive for the save
// round-trip harness, which runs before WinMain reaches InitDirectInput.
extern "C" int ExeInput_SlotsDerived() { return g_input_slots_derived ? 1 : 0; }
extern "C" int ExeInput_SlotType(int i) { return (i >= 0 && i < 4) ? g_input_slot_type[i] : 0; }
extern "C" int ExeInput_DeriveSlotsHeadless() {
    if (!g_dinput) {
        const HRESULT hr = DirectInput8Create(GetModuleHandleA(nullptr), DIRECTINPUT_VERSION, IID_IDirectInput8A,
                                              reinterpret_cast<void**>(&g_dinput), nullptr);
        if (FAILED(hr) || !g_dinput) { g_dinput = nullptr; return 0; }
    }
    DeriveInputSlots();
    return 1;
}
namespace mashed_re { namespace Race { void GameFlow_BootSpan(unsigned char span[0x520]); } }
namespace mashed_re { namespace Frontend { void Nav_GameStateSeedSpan(const unsigned char* span); } }

// [PORT-TOP-02] The hand-written top level, split into the pieces the MASHED_ORIG_TOP knob path
// (Match/PortTop_00492370.cpp) binds as stand-ins for the original WinMain 0x00492370 and run function
// run function 0x00492290. WinMain below calls them in the same order as before the split, so the default path is the
// same code sequence. verify/porttop_20261108/BINDINGS.tsv lists which original callee each piece stands in for.
static int s_nav_demo_phase = 0;

// exe prelude: asset root, log truncate, harness knobs, frontend piz preload, DPI awareness.
static void HandTop_Prelude() {
    ApplyResolutionEnv();   // MASHED_HIRES=1 -> 1280x960 (else 640x480); before window+device
    // Self-locating asset root. Every data path in this exe (and the log) is
    // relative to the REPO ROOT ("original/TOASTART/..."), so a launch whose
    // cwd is elsewhere (Explorer double-click binds cwd to the exe dir) used
    // to come up asset-less (title 'slot 0/(none)', empty blue panel). If the
    // marker archive is not visible from the inherited cwd, walk up from the
    // exe's own directory (mashedmod\build -> mashedmod -> repo root) until it
    // is, and chdir there. A cwd that already has the assets wins untouched.
    {
        // MASHED_ROOT (abs path to the main repo) lets a worktree build read the
        // main repo's original/ assets WITHOUT a junction — junctions into a
        // worktree are how `git worktree remove --force` wiped original/ once
        // (re/diag/KNOWN_ISSUES.md WORKTREE-SYMLINK-WIPE). Set it for worktree runs.
        {
            char rootEnv[MAX_PATH] = {};
            if (GetEnvironmentVariableA("MASHED_ROOT", rootEnv, sizeof(rootEnv)) > 0)
                SetCurrentDirectoryA(rootEnv);
        }
        const char kMarker[] = "original\\TOASTART\\Common\\Frontend.piz";
        if (GetFileAttributesA(kMarker) == INVALID_FILE_ATTRIBUTES) {
            char dir[MAX_PATH];
            const DWORD n = GetModuleFileNameA(nullptr, dir, MAX_PATH);
            if (n > 0 && n < MAX_PATH) {
                for (int up = 0; up < 7; ++up) {   // exe name + 6 parent hops
                    char* slash = std::strrchr(dir, '\\');
                    if (!slash) break;
                    *slash = '\0';
                    char probe[MAX_PATH];
                    if (std::snprintf(probe, sizeof(probe), "%s\\%s", dir,
                                      kMarker) < static_cast<int>(sizeof(probe)) &&
                        GetFileAttributesA(probe) != INVALID_FILE_ATTRIBUTES) {
                        SetCurrentDirectoryA(dir);
                        break;
                    }
                }
            }
        }
    }

    // Truncate the log at session start so subsequent fopen "a" calls
    // build a clean per-run trace.
    {
        std::FILE* clr = std::fopen(kLogPath, "w");
        if (clr) std::fclose(clr);
    }
    mashed_re::Compat::PortStateSeed_Log(kLogPath);   // ON only (PORT-STATE-02)
    mashed_re::Compat::PortStateImage_Log(kLogPath);  // IMG-2-LOADER: the lines held since WinMain (knob path only)
    mashed_re::Compat::PortTopCodePtr_Log(kLogPath);  // PORT-OT-SEED-CODEPTR: the lines held since WinMain
    mashed_re::Compat::CodeTrap_Log(kLogPath);        // IMG-3-TEXT-TRAP: the lines held since WinMain (knob path only)

    // Scripted nav-demo verification harness (in-process input only). Enabled
    // via env var MASHED_NAV_DEMO; drives push/pop/cursor + dumps backbuffer BMPs.
    // R10: latch the deterministic capture clock before anything reads a time.
    g_det_clock = (GetEnvironmentVariableA("MASHED_DETERMINISTIC", nullptr, 0) != 0);
    {
        char fb[16] = {};
        if (GetEnvironmentVariableA("MASHED_DET_FRAMES", fb, sizeof(fb)) > 0)
            g_det_frames_max = static_cast<unsigned>(std::strtoul(fb, nullptr, 10));
    }
    g_nav_demo = (GetEnvironmentVariableA("MASHED_NAV_DEMO", nullptr, 0) != 0);
    g_parity   = (GetEnvironmentVariableA("MASHED_PARITY",   nullptr, 0) != 0);
    g_race_demo= (GetEnvironmentVariableA("MASHED_RACE_DEMO", nullptr, 0) != 0);
    g_pause_demo = (GetEnvironmentVariableA("MASHED_PAUSE_DEMO", nullptr, 0) != 0);
    g_cfgedit_demo = (GetEnvironmentVariableA("MASHED_CFGEDIT_DEMO", nullptr, 0) != 0);
    g_nav_keys = (GetEnvironmentVariableA("MASHED_NAV_KEYS", g_nav_keys_list,
                                          sizeof(g_nav_keys_list)) > 0);
    {
        char gb[16] = {};
        if (GetEnvironmentVariableA("MASHED_NAV_KEYS_GAP", gb, sizeof(gb)) > 0) {
            const int g = std::atoi(gb);
            if (g > 0) g_nav_keys_gap = g;
        }
    }

    // B17: snapshot the low-address arena before ANYTHING runs (no piz heap,
    // no window, no d3d9). This is the pristine layout we get to reserve from.
    DumpRegionMap("winmain-entry");
    {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                "B17-TLS: reserved %ld/%ld needed granules at TLS time "
                "(seen-free; the rest were already occupied by kernel-early NLS)\n",
                g_b17_tls_reserved, g_b17_tls_seen_free);
            std::fprintf(log,
                "B17-PAD: image-pad arena [0x%p .. 0x%p] (exe owns the MASHED RVA range)\n",
                static_cast<void*>(&g_b17_low_arena_pad[0]),
                static_cast<void*>(&g_b17_low_arena_pad[sizeof(g_b17_low_arena_pad) - 1]));
            std::fclose(log);
        }
    }

    // Try to load the frontend asset archive before opening the window so the
    // initial title reflects load state. Failure is non-fatal.
    if (LoadFrontendPiz()) {
        // On success, also extract TEXTURES.TXD and walk its RWS chunk tree.
        // Both write to mashed_re.log; ExtractAndWalkTexturesTxd refines the
        // window title.
        if (ExtractAndWalkTexturesTxd()) {
            // B3: decode the TXD into a flat Texture array and log per-
            // texture metadata. Refines the window title with the decoded
            // texture count.
            (void)DecodeAndDumpTexturesTxd();
        }
    }

    // Wedge (B7) and boot chain (B10) are deferred until AFTER InitD3D9 —
    // see the post-InitD3D9 calls. d3d9 needs unobstructed low-address
    // space to settle CreateDevice, and running our 4-MB wedge before it
    // caused 60%+ cold-start failures.

    // DPI awareness — MUST precede window creation. The compat layer gives
    // MASHED.exe HIGHDPIAWARE (setup_mashed_compat.ps1), so the original
    // renders 1:1 physical pixels. Without the equivalent here, DWM
    // bitmap-stretches our 800x600 window on scaled displays (>100% DPI):
    // the user sees blurred glyphs / fuzzy alpha edges / slight offsets that
    // NO backbuffer-level fix can touch, while the backbuffer dump stays
    // pristine — the exact failure mode of the 2026-06-12 font reports.
    // Per-monitor-v2 when available (multi-monitor correct), else system DPI.
    {
        using SetCtxFn = BOOL(WINAPI*)(HANDLE);
        HMODULE u32 = GetModuleHandleA("user32.dll");
        SetCtxFn setCtx = u32 ? reinterpret_cast<SetCtxFn>(
            GetProcAddress(u32, "SetProcessDpiAwarenessContext")) : nullptr;
        // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 == (HANDLE)-4
        if (!setCtx || !setCtx(reinterpret_cast<HANDLE>(-4))) {
            SetProcessDPIAware();
        }
    }
}

// stand-in job of 0x00499ba0 (window class + window) and 0x004996f0 (show) in the hand top level.
static bool HandTop_CreateWindow(HINSTANCE hInstance, int nCmdShow, int* rc) {
    // Register the window class. Pattern from 0x00499ba0 (Window_Create).
    WNDCLASSEXA wc = {};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr; // we own the backbuffer; don't let GDI clear under us
    wc.lpszClassName = kClassName;
    if (!RegisterClassExA(&wc)) {
        *rc = 1; return false;
    }

    RECT rect = {0, 0, kWidth, kHeight};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    // (window is placed by PlaceDevWindow immediately after creation)

    g_hwnd = CreateWindowExA(
        0,
        kClassName,
        g_windowTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr, nullptr,
        hInstance,
        nullptr);
    if (!g_hwnd) {
        UnregisterClassA(kClassName, hInstance);
        *rc = 2; return false;
    }
    PlaceDevWindow(g_hwnd);

    // Show + paint. Pattern from 0x004996f0 (WindowShow).
    ShowWindow(g_hwnd, nCmdShow);
    UpdateWindow(g_hwnd);
    return true;
}

// M3-E1' librw smoke probe (default path only).
static bool HandTop_Smoke(HINSTANCE hInstance, int* rc_out) {
    // M3-E1' (gate D2): MASHED_LIBRW_SMOKE=1 hands the window to vendored librw
    // instead of our own D3D9 path and runs the E1' acceptance probe. Gated HERE,
    // before InitD3D9, because THAT path cannot coexist with ours — the probe
    // lets librw call Direct3DCreate9 + CreateDevice + Present itself and own the
    // device outright. It runs and exits.
    //
    // The in-loop render path (E2'b step 3, the shipping race renderer) is different
    // and is wired AFTER InitD3D9 below: it adopts our device instead of making one.
    // The smoke probe is default OFF.
    // See re/analysis/LIBRW_SIZING_2026-08.md and LibRw/RwBridge.h.
    if (mashed_re::LibRw::SmokeRequested()) {
        const int rc = mashed_re::LibRw::RunSmoke(g_hwnd, kWidth, kHeight, 600);
        DestroyWindow(g_hwnd);
        UnregisterClassA(kClassName, hInstance);
        *rc_out = rc; return false;
    }
    return true;
}

// stand-in for 0x00492270 (SubsystemInit: RW engine init/open/start, display, viewport): D3D9 device + librw.
static bool HandTop_InitDevice(HINSTANCE hInstance, int* rc) {
    // B17: snapshot the arena right before CreateDevice so we can diff what
    // d3d9 claims against what was free here.
    DumpRegionMap("pre-initd3d9");

    if (!InitD3D9()) {
        DestroyWindow(g_hwnd);
        UnregisterClassA(kClassName, hInstance);
        *rc = 3; return false;
    }

    // B17: snapshot again immediately after CreateDevice. The diff vs
    // pre-initd3d9 is d3d9's real low-address footprint — the granules we must
    // NOT pre-reserve, and the ones we may.
    DumpRegionMap("post-initd3d9");

    // E2'b step 3: bring librw up ADOPTING the device InitD3D9 just made, so the
    // world can be submitted inside our own frame. Must be after InitD3D9 (there
    // is no device to adopt before it) and before any track load (the scene is
    // built from TrackRenderer::Load). librw is the only race renderer for the
    // world, props and cars (the D3D9 fallback and the MASHED_RENDER_LIBRW=0 revert
    // were deleted in D1-residue R3, 2026-10-16), so a failure here is fatal, like
    // InitD3D9 above. RaceSubmit_Init writes its own per-step failure detail to
    // log/librw_race.txt.
    if (!mashed_re::LibRw::RaceSubmit_Init(g_hwnd, g_device, kWidth, kHeight)) {
        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
            std::fprintf(lf, "FATAL: librw race renderer failed to initialise "
                             "(see log/librw_race.txt)\n");
            std::fclose(lf);
        }
        DestroyWindow(g_hwnd);
        UnregisterClassA(kClassName, hInstance);
        *rc = 4; return false;
    }
    return true;
}

// stand-in for 0x00402750 (AppInitialiseOnBootup): data wedge, boot chain, input, audio, movies, frontend.
// [PORT-TOP-04E] HandTop_InitRest is split into five pieces at the call points of AppInitialiseOnBootup, so the
// matched body (Match/PortTop_00402750.cpp, MASHED_ORIG_TOP=1 only) calls each piece where the original calls the
// callee doing that job. The default path runs the five in the same order as before (HandTop_InitRest below).
//   piece 1 HandTop_InitDataInput      at 0x00496e40 PCVS_Init (0x004027c4)
//   piece 2 HandTop_InitMovies         at 0x00495350 HardwareShowIntroVideo (0x00402838)
//   piece 3 HandTop_InitAudio          at 0x004669b0 sound engine init hub
//   piece 4 HandTop_InitRasters        at 0x00403640 BackBuffRasterOpen wrapper ("Calling BackBuffRasterOpen")
//   piece 5 HandTop_InitFrontendAssets at 0x00428390 FrontendStateSet(3)
// Piece 1: data wedge, boot chain, DirectInput keyboard.
static void HandTop_InitDataInput(HINSTANCE hInstance) {
    // B7 (deferred to post-InitD3D9): wedge over whatever low-address
    // granules d3d9 didn't claim. Then verify + run boot chain.
    (void)MapMashedDataSection();
    VerifyDataSectionWedgeViaReimpl();
    ExecuteFrontendBootChain();

    // B11: DirectInput8 keyboard. Failure is non-fatal — render loop still
    // works; the window title just won't reflect key state.
    (void)InitDirectInput(hInstance);
}

// Piece 2: the dsound.dll guard and the boot movies. false (rc = 5) when System32's dsound.dll does not load.
static bool HandTop_InitMovies(HINSTANCE hInstance, int* rc) {
    // D5-SHIM-GUARD-DSOUND: dsound.dll from System32 only, before its first user.
    // DSOUND.dll is no longer a static import (Audio::Init resolves
    // DirectSoundCreate8 with GetProcAddress), and the movie graphs below
    // (MpegVideoTexture's audio-pin Render) let DirectShow load dsound.dll by
    // name, which searches the exe dir first. Loading it here first makes every
    // later by-name load return this module. Fail closed like the delay-load hook:
    // without the System32 copy the exe stops, as the static import used to.
    if (mashed_re::DllGuardLoadSystem32("dsound.dll") == nullptr) {
        DestroyWindow(g_hwnd);
        UnregisterClassA(kClassName, hInstance);
        *rc = 5; return false;
    }

    // [D5-INTROMOVIES] boot movies (FUN_00402750 0x00402838 / 0x0040283f), before
    // the menu music starts. Always (L-63; the MASHED_INTRO_MOVIES knob was deleted by D5-KNOBS-E5-REST).
    RunBootIntroMovies();
    return true;
}

// Piece 3: the exe audio backend, the permanent SFX bank and the menu music.
static void HandTop_InitAudio() {
    // Real audio backend (DirectSound). Non-fatal: if no audio device is
    // present, RaceSession's ambience becomes a logged no-op.
    (void)mashed_re::Audio::Init(g_hwnd);
    // Preload the permanent SFX bank (permdict.rws: menu clicks, countdown,
    // power-up/impact one-shots, the eng1..eng4 engine loops, musicloop1) for
    // menu + race SFX, engine, and menu music.
    mashed_re::Audio::SfxLoadBank(
        "original/toastaudio/pc/audio/pcdics/permdict.rws");
    // Boot into the frontend with menu music (permdict musicloop1). The
    // music-state controller switches this to the cdaudio race track on the
    // Race state edge and back to menu on exit.
    mashed_re::Audio::MusicSetState(mashed_re::Audio::MusicState::Menu);
}

// Piece 4: the wedge probe, the texture upload, the B15 Im2D bridge and the B16 RVA thunks.
static void HandTop_InitRasters() {
    // B14: one-time wedge probe — write a test byte to MASHED's input
    // active byte (0x007f1044) and read it back. If the wedge has the
    // 0x007f0000 granule committed, the readback will match; otherwise
    // the write AVs and SEH catches it. Either way, log the outcome.
    {
        std::FILE* log = std::fopen(kLogPath, "a");
        bool ok = false;
        std::uint8_t readback = 0;
        __try {
            *reinterpret_cast<volatile std::uint8_t*>(0x007f1044u) = 0xA5u;
            readback = *reinterpret_cast<volatile std::uint8_t*>(0x007f1044u);
            *reinterpret_cast<volatile std::uint8_t*>(0x007f1044u) = 0u;
            ok = (readback == 0xA5u);
        } __except(EXCEPTION_EXECUTE_HANDLER) {
            ok = false;
        }
        if (log) {
            std::fprintf(log,
                         "\nMilestone B14: MASHED input-globals wedge probe = %s "
                         "(wrote 0xA5 to 0x007f1044, readback=0x%02X)\n",
                         ok ? "OK" : "FAIL",
                         readback);
            std::fclose(log);
        }
    }

    // B5/B6: now that D3D9 is up and the TXD is decoded, upload textures into
    // QuadRenderer slot(s). B6 default uploads just 'main' to slot 0 for the
    // title-screen MVP; B5 fallback uploads all 8 textures into a 4x2 atlas
    // when kTitleMode is false. Failure is non-fatal — the frame loop still
    // runs and shows a teal clear, just without quads on top.
    // B13: always upload all textures so PgUp/PgDn can cycle through them in
    // title mode. The B5 atlas-grid layout vs. B6 title-screen layout is a
    // render-time choice (still controlled by kTitleMode), not an upload-time
    // one. UploadTitleTextureForLogo() is retained for the comment + slot-0
    // contract but UploadAllTexturesForAtlas() supersedes it.
    (void)UploadAllTexturesForAtlas();

    // B15: install the RW Im2D -> D3D9 bridge. Points *(0x007d3ff8) at a fake RW
    // device so the frontend's C3 Im2D draw reimpls (HudIm2DQuad, ChromeBaseDraw,
    // ...) render through our D3D9 device instead of AV'ing on a null RW device.
    // Requires the Phase-G wedge to cover the 0x007d0000 granule; logs the result.
    {
        g_bridge_installed = mashed_re::D3d9Render::RwIm2DBridge_Install(g_device);
        if (g_bridge_installed && g_atlas_slot_count > 0) {
            // Register slot 0's uploaded texture under the demo handle so the
            // textured bridge draw can bind it.
            mashed_re::D3d9Render::RwIm2DBridge_RegisterTexture(
                kBridgeTitleHandle, g_quad_renderer.slot_texture(0));
        }
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                         "\nMilestone B15: RW Im2D->D3D9 bridge install = %s "
                         "(fake RW device at *(0x007d3ff8); HudIm2DQuad routes to D3D9)\n",
                         g_bridge_installed ? "OK" : "FAILED (wedge gap at 0x007d0000)");
            std::fclose(log);
        }
    }

    // B16: install standalone RVA thunks so MASHED's real MenuChromeShellA
    // (0x0042e3a0) can run here. It calls the C3 Im2D draws + screen getters by
    // absolute MASHED RVA — unmapped in the standalone — so we map the .text
    // granules and write JMP thunks to our reimpls/stubs, plus restore the
    // .rdata scale constants (1/640, 1/480) the scaled draws read directly.
    {
        using namespace mashed_re::Compat;
        const bool map_text  = StandaloneThunks_MapRange(0x00420000u, 0x60000u); // 0x00420000..0x0047ffff
        const bool map_scale = StandaloneThunks_MapRange(0x005c0000u, 0x10000u);
        bool scale_ok = false;
        if (map_scale) {
            __try {
                *reinterpret_cast<volatile std::uint32_t*>(0x005cd5a8u) = 0x3ACCCCCDu; // 1/640
                *reinterpret_cast<volatile std::uint32_t*>(0x005cc560u) = 0x3B088889u; // 1/480
                scale_ok = true;
            } __except(EXCEPTION_EXECUTE_HANDLER) { scale_ok = false; }
        }
        // B16-GUARD-SECTION-CLASS: no thunk at 0x0042b8b0 / 0x0042b8c0 (screen width / height). Every exe caller calls
        // Standalone_ScreenWidth / Standalone_ScreenHeight directly (Compat/ScreenDimRoute.h); a thunk there wrote into
        // the exe's own sections once the image grew past 0x0042b8b0.
        const bool t3 = StandaloneThunks_Install(0x0042d5a0u, reinterpret_cast<const void*>(&Standalone_CreditsNoOp));
        const bool t4 = StandaloneThunks_Install(0x00472f40u, reinterpret_cast<const void*>(&TextGradientV0V1Override));
        const bool t5 = StandaloneThunks_Install(0x004730b0u, reinterpret_cast<const void*>(&TextGradientV2V3Override));
        const bool t6 = StandaloneThunks_Install(0x00472c60u, reinterpret_cast<const void*>(&ChromeBaseDraw));
        const bool thunks_ok = t3 && t4 && t5 && t6;
        g_b16_chrome_ready = g_bridge_installed && map_text && scale_ok && thunks_ok;
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                "\nMilestone B16: standalone RVA thunks — map_text=%d map_scale=%d scale_ok=%d "
                "thunks=%d/4 (d5a0=%d f40=%d 30b0=%d 2c60=%d; 0x0042b8b0 / 0x0042b8c0 called directly, no thunk)\n"
                "Milestone B16: MenuChromeShellA ready = %s\n",
                map_text, map_scale, scale_ok, static_cast<int>(StandaloneThunks_Count()),
                t3, t4, t5, t6,
                g_b16_chrome_ready ? "YES (real MASHED menu chrome via the B15 bridge)"
                                   : "NO (missing dependency — see flags above)");
            std::fclose(log);
        }
    }
}

// Piece 5: the frontend assets (B19), settings, save restore, nav init, fonts, string table, the B17 summary line.
static void HandTop_InitFrontendAssets() {
    // B19a: load the real menu background + logo PNGs (Perm.piz/BACKGROUND.PNG,
    // Font36.piz/MASHEDLOGO.PNG) via WIC, upload them, and register them with the
    // bridge. Failure is non-fatal (the chrome + title quad still render). Needs
    // the QuadRenderer initialised (UploadAllTexturesForAtlas already did Init).
    if (g_bridge_installed && g_atlas_slot_count > 0) {
        g_menu_bg_ready = LoadPngAssetToSlot(
            "original/TOASTART/Common/Perm.piz", "BACKGROUND.PNG",
            kSlotMenuBg, kHandleMenuBg, nullptr, nullptr);
        g_menu_logo_ready = LoadPngAssetToSlot(
            "original/TOASTART/Common/Font36.piz", "MASHEDNEWLOGO.PNG",  /* F3: the rainbow title logo (MASHEDLOGO.PNG is the grey in-game variant) */
            kSlotMenuLogo, kHandleMenuLogo, &g_menu_logo_w, &g_menu_logo_h);
        // B19b: load the language message table + rasterize the main-menu items.
        // Use Font36.piz/ENGLISH.DAT (British), NOT USA.DAT: the original
        // MASHED.exe we diff against loads ENGLISH.DAT (its menu reads "Player
        // Colour Select", "Designed and Developed By Supersonic Software Ltd.",
        // "Normal controls - one player per controller"). ENGLISH.DAT is a
        // sibling piz entry in the SAME message-table format as USA.DAT (same
        // id layout — FUN_00427780), so the descriptor-table string ids resolve
        // identically; only the language text differs (British vs American).
        // (2026-06-13 faithfulness pass: USA.DAT showed American "Color" and
        // dropped the per-screen credit/help strings.)
        if (LoadMessageTable("original/TOASTART/Common/Font36.piz", "ENGLISH.DAT")) {
            LoadMenuItems();
        }
        // R2-5: badge sprites (highlight-bar "Button" cap from badges.txd).
        g_menu_badge_ready = LoadBadgeSprites();
        g_previews_ready = LoadTrackPreviews();   // F2 crossfade textures
        LoadPowerupIcons();                       // s24/s18 power-up preview row
        LoadStandingsAssets();                    // Finding 14 in-race standings art
        g_carsel_ready = LoadCarColorSprites();   // #25 color-select car previews
        g_inputicons_ready = LoadInputIcons();    // #10 keyboard/joypad row icons
        g_loadicon_ready = LoadLoadIconResource(); // loading-screen spinning disc
        g_bige_ready = LoadPngAssetToSlot(        // Empire 'E' trademark icon
            "original/TOASTART/Common/Font36.piz", "BIGE.BMP",
            kSlotBigE, kHandleBigE, nullptr, nullptr);
        // F1 (frontend-faithful): the real menu backdrop — frontend.mpg via
        // DirectShow into a D3D9 texture (the original's own playback path).
        {
            char verr[128] = {};
            const bool vok = g_menu_video.Open(
                g_device, "original/toastart/pc/movies/frontend.mpg",
                verr, sizeof(verr));
            std::FILE* lf = std::fopen(kLogPath, "a");
            if (lf) {
                std::fprintf(lf, "F1 frontend.mpg: %s%s (%ux%u)\n",
                             vok ? "RUNNING" : "FAILED ",
                             vok ? "" : verr,
                             g_menu_video.width(), g_menu_video.height());
                std::fclose(lf);
            }
        }
        // R2-close: persisted menu settings (Sound screen values).
        LoadMenuSettings();
        ApplyOptionSettings();   // [WS-G4] push loaded settings into audio/save
        if (std::FILE* lf = std::fopen(kLogPath, "a")) {
            std::fprintf(lf, "settings: source=%s music=%d sfx=%d insults=%d "
                             "insults_on=%d gamma=%d autosave=%d\n",
                         SettingsDefaultsKnob() ? "defaults(MASHED_SETTINGS_DEFAULTS)"
                                                : "mashed_re_settings.bin-or-defaults",
                         g_settings.music, g_settings.sfx, g_settings.insults,
                         g_settings.insults_on, g_settings.gamma, g_settings.autosave);
            std::fclose(lf);
        }
        // [MATCH-PORTSTATE-GAMEFLOW] knob ON: phase 1, the original main-loop init 0x00492770 (0x0049278e), before
        // the dev-race route below can move it to 2 / 3.
        mashed_re::Race::GameModeState_SetPhase(1);
        // R4: MASHED_TRACK_VIEW=<1 | track name | piz path> -> fly-through.
        // A bare name (no slash, no .piz) resolves to TRACKS/<name>.piz.
        {
            char tv[260] = {};
            if (GetEnvironmentVariableA("MASHED_TRACK_VIEW", tv, sizeof(tv)) > 0) {
                char path[300];
                if (tv[0] == '1' && tv[1] == '\0') {
                    std::snprintf(path, sizeof(path),
                                  "original/TOASTART/TRACKS/Arctic.piz");
                } else if (!std::strchr(tv, '/') && !std::strchr(tv, '\\') &&
                           !std::strstr(tv, ".piz")) {
                    std::snprintf(path, sizeof(path),
                                  "original/TOASTART/TRACKS/%s.piz", tv);
                } else {
                    std::snprintf(path, sizeof(path), "%s", tv);
                }
                CreateDirectoryA("verify\\r4", nullptr);
                // [MATCH-PORTSTATE-GAMEFLOW] knob ON, race route (MASHED_ROUND): the game mode word before the course
                // load (the value the R6 block below writes after it) and phase 2 (0x004929d0 case 1 -> 2).
                if (mashed_re::Race::GameModeState_On() && GetEnvironmentVariableA("MASHED_ROUND", nullptr, 0) > 0) {
                    char gm[8] = {};
                    int g = -1;
                    if (GetEnvironmentVariableA("MASHED_GAME_MODE", gm, sizeof(gm)) > 0) g = std::atoi(gm);
                    if (!(g >= 2 && g <= 10)) g = 3;
                    mashed_re::Race::GameModeState_PreLoad(g);
                    mashed_re::Race::GameModeState_SetPhase(2);
                }
                g_track_view = g_track.Load(g_device, path, kLogPath);
                // R5: MASHED_CAR=<1 | vehicle piz path> -> spawn the Advantage
                // car (or the named vehicle's *0.DFF) on the collision ground.
                char cv[260] = {};
                if (g_track_view &&
                    GetEnvironmentVariableA("MASHED_CAR", cv, sizeof(cv)) > 0) {
                    CreateDirectoryA("verify\\r5", nullptr);
                    const char* cpiz = (cv[0] == '1' && cv[1] == '\0')
                        ? "original/TOASTART/VEHICLES/Advantag.piz" : cv;
                    g_track.LoadCar(g_device, cpiz, "ADVANTAGE0.DFF", kLogPath);
                    // WS-E s3: enable track weather in the dev car view so the
                    // Arctic/Storm precipitation renders (the original Arctic has
                    // faint falling snow). Same mapping as RaceSession::Begin
                    // (Course_Id 0=Arctic, 6=Storm -> snow; else dust). The
                    // emitter is tamed in ParticleSystem.cpp so it reads as subtle
                    // motes, not a white wall. MASHED_NO_WEATHER=1 disables it.
                    if (GetEnvironmentVariableA("MASHED_NO_WEATHER", nullptr, 0) == 0) {
                        const int cid = g_track.course_id();
                        const int ptype = (cid == 0 || cid == 6) ? 1 : 2;
                        g_track.SetAmbientParticles(ptype);
                    }
                    // R6: MASHED_ROUND=<any> -> a full match (countdown,
                    // elimination, score, results). The value no longer sets a
                    // round target: the original has none (G-G1, D3 2026-09-26;
                    // match length = FUN_0040b180 seed + FUN_00410510 target).
                    char rv[16] = {};
                    if (GetEnvironmentVariableA("MASHED_ROUND", rv, sizeof(rv)) > 0) {
                        CreateDirectoryA("verify\\r6", nullptr);
                        // [brecipe] the game mode word DAT_0067e9fc (FUN_0042f6a0 = mov eax,[0x0067e9fc]).
                        // This route has no frontend, so nothing writes it (0). MASHED_GAME_MODE=<2..10> writes
                        // it, as scenario_launch.py's setup() writes --mode for the original B captures (10).
                        // An unset (or out-of-range) MASHED_GAME_MODE writes 3, the frontend route's
                        // standalone 0 -> 3 default (MenuLaunchRace's caller) and the old AI-host stand-in
                        // (MASHED_MODE_LIVE deleted, D5-KNOBS-E4-MODE-REG).
                        {
                            char gm[8] = {};
                            int g = -1;
                            if (GetEnvironmentVariableA("MASHED_GAME_MODE", gm, sizeof(gm)) > 0) g = std::atoi(gm);
                            if (!(g >= 2 && g <= 10)) g = 3;
                            *reinterpret_cast<std::int32_t*>(0x0067e9fcu) = g;
                        }
                        // [MATCH-T13-SEED-WRITER] dev inputs for the PREREG arms, MASHED_DIFF360_LIVE=1 only. This route has
                        // no frontend, so nothing writes DAT_0067f17c or runs FUN_00414120. MASHED_DIFF360_ROW=<0..12> writes
                        // the row (as scenario_launch.py writes DAT_0067f17c), MASHED_DIFF360_INIT_TABLE=1 runs the table
                        // init once (as its T13SEED_INIT_DIFF_TABLE=1 calls FUN_00414120 at the menu). Both CONTRIVED.
                        if (RaceDiff360Live_Enabled()) {
                            char dr[8] = {};
                            if (GetEnvironmentVariableA("MASHED_DIFF360_ROW", dr, sizeof(dr)) > 0) {
                                const int row = std::atoi(dr);
                                if (row >= 0 && row <= 12) *reinterpret_cast<std::int32_t*>(0x0067f17cu) = row;
                            }
                            if (GetEnvironmentVariableA("MASHED_DIFF360_INIT_TABLE", nullptr, 0) > 0)
                                RaceDiff360Live_TableInit("tableinit_dev");
                        }
                        g_track.StartMatch();
                        mashed_re::Race::GameModeState_SetPhase(3);   // [MATCH-PORTSTATE-GAMEFLOW] case 2 -> 3
                        // [D3 2026-09-26] place the power-up orbs, as the frontend
                        // race path does (RaceSession.cpp:152). Without it this dev
                        // race had ZERO orbs, measured by the MASHED_PU_STEPDUMP orb
                        // diagnostic (verify/d3_ai_20260926/sa1_pu.csv.orbs.csv), so
                        // no car could ever own a power-up here.
                        g_track.InitPickups();
                        // Finding 16: the R6 demo spawns 4 identical cars with no
                        // per-car colour, so all four badges default to colour 0
                        // (RED) -- which matches the all-RED reference. To VERIFY
                        // the per-car badge binding NON-DEGENERATELY (each colour
                        // maps to a distinct badge), MASHED_ROUND_COLOURS="a,b,c,d"
                        // pokes the per-car Player Colour 0..5 directly (the real
                        // source the original writes via car-select). Not set in
                        // normal play; this is the deliberate poke the harness
                        // uses to prove the mapping.
                        char rc[64] = {};
                        if (GetEnvironmentVariableA("MASHED_ROUND_COLOURS", rc,
                                                    sizeof(rc)) > 0) {
                            int ci = 0; char* tok = std::strtok(rc, ",");
                            while (tok && ci < 4) {
                                int c = std::atoi(tok);
                                if (c < 0) c = 0; if (c > 5) c = 5;
                                g_track.SetCarColour(ci++, c);
                                tok = std::strtok(nullptr, ",");
                            }
                        }
                        // U-9072 residual B test hook: MASHED_ROUND_RULE=<n> sets
                        // the race rule so a max=8 mode (rule 1 or 2, FUN_0040b890)
                        // can be reached to confirm the bar's score->cell mapping
                        // is score/max*12 (not 1:1). Not set in normal play.
                        char rr[16] = {};
                        if (GetEnvironmentVariableA("MASHED_ROUND_RULE", rr,
                                                    sizeof(rr)) > 0)
                            g_track.SetRaceRule(std::atoi(rr));
                        // ---- TEAM PLAY -------------------------------------
                        // Team scoring is now ported into the race layer
                        // (TrackRenderer::ScoreOnEliminationTeams, the
                        // DAT_0067ea64 arms of FUN_0040eee0). Two inputs, and
                        // BOTH are read from the original's own globals first:
                        //
                        //   flag  DAT_0067ea64 (0x0067ea64) -- Team Play
                        //         (U-9078). MASHED_TEAM_PLAY=1 now WRITES this
                        //         global rather than setting a private display
                        //         bool, so the standings target/crown and the
                        //         scorer read one source instead of two.
                        //   teams DAT_007f1a18 + slot*0x10 -- what
                        //         MenuTeamBalance wrote on Team Select: -1 for
                        //         an unassigned slot, else 0 / 1.
                        //
                        // MASHED_TEAMS="0,0,1,1" says which team each car slot
                        // is on when the setup screen has not run in this
                        // process (a race reached through MASHED_ROUND never
                        // visits screen 16).
                        //
                        // It seeds the ASSIGNER'S INPUT, not its output --
                        // Finding 26's lesson, and this run needed it: writing
                        // 0x007f1a18 directly and reading it back cannot tell
                        // "unassigned" from "team 0", because the standalone
                        // commits that granule ZEROED while the original's
                        // unassigned value is -1. A control run with team play
                        // on and no MASHED_TEAMS duly read teams=0,0,0,0, put
                        // all four cars on one team and awarded +1 to
                        // everybody. So the port does what the original does:
                        // seed the per-profile pick table DAT_0067e938 (1 =
                        // team A, 2 = team B, 0 = none, the 3-state selector
                        // MenuTeamSelectTick edits) plus each slot's profile
                        // field, then let MenuTeamBalance (0x0042bb60, C3,
                        // already in the exe build) derive DAT_007f1a18 = pick
                        // - 1 and validate the split. With no seed at all the
                        // picks are 0, every slot derives -1, and no car
                        // scores -- which is the correct "no teams" state.
                        char tm[32] = {};
                        if (GetEnvironmentVariableA("MASHED_TEAMS", tm, sizeof(tm)) > 0) {
                            int ci = 0; char* tok = std::strtok(tm, ",");
                            while (tok && ci < 4) {
                                const int t = std::atoi(tok);
                                // slot ci is driven by profile ci
                                *reinterpret_cast<std::int32_t*>(
                                    0x007f1a14 + ci * 16) = ci;
                                *reinterpret_cast<std::int32_t*>(
                                    0x0067e938 + ci * 12) =
                                    (t == 0 || t == 1) ? (t + 1) : 0;
                                ++ci; tok = std::strtok(nullptr, ",");
                            }
                        }
                        {
                            const int bal = MenuTeamBalance();   // fills 0x007f1a18
                            int teams[4];
                            for (int i = 0; i < 4; ++i)
                                teams[i] = *reinterpret_cast<const std::int32_t*>(
                                    0x007f1a18 + i * 16);
                            const bool tp =
                                *reinterpret_cast<const std::int32_t*>(0x0067ea64) != 0;
                            g_track.SetTeamPlay(tp, teams);
                            if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                                std::fprintf(lf,
                                    "TEAM_SCORING play=%d balance=0x%x "
                                    "teams=%d,%d,%d,%d\n",
                                    tp ? 1 : 0, static_cast<unsigned>(bal),
                                    teams[0], teams[1], teams[2], teams[3]);
                                std::fclose(lf);
                            }
                        }
                    }
                }
            }
        }
        // R2-2 save-driven game state: load original/gamesave.bin and replay
        // Save::DeserializeFromBuffer's span restore (FUN_00404e80 step 1) so
        // the state-gated routing/grey-out branches see the real save (unlock
        // arrays, savedata/profile gates). A blank save (magic != 0xDEADBEEF,
        // as shipped) keeps the fresh-menu defaults.
        // RE-ENABLED 2026-08-29. I disabled this on 2026-08-28 on the reading
        // that "the original does NOT restore the span at boot", because three
        // spot-checked fields all read zero live (0x007f0f2c savedata,
        // 0x007f0ad4 profiles, 0x0067e9fc game mode). That inference was WRONG:
        // dumping the WHOLE span from the original at the menu shows 166 of 328
        // dwords NON-ZERO, including the championship table's per-row col4 = 2.
        // The original does restore it. Those three fields are zero because
        // they are ZERO IN THE SAVE FILE, not because no restore happened:
        //   original/gamesave.bin span  +0x010 = 2  +0x018 = 0
        //                               +0x094 = 0  +0x4ec = 0
        // So restoring from original/gamesave.bin reproduces the original's
        // state field-for-field, Bonus Features greying included -- has_savedata
        // comes out 0 either way, which is the whole reason the disable
        // "worked". Disabling it also zeroed unlock_track[0], which the original
        // has at 2, and that broke s18's row-1 availability (U-9046).
        // The ACTUAL culprit was our own store, kept disabled in GameFlow.cpp:
        //   mashed_re_gamesave.bin span +0x010 = 2  +0x4ec = 1   <-- the 1
        // i.e. WE wrote has_savedata=1 into our own save and then restored it
        // over the correct 0. One save file was right and the other was not;
        // the blunt fix threw out both.
        constexpr bool kBootRestoreSaveSpan = true;
        {
            bool save_ok = false;
            // MASHED_SAVE=<path> overrides the save the standalone restores
            // from. It exists so an edited save can be tested WITHOUT touching
            // original/gamesave.bin, which is the shared diffing reference
            // every behavioural verification is measured against and which
            // concurrent sessions also read. Default unchanged.
            char savepath[260] = {};
            if (GetEnvironmentVariableA("MASHED_SAVE", savepath,
                                        sizeof(savepath)) == 0)
                std::strcpy(savepath, "original/gamesave.bin");
            if (kBootRestoreSaveSpan)
            if (std::FILE* sf = std::fopen(savepath, "rb")) {
                static unsigned char buf[0x24FA0];
                const size_t n = std::fread(buf, 1, sizeof(buf), sf);
                std::fclose(sf);
                save_ok = mashed_re::Frontend::Nav_GameStateLoadSave(
                    buf, static_cast<unsigned>(n));
            }
            std::FILE* log = std::fopen(kLogPath, "a");
            if (log) {
                std::fprintf(log, "R2-2 gamesave load: %s (%s)\n",
                             save_ok ? "LOADED (DEADBEEF save)"
                                     : "blank/absent -> fresh defaults",
                             savepath);
                std::fclose(log);
            }
            // [D4-FU-SPANINIT-WRITERS 2026-10-27] MASHED_SPAN_BOOT_SEED (default OFF, =1 on),
            // verify/spanwriters_20261027/PREREG_D4-FU-SPANINIT-WRITERS.md. With no save restored the
            // original's span still holds its boot values: FUN_00492370 runs FUN_004924f0 (0x0049239f),
            // then FUN_00402750 (0x004923d0) reaches the powerups_all.lua Set_Track_Powerups rows
            // (0x0045bb7d). Off, the port's span stays zero. MASHED_SPAN_BOOT_SEED_DUMP=<path> (arm
            // test only) writes the seeded 0x520 bytes there and exits.
            const char* seed = std::getenv("MASHED_SPAN_BOOT_SEED");
            if (!save_ok && seed && seed[0] && seed[0] != '0') {
                static unsigned char span[0x520];
                mashed_re::Race::GameFlow_BootSpan(span);
                mashed_re::Frontend::Nav_GameStateSeedSpan(span);
                if (std::FILE* sl = std::fopen(kLogPath, "a")) {
                    std::fprintf(sl, "span boot seed: FUN_004924f0 + powerups_all.lua\n");
                    std::fclose(sl);
                }
                const char* dump = std::getenv("MASHED_SPAN_BOOT_SEED_DUMP");
                if (dump && dump[0]) {
                    std::FILE* df = std::fopen(dump, "wb");
                    if (df) { std::fwrite(mashed_re::Frontend::Nav_SaveSpanData(), 1, sizeof span, df); std::fclose(df); }
                    std::_Exit(df ? 0 : 5);
                }
            }
        }
        // Standalone progression (sidecar) — overlays unlock/trophy onto the cup.
        mashed_re::Race::Campaign_LoadProgress();
        // Verification poke, display-only and not set in normal play (same
        // family as MASHED_ROUND_SCORES / MASHED_TEAM_KEYS).
        // MASHED_CHAL_UNLOCK="a,b,c" writes the three per-challenge mode-unlock
        // flags FUN_00439210's detail panel reads -- 0x007f0a50 (Power Ups),
        // 0x007f0a58 (Hold the Flag), 0x007f0a5c (The Fugitive), stride 0x30 by
        // challenge index -- for every challenge slot.
        //
        // It exists because a fresh save leaves all three at 0, so every row
        // draws a padlock and a capture cannot tell "the renderer reads the
        // flags" from "the renderer always draws a padlock". It pokes the SAME
        // addresses the save restore writes, and only those; it does not
        // fabricate a save or claim anything about the save format. Proving the
        // real save path drives them is a separate question, and would want a
        // save-file override rather than a swap of the shared reference.
        // MASHED_TEAM_PLAY=1 raises DAT_0067ea64 (Team Play, U-9078) at BOOT,
        // not at race start: the frontend reads it too -- FUN_00439210's
        // detail-panel heading picks 0x22 vs 0x140 from it, and it force-locks
        // The Fugitive row. One write, one source, both layers.
        if (GetEnvironmentVariableA("MASHED_TEAM_PLAY", nullptr, 0) > 0)
            *reinterpret_cast<std::int32_t*>(0x0067ea64) = 1;
        {
            char cu[32] = {};
            if (GetEnvironmentVariableA("MASHED_CHAL_UNLOCK", cu, sizeof(cu)) > 0) {
                int v[3] = {0, 0, 0};
                int ci = 0; char* tok = std::strtok(cu, ",");
                while (tok && ci < 3) { v[ci++] = std::atoi(tok); tok = std::strtok(nullptr, ","); }
                for (int i = 0; i < 13; ++i) {
                    const std::uintptr_t b = static_cast<std::uintptr_t>(i) * 0x30u;
                    *reinterpret_cast<std::int32_t*>(0x007f0a50 + b) = v[0];
                    *reinterpret_cast<std::int32_t*>(0x007f0a58 + b) = v[1];
                    *reinterpret_cast<std::int32_t*>(0x007f0a5c + b) = v[2];
                }
                if (std::FILE* lf = std::fopen(kLogPath, "a")) {
                    std::fprintf(lf, "CHAL_UNLOCK poke %d,%d,%d (13 slots)\n",
                                 v[0], v[1], v[2]);
                    std::fclose(lf);
                }
            }
        }
        // Initialize the ported nav state machine at the root screen (id 0).
        // Analogue of FUN_0043df00's FUN_0043d2a0(0,2) frontend-enter reload.
        // From here the menu is state-machine-driven (push/pop/cursor), replacing
        // the old hand-rolled g_menu_selected clamp.
        mashed_re::Frontend::Nav_Init();
        // Dev capture aid (acceptance side-by-sides): MASHED_GOTO=8,19 pushes
        // the screen chain at boot and skips the title phase. Capture-only.
        {
            char gv[64] = {};
            if (GetEnvironmentVariableA("MASHED_GOTO", gv, sizeof(gv)) > 0) {
                g_frontend_phase = 3;
                LogoOverlayFadeSet(0xff, -1);   // menu entry raises the wash pair
                char* tok = gv;
                while (*tok) {
                    const int sid = std::atoi(tok);
                    mashed_re::Frontend::Nav(sid, mashed_re::Frontend::kNavPush);
                    while (*tok && *tok != ',') ++tok;
                    if (*tok == ',') ++tok;
                }
            }
            // Capture aid: MASHED_DBG_MENU=1 jumps straight to the menu ROOT
            // (phase 3) with NO push — shows the true nav root (now the main
            // menu, screen 1) for verifying the #12 root-cause fix.
            else if (GetEnvironmentVariableA("MASHED_DBG_MENU", nullptr, 0) != 0) {
                g_frontend_phase = 3;
                LogoOverlayFadeSet(0xff, -1);   // menu entry raises the wash pair
            }
            // Capture aid: MASHED_DBG_MODAL=1 shows the Load warning flow, =2 the
            // Save overwrite flow (#18/#19) at boot for verification.
            {
                char mv[8] = {};
                if (GetEnvironmentVariableA("MASHED_DBG_MODAL", mv, sizeof(mv)) > 0) {
                    g_frontend_phase = 3;
                    const int m = std::atoi(mv);
                    ModalGo(m == 2 ? 20 : m == 3 ? 11 : m == 4 ? 30 : 10);
                    g_modal_alpha = 0xff;
                }
            }
        }
        // B19 faithful font: decode FGDC20.TXD atlas + FGDC20.RWF glyph metrics
        // and upload the glyph sheet. When this succeeds the menu draws in MASHED's
        // actual font (glyph-by-glyph); otherwise the GDI/Arial textures are used.
        {
            bool fok = g_font.Load(g_quad_renderer, kSlotMenuFont, kHandleMenuFont,
                                   "original/TOASTART/Common/Font36.piz");
            std::FILE* log = std::fopen(kLogPath, "a");
            if (log) {
                std::fprintf(log, "\nB19 faithful font (FGDC20): load %s (height=%.1f)\n",
                             fok ? "OK" : "FAILED", g_font.natural_height());
                std::fclose(log);
            }
        }
        // Menu id->glyph-string table (sprite-atlas-by-id for menu records).
        //
        // SOURCE CORRECTED 2026-09-04 (U-9083). This used to load the LOOSE
        // original/TOASTART/Common/FONT/English.dat. That is NOT the table the
        // game reads. FUN_004274e0 streams "english.dat" through the file
        // system (FUN_004cc230(2, 1, name)) straight into &DAT_0066d828, and
        // FUN_00427780 resolves `base + *(int*)(base + id*4)` -- so the id
        // space is whatever that stream delivers, which is the copy inside
        // Font36.piz: 677 ids / 33626 bytes against the loose file's 449 ids /
        // 20894 bytes. The two agree up to id 0x15 and are shifted from 0x16
        // on, which is exactly why the main-menu self-check ids never noticed.
        // Read against the PIZ copy every cited id checks out: 0xe3/0xd2/0xd3/
        // 0xd4 = Elite/Pro/Amateur/Rookie (the ability headers), 0x41 =
        // "MASHED" (the modal title), 0x140/0x13e = Team Play/Standard Play
        // (re-confirming U-9078 independently), 0x31 and 0x24a = the
        // CarSlotAssign rejections, 0xd6..0xd9 = the four team-split
        // rejections. The loose file stays as a fallback only.
        {
            bool sok = g_menu_str.LoadPizEntry(
                           "original/TOASTART/Common/Font36.piz", "ENGLISH.DAT") ||
                       g_menu_str.LoadFile(
                           "original/TOASTART/Common/FONT/English.dat") ||
                       g_menu_str.LoadFile(
                           "original/TOASTART/Common/FONT/USA.dat");
            std::FILE* log = std::fopen(kLogPath, "a");
            if (log) {
                std::fprintf(log,
                    "\nMenuStringTable (id->glyph-string): load %s size=%u ids=%u\n",
                    sok ? "OK" : "FAILED", g_menu_str.size(), g_menu_str.id_count());
                // Self-check: the standalone main-menu record ids (FUN_0043d2a0
                // root table[0] expands to these) must resolve to real labels.
                static const int kCheck[] = { 0x21, 0x22, 0x23, 0x24, 0x27 };
                // MASHED_MSG_IDS="0xd6,0xd7,..." dumps arbitrary ids through
                // the game's OWN decoder, so a message cited from a call site
                // can be read as text instead of guessed. Diagnostic only.
                int extra[32]; int nextra = 0;
                {
                    char mv[128] = {};
                    if (GetEnvironmentVariableA("MASHED_MSG_IDS", mv, sizeof(mv)) > 0) {
                        char* tok = std::strtok(mv, ",");
                        while (tok && nextra < 32) {
                            extra[nextra++] = (int)std::strtol(tok, nullptr, 0);
                            tok = std::strtok(nullptr, ",");
                        }
                    }
                }
                for (int i = 0; i < nextra; ++i) {
                    wchar_t w[64];
                    const int n = g_menu_str.Decode(extra[i], w, 64);
                    char a[64]; int k = 0;
                    for (; k < n && k < 63; ++k)
                        a[k] = (w[k] >= 32 && w[k] < 127) ? (char)w[k] : '.';
                    a[k] = 0;
                    std::fprintf(log, "  MSG id 0x%x len=%d \"%s\"\n",
                                 extra[i], n, a);
                }
                for (int id : kCheck) {
                    wchar_t w[64];
                    int n = g_menu_str.Decode(id, w, 64);
                    char a[64]; int k = 0;
                    for (; k < n && k < 63; ++k)
                        a[k] = (w[k] >= 32 && w[k] < 127) ? (char)w[k] : '.';
                    a[k] = 0;
                    std::fprintf(log, "  self-check id 0x%x len=%d \"%s\"\n", id, n, a);
                }
                std::fclose(log);
            }
        }
    }

    // B17: single greppable summary line. The harness keys boot-success on the
    // presence of this line (the process reached the render loop without an
    // uncaught AV) and chrome-readiness on the YES/NO field.
    {
        std::FILE* log = std::fopen(kLogPath, "a");
        if (log) {
            std::fprintf(log,
                "\nB17-SUMMARY reached-main-loop chrome=%s thunks=%u/4\n",
                g_b16_chrome_ready ? "YES" : "NO",
                mashed_re::Compat::StandaloneThunks_Count());
            std::fclose(log);
        }
    }
    // All synchronous frontend asset loads above are complete — the boot
    // loading screen may auto-advance once its min dwell elapses.
    g_assets_loaded = true;
}

// stand-in for 0x00402750 (AppInitialiseOnBootup) on the default path: the five pieces in order.
static bool HandTop_InitRest(HINSTANCE hInstance, int* rc) {
    HandTop_InitDataInput(hInstance);
    if (!HandTop_InitMovies(hInstance, rc)) return false;
    HandTop_InitAudio();
    HandTop_InitRasters();
    HandTop_InitFrontendAssets();
    return true;
}

// Frame piece 1: deterministic frame counter. false = the MASHED_DET_FRAMES cap was reached (quit posted).
static bool HandTop_FrameDetTick() {
    // R10: the synthetic clock advances exactly one tick per loop iteration,
    // so DetTicks() and the physics accumulator are both pure functions of
    // the frame index. No-op unless MASHED_DETERMINISTIC=1.
    ++g_det_frame;
    if (g_det_frames_max && g_det_frame >= g_det_frames_max) {
        PostQuitMessage(0);
        return false;
    }
    return true;
}

// Frame piece 2 (after PollKeyboard): harness steps, menu navigation, input globals, game flow.
// [PORT-TOP-05] split into four pieces so the knob path can run the matched frame machine with the menu piece at its
// frontend-machine call (Match/PortTop_00492d30.cpp). The default path runs the four in the same order (HandTop_FrameUpdate).
//   a HandTop_FrameHarness      dev harness steps + window title (no original counterpart)
//   b HandTop_FrameMenu         menu navigation (on the knob path, the frontend machine's stand-in)
//   c HandTop_FrameInputGlobals DInput keyboard -> MASHED input globals
//   d HandTop_FrameGameFlow     the hand session (Frontend -> LoadingRace -> InRace)
static void HandTop_FrameHarness() {
    // Scripted nav-demo: inject the next in-process key edge / capture a
    // backbuffer BMP (no-op unless MASHED_NAV_DEMO is set). Runs right after
    // PollKeyboard so injected edges feed UpdateMenuSelection this frame.
    if (g_nav_demo) {
        if (RunNavDemoStep(s_nav_demo_phase)) { PostQuitMessage(0); }
        ++s_nav_demo_phase;
    }
    if (g_parity) {
        if (RunParityWalk(s_nav_demo_phase)) { PostQuitMessage(0); }
        ++s_nav_demo_phase;
    }
    if (g_race_demo) {
        if (RunRaceDemoStep(s_nav_demo_phase)) { PostQuitMessage(0); }
        ++s_nav_demo_phase;
    }
    if (g_pause_demo) {
        if (RunPauseDemoStep()) { PostQuitMessage(0); }
    }
    if (g_cfgedit_demo) {
        if (RunConfigEditDemo(s_nav_demo_phase)) { PostQuitMessage(0); }
        ++s_nav_demo_phase;
    }
    if (g_nav_keys) {
        if (RunNavKeysStep()) { PostQuitMessage(0); }
    }
    UpdateWindowTitle();
    // B13: PgUp/PgDn cycle through uploaded atlas slots; Home -> 0.
    UpdateTitleSlotFromKeyboard();
}
static void HandTop_FrameMenu() {
    // State-machine-driven nav: Up/Down move the cursor, Enter pushes the
    // highlighted item's child screen, Esc/Backspace pop. Returns true only
    // when Esc is pressed at the ROOT (nothing left to pop) -> quit the app.
    if (UpdateMenuSelection()) {
        PostQuitMessage(0);
    }
}
static void HandTop_FrameInputGlobals() {
    // B14: mirror DInput keyboard state into MASHED's input globals
    // (0x007f1044 active / 0x007f1504 processed, player 0). As of
    // 2026-09-04 this is no longer write-only in the standalone:
    // MenuTeamSelectTick (0x0042fa00) reads cols 0/1 of these on the
    // Team Select screen, so changing the column mapping now changes
    // real behaviour rather than only feeding future frontend code.
    WriteMashedInputGlobalsFromKeyboard();
    CookCtrlByteAFromKeyboard();   // [D3-CF-R7INPUT] MASHED_R7_INPUT (default ON since 2026-10-25)
}
static void HandTop_FrameGameFlow() {
    // Top-level game-flow scaffold: drives the Frontend->LoadingRace->InRace
    // state machine + the RaceSession subsystem stubs. In Frontend mode (the
    // default — nothing requests a race yet) this is a no-op, so the menu is
    // unaffected; the wiring is in place for when the frontend launches a race.
    mashed_re::Race::GameFlow_Update(0.016f);
}
static void HandTop_FrameUpdate() {
    HandTop_FrameHarness();
    HandTop_FrameMenu();
    HandTop_FrameInputGlobals();
    HandTop_FrameGameFlow();
}

// stand-in for 0x00402a40 (AppDestroy).
static void HandTop_AppDestroy() {
    mashed_re::Audio::Shutdown();
    ShutdownDirectInput();
    g_small_mpg.Close();   // [D5-INTROMOVIES] FUN_00494bc0 releases the small.mpg graph
}

// stand-in for 0x004938c0 via 0x00493550 (RW engine stop/close/term).
static void HandTop_DeviceShutdown() {
    ShutdownD3D9();
}

// PORT-TOP-02 stand-in exports for the knob TU. extern "C" so the matched C bodies bind them by name.
extern "C" {
void PortTop_HandPrelude() { HandTop_Prelude(); }
// dev harness window placement (the hand path does it right after CreateWindow). [PORT-TOP-03] the knob path's
// device init is now the matched SubsystemInit 0x00492270 with RW on librw (PortTop_HandCreateDevice below).
void PortTop_HandPlaceWindow() { PlaceDevWindow(g_hwnd); }
int  PortTop_HandInitRest(HINSTANCE h) { int rc = 0; return HandTop_InitRest(h, &rc) ? 1 : 0; }
// [PORT-TOP-04E] the five pieces of HandTop_InitRest, called by the matched 0x00402750 (Match/PortTop_00402750.cpp).
void PortTop_HandInit_DataInput(HINSTANCE h) { HandTop_InitDataInput(h); }
int  PortTop_HandInit_Movies(HINSTANCE h) { int rc = 0; return HandTop_InitMovies(h, &rc) ? 1 : 0; }
void PortTop_HandInit_Audio() { HandTop_InitAudio(); }
void PortTop_HandInit_Rasters() { HandTop_InitRasters(); }
void PortTop_HandInit_FrontendAssets() { HandTop_InitFrontendAssets(); }
// [PORT-OT-BIND-D3D] the exe device, the only device, for the DirectShow movie binding (Match/PortTop_MovieBind.cpp).
IDirect3DDevice9* PortTop_ExeDevice() { return g_device; }
void PortTop_HandPollKeyboard() { PollKeyboard(); }
void PortTop_HandFrameUpdate() { if (HandTop_FrameDetTick()) HandTop_FrameUpdate(); }
// [PORT-TOP-05] the pieces of HandTop_FrameUpdate for the matched 0x00492d30 (Match/PortTop_00492d30.cpp).
int  PortTop_HandFrameBegin() { if (!HandTop_FrameDetTick()) return 0; HandTop_FrameHarness(); return 1; }
void PortTop_HandFrameMenu() { HandTop_FrameMenu(); }
void PortTop_HandFrameInputGlobals() { HandTop_FrameInputGlobals(); }
void PortTop_HandFrameGameFlow() { HandTop_FrameGameFlow(); }
int  PortTop_HandRenderFrame() { if (!RenderFrame()) { PostQuitMessage(0); return 0; } return 1; }
void PortTop_HandAppDestroy() { HandTop_AppDestroy(); }
void PortTop_HandDeviceShutdown() { HandTop_DeviceShutdown(); }
// [PORT-TOP-03] the device half of HandTop_InitDevice for the RW API binding layer's RwEngineStart
// (LibRw/RwApiBind.cpp): the exe creates its D3D9 device, librw adopts it. Returns the device, or null.
void* PortTop_HandCreateDevice() {
    DumpRegionMap("pre-initd3d9");
    g_rwc_wrap = MashedD3D9Wrap_Enabled();   // [RWC-DEVICE] default OFF
    if (!InitD3D9()) return nullptr;
    DumpRegionMap("post-initd3d9");
    return g_device;
}
void PortTop_SetHwnd(HWND h) { g_hwnd = h; }
void PortTop_HandGameModeMachine() { mashed_re::Race::GameModeMachine_Tick(); }
void PortTop_HandSetOutputActive(int active) { mashed_re::Audio::SetOutputActive(active != 0); }
int  PortTop_Width() { return kWidth; }
int  PortTop_Height() { return kHeight; }
int  PortTop_WinMain(HINSTANCE, HINSTANCE, LPSTR, int);   // Match/PortTop_00492370.cpp
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // PORT-STATE-02 (L-99 a, L-101 flip): the port-state seed (default ON, MASHED_NO_PORTSTATE_SEED=1 opts out) copies the generated table of the original's
    // file-backed .rdata/.data values into the B17 pad before any game code runs, on both top-level paths. Opt-out = no write, no log.
    // [IMG-2-LOADER] L-149 (a): on the MASHED_ORIG_TOP branch only, MASHED_PORTSTATE_IMAGE=1 (default OFF) loads the
    // whole file-backed .rdata/.data image from mashed_image.bin in place of the per-address seed
    // (Compat/PortStateImage.cpp). A refused image falls back to the seed. The default path is unchanged.
    char ot[8] = {};
    const bool origTop = GetEnvironmentVariableA("MASHED_ORIG_TOP", ot, sizeof(ot)) > 0 && ot[0] && ot[0] != '0';
    if (!(origTop && mashed_re::Compat::PortStateImage_Apply()))
        mashed_re::Compat::PortStateSeed_Apply();
    // [PORT-TOP-02] MASHED_ORIG_TOP=1 (default OFF, read once here): the matched original WinMain 0x00492370
    // and run function 0x00492290 drive the process, with the pieces above bound as stand-ins.
    {
        if (origTop)
        {
            // PORT-OT-SEED-CODEPTR: the code-pointer entries the seed leaves out, bound to exe bodies or stop thunks.
            mashed_re::Compat::PortTopCodePtr_Apply(kLogPath);
            // [IMG-3-TEXT-TRAP] MASHED_CODE_TRAP=1|2 (default OFF): 0x00401000..0x005cbfff PAGE_NOACCESS + reporting handler.
            mashed_re::Compat::CodeTrap_Arm();
            char ns[8] = {};   // [PORT-TOP-08] slot-type store at 0x007e96fc, knob path only
            g_top08_slot_store = !(GetEnvironmentVariableA("MASHED_TOP08_NO_SLOTSTORE", ns, sizeof(ns)) > 0 && ns[0] && ns[0] != '0');
            return PortTop_WinMain(hInstance, hPrevInstance, lpCmdLine, nCmdShow);
        }
    }
    int rc = 0;
    HandTop_Prelude();
    if (!HandTop_CreateWindow(hInstance, nCmdShow, &rc)) return rc;
    if (!HandTop_Smoke(hInstance, &rc)) return rc;
    if (!HandTop_InitDevice(hInstance, &rc)) return rc;
    if (!HandTop_InitRest(hInstance, &rc)) return rc;

    // Main loop: pump messages + render until the user closes the window or
    // hits ESC, or the device gets into an unrecoverable state.
    while (!PumpOnce()) {
        if (!HandTop_FrameDetTick()) break;
        PollKeyboard();
        HandTop_FrameUpdate();
        // [MATCH-PORTSTATE-GAMEFLOW-FU] MASHED_PORTSTATE_GAMEFLOW_FU (default OFF): the original game-mode machine
        // 0x004929d0 in phases 3 / 7, else its entry call 0x004927c0 (Race/GameModeMachine.cpp). OFF = no-op.
        mashed_re::Race::GameModeMachine_Tick();
        if (!RenderFrame()) {
            // Unrecoverable device loss; bail out.
            break;
        }
    }

    // Teardown.
    HandTop_AppDestroy();
    HandTop_DeviceShutdown();
    if (g_hwnd) {
        DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
    }
    UnregisterClassA(kClassName, hInstance);

    return 0;
}
