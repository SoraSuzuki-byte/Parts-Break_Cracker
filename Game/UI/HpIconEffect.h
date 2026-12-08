/**
 * @file   HpIconEffect.h
 *
 * @brief   HPアイコンの破壊エフェクト
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月8日
 */

#pragma once
#include "Game/Common/Animator.h"

class ResourceManager;

class HpIconEffect
{
private:
	Animator m_animator;
	int m_x = 0;   // アイコンの中心X
	int m_y = 0;   // アイコンの中心Y

public:
	// 指定位置(アイコンの中心)で再生開始
	void Start(const ResourceManager& rm, int centerX, int centerY);

	// 更新
	void Update(float elapsedTime);

	// 描画
	void Render() const;
};