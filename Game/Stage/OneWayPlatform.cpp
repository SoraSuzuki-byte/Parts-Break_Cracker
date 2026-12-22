/*
 * @file   OneWayPlatform.cpp
 * @brief  足場クラス
 * @author 鈴木蒼良
 * @date   2026年12月21日
 */

#include "OneWayPlatform.h"
#include <cmath>
#include <fstream>
#include <sstream>
#include "Game/GameConstants.h"

 /// <summary>
 /// CSVを読み込む
 /// </summary>
bool OneWayPlatform::Load(const std::string& csvPath)
{
	std::ifstream file(csvPath);
	if (!file) {
		return false;
	}

	m_tiles.clear();
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<int> row;
		std::stringstream ss(line);
		std::string cell;
		while (std::getline(ss, cell, ','))
		{
			// 行末のカンマや改行コードによる空セルは飛ばす
			if (cell.find_first_of("0123456789") == std::string::npos) continue;
			row.push_back(std::stoi(cell));
		}
		m_tiles.push_back(row);
	}
	return true;
}





/// <summary>
/// 描画
/// </summary>
void OneWayPlatform::Render() const
{
	const int T = GameConstants::TILE_SIZE;
	for (int row = 0; row < static_cast<int>(m_tiles.size()); ++row)
	{
		for (int col = 0; col < static_cast<int>(m_tiles[row].size()); ++col)
		{
			if (!HasTile(col, row)) continue;

			// いったん、仮で四角を
			DrawBox(
				col * T,
				row * T,
				(col + 1) * T,
				(row + 1) * T,
				Colors::GRAY,
				TRUE);
		}
	}
}





// 足場に着地するなら、その上面のY座標を返す 	
/// <summary>
/// すり抜け足場への着地判定を行い、着地するなら足場上面のY座標を返す
/// </summary>
/// <param name="centerX">判定対象（キャラ等）のX中心座標。</param>
/// <param name="halfWidth">判定対象の当たり判定の半幅</param>
/// <param name="prevFeetY">前フレームの足元Y座標。</param>
/// <param name="feetY">現フレームの足元Y座標。</param>
/// <returns>着地できる場合は足場上面のY座標、着地しない場合は std::nullopt</returns>
std::optional<float> OneWayPlatform::FindLandingY(float centerX, float halfWidth,
	float prevFeetY, float feetY) const
{
	const float left = centerX - halfWidth;
	const float right = centerX + halfWidth - 1.0f;

	// 前フレームから今フレームまでに通った行を、上から順に調べる
   // （速く落ちても飛び越えない）
	for (int row = ToTile(prevFeetY); row <= ToTile(feetY); ++row)
	{
		const float top = static_cast<float>(row * GameConstants::TILE_SIZE);

		// 前フレームで、すでに足場の中や下にいたなら着地しない
		if (prevFeetY > top) continue;

		if (HasTileInRow(row, left, right)) return top;
	}
	return std::nullopt;
}





/// <summary>
/// ワールド座標（ピクセル）をタイルインデックスに変換
/// </summary>
/// <param name="pos">変換する座標（XまたはY、ピクセル単位）。</param>
/// <returns>対応するタイルインデックス（0始まり）。</returns>
int OneWayPlatform::ToTile(float pos)
{
	return static_cast<int>(std::floor(pos / GameConstants::TILE_SIZE));
}





/// <summary>
/// 指定したタイル座標に足場が存在するかを判定します。
/// </summary>
/// <param name="col">列インデックス（X方向のタイル番号、0始まり）。</param>
/// <param name="row">行インデックス（Y方向のタイル番号、0始まり）。</param>
/// <returns>足場タイルが存在する場合は true、存在しない場合は false。</returns>
bool OneWayPlatform::HasTile(int col, int row) const
{
	if (row < 0 || row >= static_cast<int>(m_tiles.size())) return false;
	if (col < 0 || col >= static_cast<int>(m_tiles[row].size())) return false;
	return m_tiles[row][col] >= 0;
}





/// <summary>
/// 指定した行のX座標範囲内に、足場タイルが存在するかを判定します。
/// </summary>
/// <param name="row">判定する行インデックス（Y方向のタイル番号、0始まり）。</param>
/// <param name="left">判定範囲の左端X座標（ピクセル単位）。</param>
/// <param name="right">判定範囲の右端X座標（ピクセル単位）。</param>
/// <returns>範囲内に1つでも足場タイルがあれば true、なければ false。</returns>
bool OneWayPlatform::HasTileInRow(int row, float left, float right) const
{
	for (int col = ToTile(left); col <= ToTile(right); ++col)
	{
		if (HasTile(col, row)) return true;
	}
	return false;
}