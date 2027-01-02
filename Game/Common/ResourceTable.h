/*
	@file   ResourceTable.h
	@brief  リソースのIDとファイルパスの対応表
	@author 鈴木蒼良
	@date   2026年10月29日
*/
#pragma once
#include "ResourceIdentifiers.h"

// マクロ（#define）は、コンパイルの直前(プリプロセス時)に指定した文字列へ置換される
#define SORA_TEXTURE_DIR L"Resources/Textures/"
#define SORA_BGM_DIR L"Resources/Sounds/BGM/"
#define SORA_SE_DIR L"Resources/Sounds/SE/"


namespace sora
{
	// 静止画
	struct GraphicsEntry
	{
		GraphicsID id;
		const wchar_t* path;
	};
	inline constexpr GraphicsEntry GRAPHICS_TABLE[] =
	{
		// タイトル画面のUI
		{ GraphicsID::TitleUI, SORA_TEXTURE_DIR L"title_UI.png" },

		// 背景
		{ GraphicsID::BgTitle,    SORA_TEXTURE_DIR L"bg_title.png" },
		{ GraphicsID::BgTutorial, SORA_TEXTURE_DIR L"bg_tutorial.jpeg" },
		{ GraphicsID::BgSelect,   SORA_TEXTURE_DIR L"bg_select.png" },
		{ GraphicsID::BgWin,      SORA_TEXTURE_DIR L"bg_win.jpg" },
		{ GraphicsID::BgLose,     SORA_TEXTURE_DIR L"bg_lose.jpg" },
		{ GraphicsID::BgStage01,  SORA_TEXTURE_DIR L"bg_stage01.png" },
		{ GraphicsID::BgStage02,  SORA_TEXTURE_DIR L"bg_stage02.jpg" },
		// ロゴ
		{ GraphicsID::Logo,  SORA_TEXTURE_DIR L"Logo.png" },
		// ポーズ画面
		{ GraphicsID::Pause,  SORA_TEXTURE_DIR L"PauseImage.png" },
		// スライムのHP
		{ GraphicsID::IconHpMax,  SORA_TEXTURE_DIR L"hpIcon_max.png" },
		{ GraphicsID::IconHpHalf, SORA_TEXTURE_DIR L"hpIcon_half.png" },
		// BossのHP
		{ GraphicsID::BossHpBack,   SORA_TEXTURE_DIR L"BossHP/boss_hp_back.png" },
		{ GraphicsID::BossHpDamage, SORA_TEXTURE_DIR L"BossHP/boss_hp_damage.png" },
		{ GraphicsID::BossHpFill,   SORA_TEXTURE_DIR L"BossHP/boss_hp_fill.png" },
		{ GraphicsID::BossHpFrame,  SORA_TEXTURE_DIR L"BossHP/boss_hp_frame.png" },
		// 戦車ボス
		{ GraphicsID::TankBarrel,       SORA_TEXTURE_DIR L"TankBoss/TankBarrel.png" },
		{ GraphicsID::TankUpper,  SORA_TEXTURE_DIR L"TankBoss/TankUpper.png" },
		{ GraphicsID::TankMiddle, SORA_TEXTURE_DIR L"TankBoss/TankMiddle.png" },
		{ GraphicsID::TankLower,  SORA_TEXTURE_DIR L"TankBoss/TankLower.png" },
		{ GraphicsID::TankBarrelBroken,       SORA_TEXTURE_DIR L"TankBoss/TankBarrelBroken.png" },
		{ GraphicsID::TankUpperBroken,  SORA_TEXTURE_DIR L"TankBoss/TankUpperBroken.png" },
		{ GraphicsID::TankMiddleBroken, SORA_TEXTURE_DIR L"TankBoss/TankMiddleBroken.png" },
		{ GraphicsID::TankLowerBroken,  SORA_TEXTURE_DIR L"TankBoss/TankLowerBroken.png" },
		// タコボス
		{ GraphicsID::TentacleNormal,    SORA_TEXTURE_DIR L"OctopusBoss/TentacleNormal.png" },
		{ GraphicsID::TentacleDamaged,   SORA_TEXTURE_DIR L"OctopusBoss/TentacleDamaged.png" },
		{ GraphicsID::TentacleAttack,    SORA_TEXTURE_DIR L"OctopusBoss/TentacleAttack.png" },
		{ GraphicsID::OctopusFace,      SORA_TEXTURE_DIR L"OctopusBoss/OctopusFace.png" },
		{ GraphicsID::OctopusFaceAttack, SORA_TEXTURE_DIR L"OctopusBoss/OctopusFace_Attack.png" },

		// ガラスケース
		{ GraphicsID::GlassNormal,     SORA_TEXTURE_DIR L"Glass/GlassNormal.png" },
		{ GraphicsID::GlassCrackSmall, SORA_TEXTURE_DIR L"Glass/GlassCrackSmall.png" },
		{ GraphicsID::GlassCrackLarge, SORA_TEXTURE_DIR L"Glass/GlassCrackLarge.png" },
		{ GraphicsID::GlassFrame,      SORA_TEXTURE_DIR L"Glass/GlassFrame.png" },
		// スイッチ
		{ GraphicsID::SwitchOff,      SORA_TEXTURE_DIR L"SwitchOff.png" },
		{ GraphicsID::SwitchOn,       SORA_TEXTURE_DIR L"SwitchOn.png" },
		// ドア
		{ GraphicsID::DoorClosed,      SORA_TEXTURE_DIR L"DoorClosed.png" },
		{ GraphicsID::DoorOpen,      SORA_TEXTURE_DIR L"DoorOpen.png" },
		// 足場よ
		{ GraphicsID::OnewayPlatformTutorial, SORA_TEXTURE_DIR L"oneway_platform_Tutorial.png" },
		{ GraphicsID::OnewayPlatform,         SORA_TEXTURE_DIR L"oneway_platform.png" },
	};






	// アニメーション -------------------------------------------------------------------------------------------
	struct AnimationEntry
	{
		AnimationID id;
		const wchar_t* path;
		int allNum;   // 全コマ数
		int xNum;     // 横の分割数
		int yNum;     // 縦の分割数
		int xSize;    // 1コマの幅
		int ySize;    // 1コマの高さ
	};
	inline constexpr AnimationEntry ANIMATION_TABLE[] =
	{
		// id                      path                                  all xN yN  w   h
		// スライムの
		{ AnimationID::SlimeIdle,   SORA_TEXTURE_DIR L"SlimeIdle.png",   8,  8, 1,128, 34 },
		{ AnimationID::SlimeAttack, SORA_TEXTURE_DIR L"SlimeAttack.png", 5,  5, 1, 128, 34 },
		{ AnimationID::SlimeRun,    SORA_TEXTURE_DIR L"SlimeRun.png", 7, 7, 1, 128, 34 },
		{ AnimationID::SlimeJump,   SORA_TEXTURE_DIR L"SlimeJump.png", 13, 13, 1, 128, 62 },
		{ AnimationID::SlimeFall,   SORA_TEXTURE_DIR L"SlimeFall.png", 1, 1, 1, 128, 62 },
		{ AnimationID::SlimeAttackEffect, SORA_TEXTURE_DIR L"SlimeAttackEffect.png", 5, 5, 1, 96, 80 },
		{ AnimationID::HpIconBreakEffect, SORA_TEXTURE_DIR L"hpIcon_break_effect.png", 4, 4, 1, 200, 200 },

		// ビームボール
		{ AnimationID::BeamBallCharge, SORA_TEXTURE_DIR L"BeamBall/charge_sheet.png",     18, 6, 3, 256, 256 },
		{ AnimationID::BeamBallLaunch, SORA_TEXTURE_DIR L"BeamBall/beam_ball_launch.png",  4, 4, 1, 512, 256 },
		{ AnimationID::BeamBallLoop,   SORA_TEXTURE_DIR L"BeamBall/beam_ball_loop.png",    6, 6, 1, 512, 256 },
		{ AnimationID::BeamBallHit,    SORA_TEXTURE_DIR L"BeamBall/beam_ball_hit.png",     8, 8, 1, 384, 384 },

		// BossのHP
		{ AnimationID::BossHpHit, SORA_TEXTURE_DIR L"BossHP/boss_hp_hit.png", 6, 6, 1, 160, 104 },
		// タコボス
		{ AnimationID::TentacleBroken, SORA_TEXTURE_DIR L"OctopusBoss/TentacleBroken.png", 16, 4, 4, 128, 128 },
		{ AnimationID::ChargeEffect,   SORA_TEXTURE_DIR L"OctopusBoss/charge_effect_sheet.png", 24, 6, 4, 355, 384 },
		{ AnimationID::BeamEffect,     SORA_TEXTURE_DIR L"OctopusBoss/beam_sheet.png", 8, 4, 2, 256, 128 },

		// ガラス割れる
		{ AnimationID::GlassBreak,     SORA_TEXTURE_DIR L"Glass/GlassBreakSheet.png", 7, 7, 1, 384, 360 },
	};






	// BGM ----------------------------------------------------------------------------------------------------
	struct BgmEntry
	{
		BgmID id;
		const wchar_t* path;
	};
	inline constexpr BgmEntry BGM_TABLE[] =
	{
		{ BgmID::Title, SORA_BGM_DIR L"Title.mp3" },
	};






	// SE ----------------------------------------------------------------------------------------------------
	struct SeEntry
	{
		SeID id;
		const wchar_t* path;
	};
	inline constexpr SeEntry SE_TABLE[] =
	{
		// 決定音
		{ SeID::Decide, SORA_SE_DIR L"decide.mp3" },

		// ポーズした時・キャンセル時
		{ SeID::Pause, SORA_SE_DIR L"pause.mp3" },
		// ポーズメニューのゲージ
		{ SeID::PauseGauge, SORA_SE_DIR L"pause_gauge.mp3" },

		// ガラスケース
		{ SeID::GlassDamage, SORA_SE_DIR L"glass_damage.mp3" },
		{ SeID::GlassBreak,  SORA_SE_DIR L"glass_break.mp3" },

		// スライムアタック（近接）
		{ SeID::SlimeAttack, SORA_SE_DIR L"slime_attack.mp3" },
		// ビームボール
		{ SeID::BeamBallCharge, SORA_SE_DIR L"beam_ball_charge.wav" },
		{ SeID::BeamBallFlying, SORA_SE_DIR L"beam_ball_flying.wav" },
		{ SeID::BeamBallHit,    SORA_SE_DIR L"beam_ball_hit.wav" },

		// Playerの被ダメージ音
		{ SeID::PlayerDamaged, SORA_SE_DIR L"player_damaged.mp3" },

		// タコの部位破壊音
		{ SeID::PartBreakOctopus,    SORA_SE_DIR L"part_break_octopus.mp3" },
	};


}
	// ヘッダーに定義を書くので inline（複数の .cpp から読まれても多重定義にならない）

    // inline について
	//ヘッダーに定義を書くと、複数の .cpp に取り込まれて多重定義になる。inline はその定義の重複を許可する指定。だから「ヘッダーに定義を書く関数・変数」に付けている。
	// 
	// 注意
	// inline を付ければ何でも解決するわけではありません。「定義が複数あっても全部同一」が前提なので、.cpp ごとに中身が違う定義を inline で書くと、未定義動作になります。