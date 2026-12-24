/*
	@file   AttackPattern.h
	@brief  攻撃パターンの基底クラス
	@author 鈴木蒼良
	@date   2026年12月18日
*/
#pragma once
#include "Library/GameMath.h"
#include <vector>
#include <memory>
class Tentacle;
struct AttackContext;

class AttackPattern
{
public:
	virtual ~AttackPattern() = default;
	virtual void Begin(AttackContext& context) = 0;
	virtual void Update(AttackContext& context, float elapsedTime) = 0;
	virtual bool IsFinished() const = 0;
	virtual void End(AttackContext& context) = 0;
	virtual void Cancel(AttackContext& context) = 0;

};