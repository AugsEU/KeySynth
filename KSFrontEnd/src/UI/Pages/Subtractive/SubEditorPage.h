// ============================================================================
// Base class for subtractive synth edit pages
// ----------------------------------------------------------------------------
#pragma once
#include <pch.h>
// ============================================================================
// Include
// ============================================================================
#include <UI/GuiPage.h>
#include <Usart/SynthParams.h>

// ============================================================================
// Macros
// ============================================================================

#define SEND_COUNTER_TO_SYNTH(id, param) \
	ON_ELEM_CHANGE(id, GuiLabelCounter, \
	{ \
		SendParamForSubtractive((size_t)param, elem->mValue); \
	});

#define SEND_OPTION_TO_SYNTH(id, param) \
	ON_ELEM_CHANGE(id, GuiLabelOption, \
	{ \
		SendParamForSubtractive((size_t)param, elem->mValue); \
	});

#define SEND_SLIDER_TO_SYNTH(id, param) \
	ON_ELEM_CHANGE(id, GuiLabelSlider, \
	{ \
		SendParamForSubtractive((size_t)param, elem->mValue); \
	});

// ============================================================================
// SubEditorPage
// ============================================================================
class SubEditorPage : public GuiPage
{
protected:
	/// @brief Load a subtractive synth param into label
	/// @param id 
	/// @param paramNum 
	void LoadSubValueToCounter(ElemId id, AugCSynth::Subtractive::SubParameter param);

	/// @brief Load a subtractive synth param into label
	/// @param id 
	/// @param paramNum 
	void LoadSubValueToOption(ElemId id, AugCSynth::Subtractive::SubParameter param);

	/// @brief Load a subtractive synth param into label
	/// @param id 
	/// @param paramNum 
	void LoadSubValueToSlider(ElemId id, AugCSynth::Subtractive::SubParameter param);
};