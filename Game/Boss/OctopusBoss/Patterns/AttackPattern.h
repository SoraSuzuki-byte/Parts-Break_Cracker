/*
	@file   AttackPattern.h
	@brief  攻撃パターンの基底クラス
	@author 鈴木蒼良
	@date   2026年11月26日
*/
#pragma once
#include "Library/GameMath.h"
#include <vector>
#include <memory>
class Tentacle;
struct BossContext;

class AttackPattern
{
public:
	// コンストラクタ
	AttackPattern() = default;

	// デストラクタ
	virtual ~AttackPattern() = default;
	
	// パターン開始時の初期化
	virtual void Start(
		std::vector<std::unique_ptr<Tentacle>>& tentacles,
		const Vector2D& playerPos) = 0;

	// パターン終了時の設定
	virtual void End(std::vector<std::unique_ptr<Tentacle>>& tentacles) = 0;

	// 更新
	virtual void Update(
		float elapsedTime,
		std::vector<std::unique_ptr<Tentacle>>& tentacles,
		const Vector2D& playerPos
	) = 0;

	// 描画（パターン独自の）
	virtual void Render() const {}


	// 今の状況で使えるか（距離条件・クールダウンなど。既定は常に使える）
	virtual bool CanUse(const BossContext& /*context*/) const { return true; }

	// 選ばれやすさ（大きいほど選ばれやすい）
	virtual float GetWeight(const BossContext& /*context*/) const { return 1.0f; }

	// 終了しているかどうか
	virtual bool IsFinished() const = 0;

	// この攻撃パターンで必要な触手の本数を取得する（プール確保用）
	virtual int GetRequiredTentacleCount() const { return 0; }

	virtual float GetChanceTime() const { return 2.0f; } // デフォルトのチャンス時間
};