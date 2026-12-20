/*
	@file   AttackContext.h
	@brief  攻撃パターンのコンテキスト（構造体）
	@author 鈴木蒼良
	@date   2026年12月18日
*/
#pragma once
#include "Library/GameMath.h"
class Tentacle;

struct AttackContext
{
	Tentacle& slamTentacle;     // 叩きつけ触手
	Tentacle& thrustTentacle;   // 突き触手
	Vector2D playerPosition{};  // プレイヤーの位置
};