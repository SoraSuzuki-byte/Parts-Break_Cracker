/**
 * @file   BossImageID.h
 *
 * @brief  ボスの画像のIDを管理するファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月5日
 */
#include <optional>
#include "Game/Common/ResourceIdentifiers.h"


// 部位画像の種類（BossPart と BossPartState の両方で使う）
enum class PartImage
{
	None,
	Normal,
	Damaged,
	Attack,

	Broken,

	Count,
};





// 部位一つぶんの画像セット（どのリソースを使うかの指定）
struct PartImageSet
{
	sora::GraphicsID  normal;
	sora::GraphicsID  damaged;
	sora::GraphicsID  attack;
	sora::AnimationID breakEffect;

	std::optional<sora::GraphicsID> broken;  // 空なら壊れたら描かない
};