/*
 * @file   MyLibDrawProgressBorder.cpp
 * @brief  矩形の、周囲に進行度に応じた枠線を描画するDXライブラリ向け関数群
 * @author 鈴木蒼良
 * @date   2026年12月30日
*/

#include "pch.h"
#include "MyLibDrawProgressBorder.h"

/// <summary>
/// 進行度(0.0～1.0)に応じて矩形の周囲に白い枠を描画
/// </summary>
/// <param name="left"></param>
/// <param name="top"></param>
/// <param name="right"></param>
/// <param name="bottom"></param>
/// <param name="progress"></param>
void mylib::DrawProgressBorder(int left, int top, int right, int bottom, float progress)
{

	if (progress <= 0.0f)
	{
		return;
	}

	if (progress > 1.0f)
	{
		progress = 1.0f;
	}

	const unsigned int white = GetColor(255, 255, 255);
	const int thickness = 3; // 枠の太さ

	const int width = right - left;
	const int height = bottom - top;
	const int perimeter = (width + height) * 2;
	int remaining = static_cast<int>(perimeter * progress);

	// 1. 上辺（左 -> 右）
	if (remaining > 0)
	{
		const int len = (remaining < width) ? remaining : width;
		DrawBox(left, top, left + len, top + thickness, white, TRUE);
		remaining -= width;
	}

	// 2. 右辺（上 -> 下）
	if (remaining > 0)
	{
		const int len = (remaining < height) ? remaining : height;
		DrawBox(right - thickness, top, right, top + len, white, TRUE);
		remaining -= height;
	}

	// 3. 下辺（右 -> 左）
	if (remaining > 0)
	{
		const int len = (remaining < width) ? remaining : width;
		DrawBox(right - len, bottom - thickness, right, bottom, white, TRUE);
		remaining -= width;
	}

	// 4. 左辺（下 -> 上）
	if (remaining > 0)
	{
		const int len = (remaining < height) ? remaining : height;
		DrawBox(left, bottom - len, left + thickness, bottom, white, TRUE);
	}

}