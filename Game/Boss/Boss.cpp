/**
 * @file   Boss.cpp
 *
 * @brief  Bossたちの基底クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月24日
 */

#include "pch.h"
#include "Boss.h"

/// <summary>
/// BossのHpバーの描画
/// </summary>
void Boss::RenderHpBar(const ResourceManager& resources) const
{
	constexpr int BAR_X = 240;
	constexpr int BAR_Y = 0;
	m_hpBar.Render(resources, BAR_X, BAR_Y);
}




/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="maxHp">Bossの最大Hp</param>
Boss::Boss(int maxHp)
	: m_maxHp{ maxHp }
	, m_hp   { maxHp }
{
}




/// <summary>
/// Hpを減らす
/// </summary>
/// <param name="amount">減らす量</param>
void Boss::ReduceHp(int amount)
{
	// 倒した後や、減らない場合は演出を出さない
	if (m_maxHp <= 0 || m_hp <= 0 || amount <= 0) return;

	m_hp = (amount < m_hp) ? m_hp - amount : 0;
	m_hpBar.OnDamaged(static_cast<float>(m_hp) / static_cast<float>(m_maxHp));

	// Hpが減った時にしたい処理
	OnHpReduced();
}



/// <summary>
/// Hpのリセット
/// </summary>
void Boss::ResetHp()
{
	m_hp = m_maxHp;
	m_hpBar.Reset();
}