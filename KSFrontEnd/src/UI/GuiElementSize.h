// ============================================================================
// Stores max size of gui elements
// ----------------------------------------------------------------------------
#pragma once
#include <pch.h>
// ============================================================================
// Include
// ============================================================================
#include "GuiLabel.h"
#include "GuiLabelCounter.h"
#include "GuiLabelOption.h"

// ============================================================================
// Constants
// ============================================================================
constexpr size_t ELEMENT_MAX_SIZE = sizeof(GuiLabelCounter)+1;

// Add to this list
static_assert(ELEMENT_MAX_SIZE >= sizeof(GuiLabel));
static_assert(ELEMENT_MAX_SIZE >= sizeof(GuiLabelCounter));
static_assert(ELEMENT_MAX_SIZE >= sizeof(GuiLabelOption));