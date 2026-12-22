/*
 * @file   OneWayPlatform.h
 * @brief  足場クラス
 * @author 鈴木蒼良
 * @date   2026年12月21日
 */
#pragma once
#include <optional>
#include <string>
#include <vector>

class OneWayPlatform
{
private:
	// 足場の2次元タイル配列（[row][col]）
	std::vector<std::vector<int>> m_tiles;




public:
	bool Load(const std::string& csvPath);
	void Render(int texture) const;

	// 足場に着地するなら、その上面のY座標を返す 	
	/// <summary>
	/// すり抜け足場への着地判定を行い、着地するなら足場上面のY座標を返す
	/// </summary>
	/// <param name="centerX">判定対象（キャラ等）のX中心座標。</param>
	/// <param name="halfWidth">判定対象の当たり判定の半幅</param>
	/// <param name="prevFeetY">前フレームの足元Y座標。</param>
	/// <param name="feetY">現フレームの足元Y座標。</param>
	/// <returns>着地できる場合は足場上面のY座標、着地しない場合は std::nullopt</returns>
	std::optional<float> FindLandingY(float centerX, float halfWidth,
									float prevFeetY, float feetY) const;
	// //std::optional は、C++17 から入った標準ライブラリの型で、「値が入っているかもしれないし、入っていない（空の）かもしれない」状態を安全に表す箱
	// std::optional なら「そもそも値があるか」を型で区別できます


private:
	/// <summary>
	/// ワールド座標（ピクセル）をタイルインデックスに変換
	/// </summary>
	/// <param name="pos">変換する座標（XまたはY、ピクセル単位）。</param>
	/// <returns>対応するタイルインデックス（0始まり）。</returns>
	static int ToTile(float pos);


	/// <summary>
	/// 指定したタイル座標に足場が存在するかを判定します。
	/// </summary>
	/// <param name="col">列インデックス（X方向のタイル番号、0始まり）。</param>
	/// <param name="row">行インデックス（Y方向のタイル番号、0始まり）。</param>
	/// <returns>足場タイルが存在する場合は true、存在しない場合は false。</returns>
	bool HasTile(int col, int row) const;


	/// <summary>
	/// 指定した行のX座標範囲内に、足場タイルが存在するかを判定します。
	/// </summary>
	/// <param name="row">判定する行インデックス（Y方向のタイル番号、0始まり）。</param>
	/// <param name="left">判定範囲の左端X座標（ピクセル単位）。</param>
	/// <param name="right">判定範囲の右端X座標（ピクセル単位）。</param>
	/// <returns>範囲内に1つでも足場タイルがあれば true、なければ false。</returns>
	bool HasTileInRow(int row, float left, float right) const;
};