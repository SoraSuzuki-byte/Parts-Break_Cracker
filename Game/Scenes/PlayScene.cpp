/*
    @file   PlayScene.cpp
    @brief  プレイシーンクラス
    @author 鈴木蒼良
    @date   2026年10月29日
*/
#include "pch.h"
#include "PlayScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"
#include "Game/Player/PlayerConstants.h"

#include "Game/Player/Player.h"
#include "Game/Boss/OctopusBoss/OctopusBoss.h"
#include <cassert>
#include <algorithm>

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
PlayScene::PlayScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
    m_player = std::make_unique<Player>(gameContext);
}

/// <summary>
/// デストラクタ
/// </summary>
PlayScene::~PlayScene() = default;

/// <summary>
/// 初期化
/// </summary>
void PlayScene::Initialize()
{

    // プレイヤーの初期化
    if (m_player)
    {
        m_player->Initialize();
        m_prevHp = PlayerConstants::MAX_HP;
    }

    // ボスの生成・初期化
    m_boss = std::make_unique<OctopusBoss>(m_gameContext);
}





/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void PlayScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    if (m_boss->GetHp() <= 0) {
        // 勝ちを設定
        sceneManager.SetBattleResult(BattleResult::PlayerWin);
        // リザルトシーンへ
        sceneManager.RequestNextSceneID(SceneID::ResultSceneID);
        return;
    }
    if (m_player->GetHp() <= 0) {
        // 負けを設定
        sceneManager.SetBattleResult(BattleResult::PlayerLose);
        // リザルトシーンへ
        sceneManager.RequestNextSceneID(SceneID::ResultSceneID);
        return;
    }


	// Wキーが押されたら
    if (keyTrigger & PAD_INPUT_R) {
		// Bossを初期化する
        m_boss->Initialize();
    }

    // Playerの攻撃が触手に当たるか
    if (m_player->CanDealAttackDamage()) // 攻撃判定を出せるなら
    {
        // 当たった部位へダメージを与え、当たった部位の個数を取得する
        const int hitCount = m_boss->TakeDamageByCircle(
            m_player->GetAttackCenter(),
            m_player->GetAttackRadius(),
            PlayerConstants::ATTACK_DAMAGE,
            m_player->GetAttackId());
    }

    // 触手とPlayerの体の判定（押し戻しと、触手が攻撃中ならPlayerにダメージを与える）
    Vector2D pushOut;
    bool dealsDamage = false;

    if (m_boss->IsCollidingWithCircle(
        m_player->GetBodyCenter(),
        m_player->GetBodyRadius(),
        pushOut,
        dealsDamage))
    {
        // 触れていれば、攻撃中でなくても押し戻す
        m_player->ApplyPushOut(pushOut);

        // ダメージは、攻撃中のときだけ
        if (dealsDamage)
        {
            m_player->TakeDamage(1);
        }
    }


    // Player更新
    m_player->Update(elapsedTime, keyCondition, keyTrigger);

    // プレイヤの最新位置をボスに渡す
    m_boss->SetTargetPosition(m_player->GetBodyCenter());

    // Boss更新
    m_boss->Update(elapsedTime);


    // HP減少エフェクトの更新
    UpdatePlayerHpEffect(elapsedTime);
}






/// <summary>
/// 描画
/// </summary>
void PlayScene::Render()
{
    const int graphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgStage01);
	DrawGraph(0, 0, graphicsHandle, TRUE);

    m_boss->Render();
    m_player->Render();
    m_boss->RenderHpBar();


    // HPアイコンを描画
    DrawPlayerHp();
}





/// <summary>
/// 終了処理
/// </summary>
void PlayScene::Finalize()
{
}





/// <summary>
/// デバッグ表示
/// </summary>
void PlayScene::DebugDraw()
{
    //mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y, L"Play Scene", mylib::StringAlign::Center, 50);

#if defined(_DEBUG)
    // デバッグ時に表示したいことを、ここに書く
#endif

}






/// <summary>
/// PlayerのHPアイコンを描画
/// </summary>
void PlayScene::DrawPlayerHp()
{

    // 半分にした値を使う
    int halfHp = m_player->GetHp() / 2;

    // 半分削れていたら、そのアイコンにする
    if (m_player->GetHp() % 2 == 1) // 奇数だったら
    {
        DrawGraph(
            PlayerConstants::HP_POS_X,
            PlayerConstants::HP_POS_Y + (halfHp * PlayerConstants::HP_ICON_DISTANCE),
            m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::IconHpHalf),
            true
        );
    }

    for (int i = 0; i < halfHp; i++)
    {
        DrawGraph(
            PlayerConstants::HP_POS_X,
            PlayerConstants::HP_POS_Y + (i * PlayerConstants::HP_ICON_DISTANCE),
            m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::IconHpMax),
            true
        );
    }

    // ダメージを受けた時のHPアイコンのエフェクト
    m_hpIconEffect.Render();
}







/// <summary>
/// 破壊エフェクトを流す
/// </summary>
/// <param name="elapsedTime">経過時間</param>
void PlayScene::UpdatePlayerHpEffect(float elapsedTime)
{
    const int hp = m_player->GetHp();

    if (hp < m_prevHp)
    {
        // 変化した一番下のアイコン(アイコンは50x50なので中心は +25)
        const int index = (m_prevHp - 1) / 2;
        const int centerX = PlayerConstants::HP_POS_X + 25;
        const int centerY = PlayerConstants::HP_POS_Y + (index * PlayerConstants::HP_ICON_DISTANCE) + 25;

        m_hpIconEffect.Start(m_gameContext.m_resourceManager, centerX, centerY);
    }
    m_prevHp = hp;

    m_hpIconEffect.Update(elapsedTime);
}