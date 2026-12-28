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

static const Build kBuilds[] = {
    { "Sonic_vis.exe",
      { 0x0F,0x3E,0x88,0xA2,0x1F,0x6A,0xF4,0xB9,0x77,0xB1,0x82,0x5E,0x1D,0xAD,0x1B,0x25,
        0x08,0x67,0x37,0xA9,0x69,0xDE,0xF1,0xEE,0x03,0x09,0x4A,0x2A,0x40,0xC9,0xAF,0x2B },
      0x4EB806,0x4E9370, 0x4EB840,0x4E8B80, 0x4EB89E,0x4E8420, 0x4EC211,0x4EBF80, 0x4EC07E,0x4E7250,
      { 0x580278,0x5803A0 },0x4EAD70, 0x594918, 0x580DB0, 0x4F18E0,0x4F1940, 0x4F2650,0x4F38B0,
      0x4AEBBB,0x452A60, 0x5CFF3C },
