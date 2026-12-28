// Sonic 4 Physics Fix: runtime-only patch for Sonic the Hedgehog 4 Episode 1 (Steam).
// Loaded as a dinput8.dll proxy. Addresses and how they were found: docs/RESEARCH.md
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <cmath>

// ---------------------------------------------------------------- game builds

struct Build {
    const char* name;
    uint8_t sha[32];
    // All values are virtual addresses for the preferred base 0x400000.
    uint32_t walkCall, walk;        // GmPlySeqMoveFunc -> GmPlySeqMoveWalk   (esi = player)
    uint32_t airCall, air;          //                  -> GmPlySeqMoveJump   (esi = player)
    uint32_t spinCall, spin;        //                  -> GmPlySeqMoveSpin   (esi = player)
    uint32_t inputJmp, input;       // tail jump to the user input check      (eax = player)
    uint32_t homingCall, homing;    // gmPlySeqCheckHoming                    (eax = player)
    uint32_t fallSlot[2], fall;     // GmPlySeqInitFall in the state tables   (cdecl)
    uint32_t homingSpeed;           // double 61440.0, read only by gmPlySeqHomingMain
    uint32_t params;                // g_gm_player_parameter
    uint32_t keyRight, keyLeft;     // GmPlayerKeyCheckWalkRight/Left         (eax = player)
    uint32_t actionChange, setAtk;  // (eax = player, stack = action), (eax = player)
    uint32_t presentCall, present;  // the single call that presents a frame  (cdecl)
    uint32_t device;                // IDirect3DDevice9*
};

