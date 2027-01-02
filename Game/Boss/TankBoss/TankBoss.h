/**
 * @file   TankBoss.h
 *
 * @brief TankBossのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月31日
 */

#pragma once
#include <array>

#include "TankCannon.h"
#include "TankBomber.h"
#include "TankMissile.h"
#include "Game/Boss/Boss.h"
#include "Game/Boss/BossPart.h"
#include "Game/Common/Animator.h"
struct AttackContext;
struct GameContext;

// 戦車の部位
enum class TankPart { Upper, Middle, Lower, Count };


class TankBoss
	: public Boss
{
public:
#pragma region コンストラクタ・コピーとムーブの禁止
	// コンストラクタ
	TankBoss(GameContext& gameContext);
	// 触手（Tentacle）が TankBoss の this を覚えるので、コピーおよびムーブを禁止する
	TankBoss(const TankBoss&) = delete;
	TankBoss& operator=(const TankBoss&) = delete;
	TankBoss(TankBoss&&) = delete;
	TankBoss& operator=(TankBoss&&) = delete;
#pragma endregion
#pragma region Boss からのオーバーライド
	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() const override;
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const override;
	bool IsAttacking() const override;
	int TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId) override;
	void OnHpReduced() override;
#pragma endregion
// 公開される関数


#pragma region 内部実装（隠ぺいされる関数）
private:
	/// <summary>
	/// 移動
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void Move(float elapsedTime);

#pragma endregion

// 変数
private:
	// ゲームコンテキスト
	GameContext& m_gameContext;

	std::array<BossPart, static_cast<int>(TankPart::Count)> m_parts;
	Vector2D m_position{};

	// 主砲
	TankCannon m_cannon;
	// 爆弾投下
	TankBomber m_bomber;
	// ミサイル
	TankMissile m_missile;
};