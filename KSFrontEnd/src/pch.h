// ============================================================================
// Global header of shared includes
// ----------------------------------------------------------------------------
#pragma once
// ============================================================================
// Include
// ============================================================================
// System
#include <stdint.h>
#include <string.h>
#include <array>

// Arduino
#include <Arduino.h>

// AugCLib
#include "AugDebug.h"
#include "AugTime.h"

// Lib
#include "Lib/Keycodes.h"

// ============================================================================
// Macros
// ============================================================================

// Get compiletime size of array
#define KS_ARRAY_SIZE(arr) sizeof(arr)/sizeof(arr[0])