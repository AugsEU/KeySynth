// ============================================================================
// Include
// ============================================================================
#include "GuiLabelSlider.h"
#include <Screen\ScreenDisplay.h>
#include "AugMath.h"

// ============================================================================
// GuiLabelSlider
// ============================================================================

void GuiLabelSlider::Update(AugCLib::uTimeMs dt, bool selected)
{

}

void GuiLabelSlider::Draw(bool selected)
{
	Display_t& screen = GetScreen();
	screen.SetCursor(mX, mY);
	screen.SetTextColor(selected ? mHighlightColor : mTextColor);
	screen.SetTextSize(mTextSize);

	uint16_t clearLen = (uint16_t)strlen(mLabel);

	screen.ClearTextArea(clearLen, gGuiColorBackground);
	screen.DrawText(mLabel, gGuiColorBackground);

	uint16_t barX = mX + mSliderStart;
	uint16_t barW = mSliderEnd - mSliderStart;
	
	// Clear area
	screen.FillRect(barX, mY, barW, 12, gGuiColorBackground);
	// Draw bar
	screen.DrawRect(barX, mY + 6, barW, 4, gGuiColorPrimary);

	uint16_t sliderX = ((mValue - mMinValue) * barW)/ (mMaxValue - mMinValue);

	screen.FillRect(barX +sliderX, mY+4, 2, 8, selected ? gGuiColorHighlight : gGuiColorPrimary);

}


bool GuiLabelSlider::OnKeyPress(uint8_t keycode)
{
	if(keycode == mAddKeycode)
	{
		mValue += 1;
		if(mValue > mMaxValue) 
			mValue = mMaxValue;

		SetChanged();
		return true;
	}
	else if(keycode == mMinusKeycode)
	{
		mValue -= 1;
		if(mValue < mMinValue)
			mValue = mMinValue;
			
		SetChanged();
		return true;
	}


	return false;
}


// ============================================================================
// Private
// ============================================================================
