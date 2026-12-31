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
#include "Game/Boss/TankBoss/TankBoss.h"
#include <cassert>
#include <algorithm>

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
PlayScene::PlayScene(GameContext& gameContext, BossID bossID)
    : m_gameContext{ gameContext }
    , m_bossID{ bossID }
    , m_playerHpUI{ gameContext.m_resourceManager }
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
    // ステージに合わせたロード
    LoadStage();

    // プレイヤーの初期化
    if (m_player)
    {
        m_player->Initialize();
        m_playerHpUI.Reset(PlayerConstants::MAX_HP);
    }

    // ボスの生成・初期化
    m_boss = CreateBoss();
    m_boss->Initialize();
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


	// Wキーが押されたら初期化
    if (keyTrigger & PAD_INPUT_R) {
        //m_boss->Initialize();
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
            m_gameContext.m_resourceManager.PlaySe(sora::SeID::PlayerDamaged, DX_PLAYTYPE_BACK);
        }
    }


    // Player更新
    m_player->Update(elapsedTime, keyCondition, keyTrigger);
    // 足場とPlayerの当たり判定
    UpdateOneWayPlatform();

    // プレイヤの最新位置をボスに渡す
    m_boss->SetTargetPosition(m_player->GetBodyCenter());

    // m_bossのHpを更新
    m_boss->UpdateHpBar(elapsedTime);
    // Boss更新
    m_boss->Update(elapsedTime);


    // HPアイコンの更新
    m_playerHpUI.Update(m_player->GetHp(), elapsedTime);

    // ビームボールとEnemyの当たり判定
    const BeamBall& beam = m_player->GetBeamBall();
    if (beam.IsActive())
    {
        const int hitCount = m_boss->TakeDamageByCircle(
            beam.GetPosition(), beam.GetRadius(),
            PlayerConstants::BEAM_DAMAGE, beam.GetAttackId());

        if (hitCount > 0) m_player->OnBeamBallHit();
    }
}






/// <summary>
/// 描画
/// </summary>
void PlayScene::Render()
{
    // 背景の描画
    DrawGraph(0, 0, m_bgHandle, TRUE);

    // 足場を描画
    const int op_Gh = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::OnewayPlatform);
    m_oneWay.Render(op_Gh);

    m_boss->RenderHpBar(m_gameContext.m_resourceManager);
    m_boss->Render();
    m_player->Render();


    // HPアイコンを描画
    m_playerHpUI.Render();
}





/// <summary>
/// 終了処理
/// </summary>
void PlayScene::Finalize()
{
    m_player->Finalize();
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
  /// Playerと足場の当たり判定
  /// </summary>
void PlayScene::UpdateOneWayPlatform()
{
    const float x = m_player->GetX();
    const float y = m_player->GetY();
    const float half = PlayerConstants::HALF_WIDTH;

    // 立っている = 前後の足元が同じ位置でも着地判定が通る
    const bool isStanding = m_oneWay.FindLandingY(x, half, y, y).has_value();

    // 下キーで下りる（この回は着地判定をしない）
    if (isStanding && m_player->WantsToDrop())
    {
        m_player->DropThrough();
        return;
    }

    // 上昇中はすり抜ける
    if (m_player->GetVelocityY() < 0.0f) {
        return;
    }

    const auto landingY = m_oneWay.FindLandingY(x, half, m_player->GetPrevY(), y);
    if (landingY)
    {
        m_player->LandOn(*landingY);
    }
}



/// <summary>
/// 選択中のボスIDに応じてBossを生成する
/// </summary>
/// <returns>生成したボスの所有権を持つ unique_ptr</returns> 
std::unique_ptr<Boss> PlayScene::CreateBoss() const
{
    switch (m_bossID)
    {
        case BossID::Tank:
        {
            return std::make_unique<TankBoss>(m_gameContext);
        }
        case BossID::Octopus:
        {
            return std::make_unique<OctopusBoss>(m_gameContext);
        }
        //case BossID::Wyrm:
        //{
        //    return std::make_unique<WyrmBoss>(m_gameContext);
        //}


        default:
            assert(!"PlayScene::CreateBoss::未実装のボスです");
            return nullptr;
    }
}

/// <summary>
/// ステージに合わせたロード
/// </summary>
void PlayScene::LoadStage()
{
    const char* csvPath = nullptr;

    switch (m_bossID)
    {
        case BossID::Tank:
        {
            m_bgHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgStage01);
            csvPath = "Resources/Stage/Stage01.csv";
            break;
        }

        case BossID::Octopus:
        {
            m_bgHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgStage02);
            csvPath = "Resources/Stage/Stage02.csv";
            break;
        }
        default:
        {
            assert(!"PlayScene::LoadStage::未実装のステージです");
            return;
        }
    }

    const bool loaded = m_oneWay.Load(csvPath);
    assert(loaded && "足場のCSVが読み込めません");

}
