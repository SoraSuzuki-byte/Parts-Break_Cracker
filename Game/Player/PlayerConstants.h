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
	// HPアイコンの位置
	constexpr float HP_POS_X = 20.0f;
	constexpr float HP_POS_Y = 200.0f;
	// HPアイコンの間隔
	constexpr float HP_ICON_DISTANCE = 50.0f;



	// 被ダメージ関連
	constexpr int   MAX_HP = 10;
	constexpr float INVINCIBLE_TIME = 2.0f;   ///< ダメージ後の無敵時間（秒）
	constexpr float BLINK_INTERVAL = 0.1f;       ///< 無敵時間の点滅の間隔
	constexpr float DAMAGE_EFFECT_TIME = 1.25f;  ///< 被弾演出の長さ（秒）
	constexpr float DAMAGE_SHAKE_INTERVAL = 0.03f;///< 揺れが切り替わる間隔（秒）
	constexpr int   DAMAGE_SHAKE_WIDTH = 3;      ///< 揺れ幅（px）
	constexpr int   DAMAGE_COLOR_SHIFT = 6;      ///< 色ズレ幅（px）
	constexpr int   DAMAGE_GHOST_ALPHA = 160;    ///< 色ズレの濃さ（0～255）
	constexpr int   BLINK_ALPHA = 160;           ///< 点滅中の濃さ（0～255）


	// 見た目
	constexpr float SPRITE_HEIGHT = 34.0f;      ///< 画像1フレームの高さ
	constexpr float WIDTH = 47.0f;              ///< 本体の幅
	constexpr float HALF_WIDTH = WIDTH * 0.5f;  ///< 幅の半分
	constexpr float HEIGHT = 32.0f;             ///< 本体の高さ
	constexpr float BODY_RADIUS = 15.0f;        ///< 体の円の半径(半円の半径)



	// 動き
	constexpr float MOVE_SPEED  = 380.0f;  ///< 移動速度（px/秒）
	constexpr float JUMP_SPEED  = -900.0f; ///< ジャンプの初速（px/秒、上向きが負）
	constexpr float GRAVITY     = 1800.0f; ///< 重力加速度（px/秒^2）


	// 攻撃 関連
	constexpr float ATTACK_RADIUS = 40.0f; ///< 攻撃の円の半径
	constexpr float ATTACK_REACH  = 80.0f; ///< 体の中心から、攻撃の円の中心までの距離
	constexpr int   ATTACK_DAMAGE = 50;    ///< 攻撃のダメージ量
	constexpr float ATTACK_TIME     = 0.3f; ///< 攻撃の持続時間（秒）
	constexpr float ATTACK_COOLDOWN = 0.01f;///< 攻撃のクールダウン（秒）


	// チャージ＆発射
	constexpr float CHARGE_TIME = 0.8f;        // 発射までの秒数
	constexpr float CHARGE_OFFSET_X = 50.0f;       // 体の中心から横へのずれ
	constexpr float CHARGE_MIN_RADIUS = 6.0f;
	constexpr float CHARGE_MAX_RADIUS = 24.0f;    // BeamBallの半径と同じ
	constexpr int   BEAM_DAMAGE = 100; // ビームボールの攻撃力

}