/**
 * @file   TankBoss.cpp
 *
 * @brief TankBossのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月31日
 */

#include "pch.h"
#include "TankBoss.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
	// Upper（上部）
	constexpr float UPPER_RADIUS = 50.0f;
	constexpr int   UPPER_HP = 200;
	const Vector2D  UPPER_POS{ 900.0f, 350.0f };

	// Middle（中部）
	constexpr float MIDDLE_RADIUS = 50.0f;
	constexpr int   MIDDLE_HP = 300;
	const Vector2D  MIDDLE_POS{ 900.0f, 470.0f };

	// Lower（下部）
	constexpr float LOWER_RADIUS = 50.0f;
	constexpr int   LOWER_HP = 500;
	const Vector2D  LOWER_POS{ 900.0f, 590.0f };

	// 最大HP
	constexpr int MAX_HP = UPPER_HP + MIDDLE_HP + LOWER_HP;
}

/// <summary>
/// コンストラクタ
/// </summary>
TankBoss::TankBoss(GameContext& gameContext)
	: Boss{ MAX_HP }
	, m_gameContext{ gameContext }
	, m_parts{ {
	{ UPPER_POS,  UPPER_RADIUS,  UPPER_HP },
	{ MIDDLE_POS, MIDDLE_RADIUS, MIDDLE_HP },
	{ LOWER_POS,  LOWER_RADIUS,  LOWER_HP },
} }
{
}


/// <summary>
/// 初期化
/// </summary>
void TankBoss::Initialize()
{
	ResetHp();

	// 部位を全て初期化
	for (BossPart& part : m_parts)
	{
		part.Initialize();
	}
}
/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void TankBoss::Update(float elapsedTime)
{
}
/// <summary>
/// 描画
/// </summary>
void TankBoss::Render() const
{
	for (const BossPart& part : m_parts)
	{
		part.Render(m_gameContext);
	}
}

// プレイヤー等の体との判定
bool TankBoss::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const
{
	return false;
}

// いま、触れたらダメージを与える状態か
bool TankBoss::IsAttacking() const
{
	return false;
}

// プレイヤーの攻撃を受ける（当たった部位の個数を返す）
int TankBoss::TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId)
{
	return 0;
}

// HPが減ったときにする処理
void TankBoss::OnHpReduced()
{
	// SE鳴らしたり
}
