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

namespace sora
{
	struct GraphicsEntry
	{
		GraphicsID id;
		const wchar_t* path;
	};
	// 静止画
	inline constexpr GraphicsEntry GRAPHICS_TABLE[] =
	{
		{ GraphicsID::BgTitle,      SORA_TEXTURE_DIR L"bg_title.jpg" },
		{ GraphicsID::BgWin,      SORA_TEXTURE_DIR L"bg_win.jpg" },
		{ GraphicsID::BgLose,      SORA_TEXTURE_DIR L"bg_lose.jpg" },
		{ GraphicsID::BgStage01,      SORA_TEXTURE_DIR L"bg_stage01.jpg" },

		{ GraphicsID::TentacleNormal, SORA_TEXTURE_DIR L"TentacleNormal.png" },
		{ GraphicsID::TentacleDamaged, SORA_TEXTURE_DIR L"TentacleDamaged.png" },
		{ GraphicsID::TentacleAttack, SORA_TEXTURE_DIR L"TentacleAttack.png" },
		{ GraphicsID::OctopusFace, SORA_TEXTURE_DIR L"OctopusFace.png" },
		{ GraphicsID::OctopusFaceAttack, SORA_TEXTURE_DIR L"OctopusFace_Attack.png" },

		{ GraphicsID::IconHpMax, SORA_TEXTURE_DIR L"hpIcon_max.png" },
		{ GraphicsID::IconHpHalf, SORA_TEXTURE_DIR L"hpIcon_half.png" },

		{ GraphicsID::OnewayPlatform, SORA_TEXTURE_DIR L"oneway_platform.png" },



		// 追加するときは ここと
		// ResourceIdentifiers.hのGraphicsIDのenumに、1行
		
	};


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
	// アニメーション
	inline constexpr AnimationEntry ANIMATION_TABLE[] =
	{
		// id                      path                                  all xN yN  w   h
		{ AnimationID::SlimeIdle,   SORA_TEXTURE_DIR L"SlimeIdle.png",   8,  8, 1,128, 34 },
		{ AnimationID::SlimeAttack, SORA_TEXTURE_DIR L"SlimeAttack.png", 5,  5, 1, 128, 34 },
		{ AnimationID::SlimeRun, SORA_TEXTURE_DIR L"SlimeRun.png", 7, 7, 1, 128, 34 },
		{ AnimationID::SlimeJump, SORA_TEXTURE_DIR L"SlimeJump.png", 13, 13, 1, 128, 62 },
		{ AnimationID::SlimeFall, SORA_TEXTURE_DIR L"SlimeFall.png", 1, 1, 1, 128, 62 },

		{ AnimationID::SlimeAttackEffect, SORA_TEXTURE_DIR L"SlimeAttackEffect.png", 5, 5, 1, 96, 80 },
		{ AnimationID::TentacleBroken, SORA_TEXTURE_DIR L"TentacleBroken.png", 16, 4, 4, 128, 128 },
		{ AnimationID::HpIconBreakEffect, SORA_TEXTURE_DIR L"hpIcon_break_effect.png", 4, 4, 1, 200, 200 },

		{ AnimationID::ChargeEffect, SORA_TEXTURE_DIR L"charge_effect_sheet.png", 24, 6, 4, 355, 384 },
		{ AnimationID::BeamEffect, SORA_TEXTURE_DIR L"beam_sheet.png", 8, 4, 2, 256, 128 },
	};

}
	// ヘッダーに定義を書くので inline（複数の .cpp から読まれても多重定義にならない）

    // inline について
	//ヘッダーに定義を書くと、複数の .cpp に取り込まれて多重定義になる。inline はその定義の重複を許可する指定。だから「ヘッダーに定義を書く関数・変数」に付けている。
	// 
	// 注意
	// inline を付ければ何でも解決するわけではありません。「定義が複数あっても全部同一」が前提なので、.cpp ごとに中身が違う定義を inline で書くと、未定義動作になります。