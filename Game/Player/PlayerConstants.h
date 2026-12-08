/**
 * @file   PlayerConstants.h
 *
 * @brief  Playerの定数をまとめるヘッダファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月5日
 */
#pragma once

namespace PlayerConstants
{
	constexpr float GROUND_Y = 700.0f;            ///< 地面のY座標（足元の位置）


	// HPアイコンの位置
	constexpr float HP_POS_X = 20.0f;
	constexpr float HP_POS_Y = 200.0f;

	// HPアイコンの間隔
	constexpr float HP_ICON_DISTANCE = 50.0f;




	// 見た目
	constexpr float SPRITE_HEIGHT = 34.0f;      ///< 画像1フレームの高さ
	constexpr float WIDTH = 47.0f;              ///< 本体の幅
	constexpr float HALF_WIDTH = WIDTH * 0.5f;  ///< 幅の半分
	constexpr float HEIGHT = 32.0f;             ///< 本体の高さ
	constexpr float BODY_RADIUS = 15.0f;        ///< 体の円の半径(半円の半径)


	// 動き
	constexpr float MOVE_SPEED  = 240.0f;  ///< 移動速度（px/秒）
	constexpr float JUMP_SPEED  = -700.0f; ///< ジャンプの初速（px/秒、上向きが負）
	constexpr float GRAVITY     = 2000.0f; ///< 重力加速度（px/秒^2）

	constexpr float ATTACK_RADIUS = 40.0f; ///< 攻撃の円の半径
	constexpr float ATTACK_REACH  = 80.0f; ///< 体の中心から、攻撃の円の中心までの距離
	constexpr int   ATTACK_DAMAGE = 50;    ///< 攻撃のダメージ量

	constexpr float ATTACK_TIME = 0.3f;    ///< 攻撃の持続時間（秒）
	constexpr float ATTACK_COOLDOWN = 0.3f;///< 攻撃のクールダウン（秒）


	// 被ダメージ関連
	constexpr int   MAX_HP = 10;
	constexpr float INVINCIBLE_TIME = 1.0f;   ///< ダメージ後の無敵時間（秒）

}