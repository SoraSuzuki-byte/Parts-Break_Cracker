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
	// { normal, damaged, attack, breakEffect }それぞれのテクスチャIDをまとめた構造体
	const PartImageSet UPPER_IMAGES
	{
		sora::GraphicsID::TankUpper,
		sora::GraphicsID::TankUpper,
		sora::GraphicsID::TankUpper,
		sora::AnimationID::TentacleBroken,
		sora::GraphicsID::TankUpperBroken 
	};
	const PartImageSet MIDDLE_IMAGES
	{ 
		sora::GraphicsID::TankMiddle,
		sora::GraphicsID::TankMiddle,
		sora::GraphicsID::TankMiddle,
		sora::AnimationID::TentacleBroken,
		sora::GraphicsID::TankMiddleBroken 
	};
	const PartImageSet LOWER_IMAGES
	{ 
		sora::GraphicsID::TankLower,  
		sora::GraphicsID::TankLower,  
		sora::GraphicsID::TankLower,  
		sora::AnimationID::TentacleBroken, 
		sora::GraphicsID::TankLowerBroken
	};


	constexpr float MOVE_SPEED = 60.0f;   // 1秒あたりの移動量
	constexpr float STOP_DISTANCE = 300.0f;  // この距離まで近づいたら止まる


	// TankBoss全体の基準座標（中心位置）
	const Vector2D TANK_POS{ 900.0f, 490.0f };

	// Upper（上部）
	constexpr float UPPER_RADIUS = 50.0f;
	constexpr int   UPPER_HP = 200;
	const HitBox UPPER_BOX{ { -4.0f, -22.0f },{ 124.0f, 30.0f } };

	// Middle（中部）
	constexpr float MIDDLE_RADIUS = 50.0f;
	constexpr int   MIDDLE_HP = 600;
	const HitBox MIDDLE_BOX{ { -2.0f,  30.0f },{ 130.0f, 20.0f } };

	// Lower（下部）
	constexpr float LOWER_RADIUS = 50.0f;
	constexpr int   LOWER_HP = 1000;
	const HitBox LOWER_BOX{ { 0.0f, 101.0f },{ 166.0f, 53.0f } };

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
	{ TANK_POS,  UPPER_RADIUS,  UPPER_HP },
	{ TANK_POS, MIDDLE_RADIUS, MIDDLE_HP },
	{ TANK_POS,  LOWER_RADIUS,  LOWER_HP },
} }
{
	// 部位の当たり判定を設定
	m_parts[static_cast<int>(TankPart::Upper)].SetHitBox(UPPER_BOX);
	m_parts[static_cast<int>(TankPart::Middle)].SetHitBox(MIDDLE_BOX);
	m_parts[static_cast<int>(TankPart::Lower)].SetHitBox(LOWER_BOX);

	// 画像を設定
	const ResourceManager& resources = m_gameContext.m_resourceManager;
	m_parts[static_cast<int>(TankPart::Upper)].SetImages(resources, UPPER_IMAGES);
	m_parts[static_cast<int>(TankPart::Middle)].SetImages(resources, MIDDLE_IMAGES);
	m_parts[static_cast<int>(TankPart::Lower)].SetImages(resources, LOWER_IMAGES);
	m_cannon.SetImages(
		resources.GetGraphicsHandle(sora::GraphicsID::TankBarrel),
		resources.GetGraphicsHandle(sora::GraphicsID::TankBarrelBroken)
	);

	// 壊れても押し出し判定を残すように設定
	for (BossPart& part : m_parts)
	{
		part.SetSolidWhenBroken(true);
	}
}

/// <summary>
/// 初期化
/// </summary>
void TankBoss::Initialize()
{
	// 位置の初期化
	m_position = TANK_POS;
	for (BossPart& part : m_parts) part.SetPosition(m_position);

	// HPの初期化
	ResetHp();
	// 部位を全て初期化
	for (BossPart& part : m_parts)
	{
		part.Initialize();
	}
	m_cannon.Reset();
	m_bomber.Reset();
	m_missile.Reset();
}
/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void TankBoss::Update(float elapsedTime)
{
	// 下部が壊れていなければ、移動する
	if (!m_parts[static_cast<int>(TankPart::Lower)].IsBroken())
	{
		Move(elapsedTime);
	}

	// 上部が壊れていなければ、主砲を更新する
	const bool canTurn = !m_parts[static_cast<int>(TankPart::Upper)].IsBroken();
	m_cannon.Update(elapsedTime, m_position, GetTargetPosition(), canTurn);

	// 中部が壊れていなければ、爆弾投下を更新する
	const bool canThrow = !m_parts[static_cast<int>(TankPart::Middle)].IsBroken();
	m_bomber.Update(elapsedTime, m_position, canThrow);

	// 中部が壊れていなければ、ミサイルを更新する
	const bool canFire = !m_parts[static_cast<int>(TankPart::Middle)].IsBroken();
	m_missile.Update(elapsedTime, m_position, GetTargetPosition(), canFire);

	for (BossPart& part : m_parts)
	{
		part.SetPosition(m_position);  // 3部位とも同じ座標
		part.Update(elapsedTime);      // 破壊エフェクト用
	}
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

	m_bomber.Render();
	m_missile.Render();

	const bool isUpperBroken = m_parts[static_cast<int>(TankPart::Upper)].IsBroken();
	m_cannon.Render(m_position, isUpperBroken);
}


/// <summary>
/// 円との衝突判定	(Playerとの当たり判定に使用)
/// </summary>
/// <param name="center">円の中心座標</param>
/// <param name="radius">円の半径</param>
/// <param name="pushOut">押し出しベクトル</param>
/// <param name="dealsDamage">ダメージを与えるか</param>
/// <returns>衝突していればtrue</returns>
bool TankBoss::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const
{
	dealsDamage = false;  // 攻撃はまだない

	if (m_cannon.IsShellHit(center, radius) || m_bomber.IsExplosionHit(center, radius) || m_missile.IsExplosionHit(center, radius)) 
	{
		dealsDamage = true;
		pushOut = { 0.0f, 0.0f };  // 弾は押し出さない
		return true;
	}

	for (const BossPart& part : m_parts)
	{
		if (part.CalcPushOut(center, radius, pushOut)) return true;
	}
	return false;
}


/// <summary>
/// いま、触れたらダメージを与える状態か
/// </summary>
/// <returns>攻撃中ならtrue</returns>
bool TankBoss::IsAttacking() const
{
	return false;
}


/// <summary>
/// プレイヤーの攻撃を受け、実際に減った分だけボス全体のHPを減らす
/// </summary>
/// <param name="center">攻撃判定の円の中心座標</param>
/// <param name="radius">攻撃判定の円の半径</param>
/// <param name="damage">与えるダメージ量</param>
/// <param name="attackId">多段ヒット防止用の攻撃識別ID</param>
/// <returns>ダメージを与えた部位の個数</returns>
int TankBoss::TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId)
{
	int hitCount = 0;

	for (BossPart& part : m_parts)
	{
		// 当たっていなければ、スキップ
		if (!part.IsHit(center, radius)) {
			continue;
		}

		// ダメージ計算
		const int hpBefore = part.GetHp();
		if (part.TakeDamageFromAttack(damage, attackId))
		{
			const int hpAfter = part.GetHp();
			const int actualDamage = hpBefore - hpAfter;
			if (actualDamage > 0)
			{
				ReduceHp(actualDamage);
			}
			++hitCount;
		}
	}
	return hitCount;
}


/// <summary>
/// HPが減ったときにする処理
/// </summary>
void TankBoss::OnHpReduced()
{
	// SE鳴らしたり
}


/// <summary>
/// 移動
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void TankBoss::Move(float elapsedTime)
{
	const float distanceX = GetTargetPosition().x - m_position.x;
	if (std::abs(distanceX) <= STOP_DISTANCE) return;

	const float direction = (distanceX > 0.0f) ? 1.0f : -1.0f;
	m_position.x += direction * MOVE_SPEED * elapsedTime;
}
