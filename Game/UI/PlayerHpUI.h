/**
 * @file   PlayerHpUI.h
 *
 * @brief   PlayerのHPアイコン表示
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月8日
 */
#pragma once
#include "HpIconEffect.h"

class ResourceManager;

class PlayerHpUI
{
private:
	const ResourceManager& m_resourceManager;   // 参照だけ借りる
	HpIconEffect m_effect;
	int m_prevHp = 0;
	int m_currentHp = 0;

public:
	explicit PlayerHpUI(const ResourceManager& rm);

	// HPの初期値を設定(エフェクトを出さないため、開始時に呼ぶ)
	void Reset(int hp);

	// 毎フレーム、現在のHPを渡す
	void Update(int hp, float elapsedTime);

	void Render() const;
};