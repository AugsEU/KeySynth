// ============================================================================
// Include
// ============================================================================
#include "GuiLabelCounter.h"
#include <Screen\ScreenDisplay.h>
#include "AugMath.h"

// ============================================================================
// GuiLabelCounter
// ============================================================================

void GuiLabelCounter::Update(AugCLib::uTimeMs dt, bool selected)
{
	if(!selected)
	{
		mWriteCursor = 0xff;
	}
}

void GuiLabelCounter::Draw(bool selected)
{
	Display_t& screen = GetScreen();
	screen.SetCursor(mX, mY);
	screen.SetTextColor(selected ? mHighlightColor : mTextColor);
	screen.SetTextSize(mTextSize);

	std::array<char, kStrBufSize> buf;
	GenerateText(buf);

	uint16_t clearLen = 0;
	clearLen += std::max((uint16_t)strlen(mLabel), mTabSpacing) + 1;
	clearLen += 2; // <>
	if(mMinValue < 0)
	{
		clearLen += std::max(AugCLib::NumDigits(mMaxValue), AugCLib::NumDigits(mMinValue)+1);
	}
	else
	{
		clearLen += AugCLib::NumDigits(mMaxValue);
	}

	screen.ClearTextArea(clearLen, gGuiColorBackground);
	screen.DrawText(buf.data(), gGuiColorBackground);
}


bool GuiLabelCounter::OnKeyPress(uint8_t keycode)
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

	if(HandleNumpadInput(keycode))
	{
		return true;
	}

	return false;
}


// ============================================================================
// Private
// ============================================================================

void GuiLabelCounter::GenerateText(std::array<char, kStrBufSize>& buf)
{
	uint8_t cursor = 0;

	// Step 1: label
	while(mLabel[cursor] != '\0')
	{
		buf[cursor] = mLabel[cursor];
		cursor++;
		if(cursor + 1 >= (uint8_t)buf.size()) goto textEnd;
	}

	// Step 2: pad to tab
	while(cursor < mTabSpacing)
	{
		buf[cursor] = ' ';
		cursor++;
		if(cursor + 1 >= (uint8_t)buf.size()) goto textEnd;
	}

	// Step 3: draw number
	snprintf(buf.data() + cursor, buf.size() - cursor, " <%d>", mValue);
	return;

	textEnd:
	buf[cursor] = '\0';
}

bool GuiLabelCounter::HandleNumpadInput(uint8_t keycode)
{
	switch (keycode)
	{
	case KS_KEYCODE_NUM_0:
		AddNumpadInput(0);
		return true;
	case KS_KEYCODE_NUM_1:
		AddNumpadInput(1);
		return true;
	case KS_KEYCODE_NUM_2:
		AddNumpadInput(2);
		return true;
	case KS_KEYCODE_NUM_3:
		AddNumpadInput(3);
		return true;
	case KS_KEYCODE_NUM_4:
		AddNumpadInput(4);
		return true;
	case KS_KEYCODE_NUM_5:
		AddNumpadInput(5);
		return true;
	case KS_KEYCODE_NUM_6:
		AddNumpadInput(6);
		return true;
	case KS_KEYCODE_NUM_7:
		AddNumpadInput(7);
		return true;
	case KS_KEYCODE_NUM_8:
		AddNumpadInput(8);
		return true;
	case KS_KEYCODE_NUM_9:
		AddNumpadInput(9);
		return true;
	case KS_KEYCODE_NUM_ENTER:
		SubmitNumpad();
		return true;
	default:
		break;
	}

	return false;
}

void GuiLabelCounter::AddNumpadInput(uint8_t nextDigit)
{
	bool isNegative = mValue < 0;
	int valueToAdd = isNegative ? -(int)nextDigit : (int)nextDigit;
	if(mWriteCursor == 0xff)
	{
		mWriteCursor = 1;
		mValue = valueToAdd;
	}
	else
	{
		mValue *= 10;
		mValue += valueToAdd;
		mWriteCursor++;
	}

	uint8_t maxDigits = AugCLib::NumDigits(mMaxValue);

	if(maxDigits == mWriteCursor)
	{
		SubmitNumpad();
	}

	if(mValue > mMaxValue) 
		mValue = mMaxValue;
	else if(mValue < mMinValue)
		mValue = mMinValue;
	
	SetChanged();
}

void GuiLabelCounter::SubmitNumpad()
{
	mWriteCursor = 0xff;
}