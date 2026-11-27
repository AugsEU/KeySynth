// ============================================================================
// Class for label with named options
// ----------------------------------------------------------------------------
#pragma once
#include <pch.h>
// ============================================================================
// Include
// ============================================================================
#include "GuiElement.h"


// ============================================================================
// GuiLabelOption
// ============================================================================
static const char* kEmptyOptions[] = {""};

class GuiLabelOption final : public GuiElement
{
	static constexpr size_t kStrBufSize = 64;
public:
	GuiLabelOption(uint16_t x, uint16_t y) : GuiElement(x, y) {}
	void SetOptions(const char** options, int numOptions);

	void Draw(bool selected) final;
	bool OnKeyPress(uint8_t keycode) final;

	inline void Speak(int num) { AUG_LOG("[%d] O=%p N=%d", num, mOptions, mNumOptions); }
	// Style
	const char* mLabel = "";
	uint16_t mTabSpacing = 8;
	uint16_t mTextSize = 1;
	ILI9341::ILIColor mTextColor = ILI9341_GREY;
	ILI9341::ILIColor mHighlightColor = ILI9341_WHITE;

	// Value
	int mValue = 0;

	// Keybinds
	uint8_t mAddKeycode = KS_KEYCODE_NUM_PLUS;
	uint8_t mMinusKeycode = KS_KEYCODE_NUM_MINUS;
private:
	void GenerateText(std::array<char, kStrBufSize>& buf);

	// Options array
	int mNumOptions = 1;
	const char** mOptions = kEmptyOptions;
};