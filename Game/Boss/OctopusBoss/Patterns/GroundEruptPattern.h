/*
	@file   GroundEruptPattern.h
	@brief  地面から生えるパターンのヘッダーファイル
	@author 鈴木蒼良
	@date   2026年11月30日
*/
#pragma once
#include "AttackPattern.h"
#include "Library/GameMath.h"
#include <vector>
#include <memory>
#include <array>

class Tentacle;

class GroundEruptPattern : public AttackPattern
{
private:
	// 地面の高さ
	static constexpr float GROUND_Y = 700.0f;

	// 出現する触手の本数
	static constexpr int ERUPT_COUNT = 5;

	// 予告の出現間隔
	static constexpr float SPAWN_INTERVAL = 0.2f;

	// 予告の表示時間
	static constexpr float WARN_TIME = 0.8f;

	// 予告の円の半径
	static constexpr float WARN_RADIUS = 20.0f;

	// 触手同士の距離間隔
	static constexpr float SPACING_X = 150.0f;

	// 出現時の伸びる時間
	static constexpr float GROW_TIME = 0.3f;

	// 伸び始めも含め、攻撃判定の継続時間
	static constexpr float ATTACK_TIME = 1.0f;

	// 待機時間
	static constexpr float WAIT_TIME = 2.0f;

	// 縮んで地面に戻る時間
	static constexpr float SHRINK_TIME = 0.3f;


	// パターン開始からの経過時間
	float m_timer{};

	// PlayerのX座標
	float m_targetX{};

	// 各触手のX座標
	std::array<float, ERUPT_COUNT> m_markX{};

public:
	/// <summary>
	/// パターン開始時の初期化
	/// </summary>
	/// <param name="tentacles">操作対象の触手たち</param>
	void Start(
		std::vector<std::unique_ptr<Tentacle>>& tentacles,
		const Vector2D& playerPos) override;


	/// <summary>
	/// パターン終了時の設定
	/// </summary>
	/// <param name="tentacles">操作対象の触手たち</param>
	void End(std::vector<std::unique_ptr<Tentacle>>& tentacles) override;


	/// <summary>
	/// 更新
	/// </summary>
	/// <param name="elapsedTime">経過時間</param>
	/// <param name="tentacles">操作対象の触手たち</param>
	/// <param name="playerPos">Playerの位置</param>
	void Update(
		float elapsedTime,
		std::vector<std::unique_ptr<Tentacle>>& tentacles,
		const Vector2D& playerPos
	) override;


	/// <summary>
	/// 描画
	/// </summary>
	void Render() const override;


	/// <summary>
	/// 終了しているかを取得
	/// </summary>
	/// <returns>終了していたらtrue</returns>
	bool IsFinished() const override
	{
		return 
			m_timer 
			>= (ERUPT_COUNT - 1) * SPAWN_INTERVAL + WARN_TIME;
	}


	/// <summary>
	/// この攻撃パターンで必要な触手の本数を取得する
	/// </summary>
	/// <returns>必要な触手の本数</returns>
	int GetRequiredTentacleCount() const override
	{
		return ERUPT_COUNT;
	}
};