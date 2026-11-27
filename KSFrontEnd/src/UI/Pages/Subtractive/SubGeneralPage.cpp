// ============================================================================
// Include
// ============================================================================
#include "SubGeneralPage.h"

#include "LocStrings.h"
#include "Usart/SynthParams.h"
#include "Usart/SynthPreset.h"

// ============================================================================
// Constants
// ============================================================================
const char* kTuningOptions[] = { "12 TET", "C Just", "C# Just", "D Just", 
	"D# Just", "E Just", "F Just", "F# Just", "G Just", "G# Just", "A Just", 
	"A# Just", "B Just", "24 TET", "5 Circ","Wonky"};

// ============================================================================
// SubGeneralPage
// ============================================================================

/// @brief Constructor
SubGeneralPage::SubGeneralPage()
{
	using namespace AugCSynth::Subtractive;

	// Create elems
	CreateLabel(20, 20, "General");

	mTuningId = CreateOptionLabel(20, 60, SubtractiveParamToString(SubParameter::Tuning), kTuningOptions, KS_ARRAY_SIZE(kTuningOptions));
	mDriveId = CreateCounterLabel(20, 80, SubtractiveParamToString(SubParameter::Drive));
	mGainId = CreateCounterLabel(20, 100, SubtractiveParamToString(SubParameter::Gain));
	
	mPresetClb = CreateCounterLabel(20, 140, "Preset");

	// Init
	auto* presetCounter = GetElement<GuiLabelCounter>(mPresetClb);
	presetCounter->mMaxValue = 18;
	presetCounter->mMinValue = 1;

	// Setup nav
	LinkUpDown(mGainId, mDriveId);
	LinkUpDown(mDriveId, mTuningId);
	LinkUpDown(mTuningId, mPresetClb);
	LinkUpDown(mPresetClb, mGainId);

	GetElement<GuiLabelOption>(mTuningId)->Speak(2);
}

/// @brief Called once on opening
void SubGeneralPage::OnOpen(GuiPageType openType)
{
	using namespace AugCSynth::Subtractive;

	GuiBgFancyBox(10, 10, 150, 150); 

	SelectElem(mTuningId);

	LoadSubValueToLabel(mTuningId, SubParameter::Tuning);
	LoadSubValueToLabel(mDriveId, SubParameter::Drive);
	LoadSubValueToLabel(mGainId, SubParameter::Gain);

	
	GetElement<GuiLabelOption>(mTuningId)->Speak(3);
}

/// @brief Called when updating a frame
void SubGeneralPage::Update()
{
	using namespace AugCSynth::Subtractive;

	GuiPage::Update();

	SEND_COUNTER_TO_SYNTH(mTuningId, SubParameter::Tuning);
	SEND_COUNTER_TO_SYNTH(mDriveId, SubParameter::Drive);
	SEND_COUNTER_TO_SYNTH(mGainId, SubParameter::Gain);

	auto* presetCounter = GetElement<GuiLabelCounter>(mPresetClb);

	if(presetCounter->ConsumeChange())
	{
		LoadSubMemPreset(presetCounter->mValue - 1);
	}
}