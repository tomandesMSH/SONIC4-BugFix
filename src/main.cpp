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

