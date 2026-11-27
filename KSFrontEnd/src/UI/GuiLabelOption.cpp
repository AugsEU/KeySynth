// ============================================================================
// Include
// ============================================================================
#include "GuiLabelOption.h"
#include <Screen\ScreenDisplay.h>





// ============================================================================
// GuiLabelOption
// ============================================================================

void GuiLabelOption::SetOptions(const char** options, int numOptions)
{
	mOptions = options;
	mNumOptions = numOptions;
	AUG_LOG("[%p]Set opts %p %d", this, mOptions, mNumOptions);
}

void GuiLabelOption::Draw(bool selected)
{
	Display_t& screen = GetScreen();
	screen.SetCursor(mX, mY);
	screen.SetTextColor(selected ? mHighlightColor : mTextColor);
	screen.SetTextSize(mTextSize);

	int longestOpt = 0;

	AUG_LOG("%p Gets of %d %p", this, mNumOptions, mOptions);
	// for(int i = 0; i < mNumOptions; ++i)
	// {
	// 	AUG_LOG("Strlen of %s", mOptions[i]);
	// 	longestOpt = std::max(longestOpt, (int)strlen(mOptions[i]));
	// }
	// longestOpt += std::max(mTabSpacing, (uint16_t)strlen(mLabel));

	//std::array<char, kStrBufSize> buf;
	//GenerateText(buf);

	screen.ClearTextArea((uint16_t)longestOpt, gGuiColorBackground);
	//screen.DrawText(buf.data(), gGuiColorBackground);
}


bool GuiLabelOption::OnKeyPress(uint8_t keycode)
{
	if(keycode == mAddKeycode)
	{
		mValue += 1;
		if(mValue > mNumOptions) 
			mValue = mNumOptions;

		SetChanged();
		return true;
	}
	else if(keycode == mMinusKeycode)
	{
		mValue -= 1;
		if(mValue < mNumOptions)
			mValue = mNumOptions;
			
		SetChanged();
		return true;
	}

	return false;
}

void GuiLabelOption::GenerateText(std::array<char, kStrBufSize>& buf)
{
	buf[0] = '\0';
	return;

// 	uint8_t cursor = 0;
// 	uint8_t currOptCursor = 0;
// 	const char* currOptStr;

// 	// Step 1: Write label
// 	while(mLabel[cursor] != '\0')
// 	{
// 		buf[cursor] = mLabel[cursor];
// 		cursor++;
// 		if(cursor+1 >= (uint8_t)buf.size()) goto textEnd;
// 	}

// 	// Step 2: Pad to tab spacing
// 	while(cursor < mTabSpacing)
// 	{
// 		if(cursor+1 >= (uint8_t)buf.size()) goto textEnd;
// 		buf[cursor] = ' ';	
// 		++cursor;
// 	}

// 	// Step 3: Write option
// 	currOptStr = mOptions[mValue];
// 	currOptCursor = 0;

// 	while(currOptStr[currOptCursor] != '\0')
// 	{
// 		buf[cursor] = currOptStr[currOptCursor];
// 		currOptCursor++;
// 		cursor++;
// 		if(cursor+1 >= (uint8_t)buf.size()) goto textEnd;
// 	}

// 	// End: Write null terminator
// textEnd:
// 	buf[cursor] = '\0';
}