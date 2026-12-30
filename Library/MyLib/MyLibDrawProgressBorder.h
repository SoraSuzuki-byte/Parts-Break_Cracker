/*
 * @file   MyLibDrawProgressBorder.h
 * @brief  矩形の、周囲に進行度に応じた枠線を描画するDXライブラリ向け関数群
 * @author 鈴木蒼良
 * @date   2026年12月30日
*/

namespace mylib
{
    /// <summary>
    /// 進行度(0.0～1.0)に応じて、矩形の周囲に白い枠を描画する
    /// </summary>
    void DrawProgressBorder(int left, int top, int right, int bottom, float progress);
}