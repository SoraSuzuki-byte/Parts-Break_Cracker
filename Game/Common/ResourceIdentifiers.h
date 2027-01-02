/*
    @file   ResourceIdentifiers.h
    @brief  リソースで使用するIDの一覧
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#pragma once

// 「uint8_t」は、8ビットの符号なし（マイナスがない）整数型のこと
// 「uint8_t」 の最大値は 255 です
namespace sora
{
    enum class GraphicsID : uint16_t
    {
		// タイトル画面のUI
        TitleUI,

        // 背景
        BgTitle,
        BgTutorial,
        BgSelect,
        BgWin,
        BgLose,
        BgStage01,
        BgStage02,
        // ロゴ
        Logo,
        // ポーズ画面
        Pause,
        // スライムのHP
        IconHpMax,
        IconHpHalf,
        // BossのHP
        BossHpBack,
        BossHpDamage,
        BossHpFill,
        BossHpFrame,
        // 戦車ボス
        TankBarrel,
        TankUpper,
        TankMiddle,
        TankLower,
        TankBarrelBroken,
        TankUpperBroken,
        TankMiddleBroken,
        TankLowerBroken,
        // タコボス
        TentacleNormal,
        TentacleDamaged,
        TentacleAttack,
        OctopusFace,
        OctopusFaceAttack,

        // ガラスケース
        GlassNormal,
        GlassCrackSmall,
        GlassCrackLarge,
        GlassFrame,

        // スイッチ
        SwitchOff,
        SwitchOn,
        // ドア
        DoorClosed,
        DoorOpen,

        // 足場よ
        OnewayPlatformTutorial,
        OnewayPlatform,
    };
    

    // アニメーション(分割画像)ID
    enum class AnimationID : uint16_t
    {
        // スライムの
        SlimeIdle,
        SlimeAttack,
        SlimeRun,
        SlimeJump,
		SlimeFall,
        SlimeAttackEffect,
        HpIconBreakEffect,
        // ビームボール
        BeamBallCharge,
        BeamBallLaunch,
        BeamBallLoop,
        BeamBallHit,

        // BossのHP
        BossHpHit,
        // タコボス
        TentacleBroken,
        ChargeEffect,
        BeamEffect,

        // ガラス割れる
        GlassBreak,
    };



    // サウンドID
    enum class BgmID : uint8_t
    {
        None,
        Title,
    };
    enum class SeID : uint8_t
    {
        // 決定音
        Decide,

        // ポーズした時・キャンセル時
        Pause,
        // ポーズメニューのゲージ
        PauseGauge,

        //ガラスケース
        GlassDamage,
        GlassBreak,

        // スライムアタック（近接）
        SlimeAttack,
        // ビームボール
        BeamBallCharge,
        BeamBallFlying,
        BeamBallHit,
        // Playerの被ダメージ音
        PlayerDamaged,

        // タコの部位破壊音
        PartBreakOctopus
    };
}

/*
    NOTE:
    ■「enum」などが野良にならないように名前空間で括っています
    ・グローバル空間で名前の重複を防ぐベストプラクティス
    ・全ての自作コードを共通の名前空間で括るとよい

    ■enumの型
    ・int：４バイト、uint8_t：１バイトなので、メモリの抑制になる
    ・構造体ではパディングの関係でintに切り上げられるので、意味がないかも
    ・迷ったらデフォルトのintやunsigned intを使う
*/
