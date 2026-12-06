/**
 * @file   BossImageID.h
 *
 * @brief  ボスの画像のIDを管理するファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月5日
 */



// 部位画像の種類（BossPart と BossPartState の両方で使う）
enum class PartImage
{
	None,
	OctopusNormal,
	OctopusDamaged,
	OctopusAttack,


	Count,
};
