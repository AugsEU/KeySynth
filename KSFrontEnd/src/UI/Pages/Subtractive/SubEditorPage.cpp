// ============================================================================
// Include
// ============================================================================
#include "SubEditorPage.h"
#include <Usart\SynthParams.h>



// ============================================================================
// SubEditorPage
// ============================================================================

void SubEditorPage::LoadSubValueToCounter(ElemId id, AugCSynth::Subtractive::SubParameter param)
{
	auto* pCounter = GetElement<GuiLabelCounter>(id);

	AugCSynth::SynthParamBounds bounds = AugCSynth::Subtractive::GetSubParamBounds(param);
	pCounter->mMaxValue = bounds.GetMaxValue();
	pCounter->mMinValue = bounds.GetMinValue();
	pCounter->mValue = GetSynthParamValue((size_t)param);
}

void SubEditorPage::LoadSubValueToOption(ElemId id, AugCSynth::Subtractive::SubParameter param)
{
	auto* pOption = GetElement<GuiLabelOption>(id);

	AugCSynth::SynthParamBounds bounds = AugCSynth::Subtractive::GetSubParamBounds(param);

	AUG_ASSERT(bounds.GetMinValue() == 0 && pOption->GetNumOptions() == bounds.GetMaxValue(), "SubOpt");
	
	pOption->mValue = GetSynthParamValue((size_t)param);
}
