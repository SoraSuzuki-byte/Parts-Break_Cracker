/*
    @file   TutorialScene.cpp
    @brief  チュートリアルシーンクラス
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#include "pch.h"
#include "TutorialScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Screen.h"
#include "Game/Common/GameContext.h"
#include "Game/GameConstants.h"
#include "Library/MyLib/MyLibDrawString.h"
#include "Library/MyLib/MyLibCircleCollision.h"
#include "Game/Player/PlayerConstants.h"
#include "Game/Player/Player.h"

namespace
{
    // ガラスケースの大きさ（画像に合わせて調整する）
    constexpr float GLASS_HALF_WIDTH = 118.0f;
    constexpr float GLASS_HEIGHT = 220.0f;
    // 位置
    constexpr float GLASS_CENTER_POS_X = 200.0f;

    // 中で攻撃すれば、向きや位置に関係なく当たる大きさ
    constexpr float GLASS_HIT_RADIUS = GLASS_HALF_WIDTH * 2.0f;


}

// ウィンドウの文字
namespace
{
    constexpr int TUTORIAL_FONT_SIZE = 32;      // 文字の大きさ
    constexpr int TUTORIAL_FONT_THICKNESS = 3;  // 文字の太さ

    const wchar_t* const MESSAGE_GLASS =
        L"ガラスを割りたい...\n"
        L"Spaceキーを押して 攻撃をしよう！";
    const wchar_t* const MESSAGE_BROKEN =
        L"ガラスが割れた！";

    // テキストウィンドウの見た目の設定
    mylib::TextWindowConfig MakeTextWindowConfig(int fontHandle)
    {
        mylib::TextWindowConfig config{};
        config.width = static_cast<int>(Screen::WIDTH * 0.8f);
        config.height = 140;
        config.posX = (Screen::WIDTH - config.width) / 2;
        config.posY = 36;

        // パディングと行間（ウィンドウ内基準）
        config.paddingLeft = 32;
        config.paddingRight = 32;
        config.paddingTop = 22;
        config.paddingBottom = 22;
        config.lineSpacing = 10;

        // 背景・枠線
        config.bgColor = 0x0E131A;
        config.bgAlpha = 195;
        config.borderColor = 0x9AD0FF;
        config.borderAlpha = 235;
        config.borderThickness = 2;

        // 文字色・フォント
        config.textColor = 0xFFFFFF;
        config.textAlpha = 255;
        config.fontHandle = fontHandle;

        // 実装しながら調整するパラメータ
        config.openDuration = 0.25f;
        config.closeDuration = 0.25f;
        config.typingCharsPerSec = 110.0f;
        config.eraseCharsPerSec = 220.0f;
        return config;
    }

}




/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
TutorialScene::TutorialScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
    m_player = std::make_unique<Player>(gameContext);

    m_fontHandle = CreateFontToHandle(
        nullptr, TUTORIAL_FONT_SIZE, TUTORIAL_FONT_THICKNESS,
        DX_FONTTYPE_ANTIALIASING);
}

/// <summary>
/// デストラクタ
/// </summary>
TutorialScene::~TutorialScene()
{
    if (m_fontHandle != -1) {
        DeleteFontToHandle(m_fontHandle);
    }
}

/// <summary>
/// 初期化
/// </summary>
void TutorialScene::Initialize()
{
    m_step = Step::BreakGlass;
    m_nextMessage.reset();

    m_player->Initialize();

    // プレイヤーの初期位置を囲むように、床の上へ置く
    m_glassCenter = { GLASS_CENTER_POS_X, GameConstants::GROUND_Y - GLASS_HEIGHT / 2.0f };
    m_glassHitCount = 0;
    m_lastHitAttackId = -1;

    OpenTextWindow(MESSAGE_GLASS);

    //m_gameContext.m_resourceManager.PlayBgm(sora::BgmID::Title, true);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void TutorialScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    if (m_player->GetHp() <= 0) {
        // 負けを設定
        sceneManager.SetBattleResult(BattleResult::PlayerLose);
        // リザルトシーンへ
        sceneManager.RequestNextSceneID(SceneID::ResultSceneID);
        return;
    }

    // ガラスの中では移動と攻撃はできるが、チャージはできない
    if (m_step == Step::BreakGlass)
    {
        keyCondition &= ~PAD_INPUT_10;
    }

    m_player->Update(elapsedTime, keyCondition, keyTrigger);

    if (m_step == Step::BreakGlass)
    {
        KeepPlayerInGlass();
        UpdateGlass();
    }

    UpdateTextWindow(elapsedTime);
}

/// <summary>
/// 描画
/// </summary>
void TutorialScene::Render()
{
    const int graphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgTutorial);
    DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle, TRUE);

    m_player->Render();
    RenderGlass();  // プレイヤーより手前に描く？？？

    m_textWindow.Render();
}


/// <summary>
/// 終了処理
/// </summary>
void TutorialScene::Finalize()
{
    m_player->Finalize();
}

/// <summary>
/// デバッグ表示
/// </summary>
void TutorialScene::DebugDraw()
{
    mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y, L"Tutorial Scene", mylib::StringAlign::Center, 50);

#if defined(_DEBUG)
    DrawString(Screen::WIDTH - 120, Screen::HEIGHT - 30, L"Tutorial Scene", Colors::YELLOW);
#endif
}



/// <summary>
/// プレイヤーをガラスの内側に押し戻す
/// </summary>
void TutorialScene::KeepPlayerInGlass()
{
    const Vector2D center = m_player->GetBodyCenter();
    const float radius = m_player->GetBodyRadius();

    // 体の中心が動ける範囲
    const float minX = m_glassCenter.x - GLASS_HALF_WIDTH + radius;
    const float maxX = m_glassCenter.x + GLASS_HALF_WIDTH - radius;
    const float minY = m_glassCenter.y - GLASS_HEIGHT / 2.0f + radius;

    const Vector2D pushOut{
        std::clamp(center.x, minX, maxX) - center.x,
        std::max(center.y, minY) - center.y };

    // 天井にぶつかったら上昇を止める
    if (pushOut.y > 0.0f)
    {
        m_player->SetVelocityY(0.0f);
    }
    m_player->ApplyPushOut(pushOut);
}


/// <summary>
/// ガラスへの攻撃判定
/// </summary>
void TutorialScene::UpdateGlass()
{
    if (!m_player->CanDealAttackDamage()) return;
    if (m_player->GetAttackId() == m_lastHitAttackId) return;

    const mylib::BoundingCircle attack{ m_player->GetAttackCenter(), m_player->GetAttackRadius() };
    const mylib::BoundingCircle glass{ m_glassCenter, GLASS_HIT_RADIUS };
    if (!mylib::IsCircleHit(attack, glass)) return;

    m_lastHitAttackId = m_player->GetAttackId();
    ++m_glassHitCount;

    if (m_glassHitCount >= GLASS_HITS_TO_BREAK)
    {
        m_step = Step::GlassBroken;
        ChangeMessage(MESSAGE_BROKEN);
    }
}


/// <summary>
/// ガラスの描画（ダメージに応じて画像を変える。割れたら描かない）
/// </summary>
void TutorialScene::RenderGlass() const
{
    if (m_step != Step::BreakGlass) return;

    // 添字 = 攻撃が当たった回数
    const std::array<sora::GraphicsID, GLASS_HITS_TO_BREAK> textures{
        sora::GraphicsID::GlassNormal,
        sora::GraphicsID::GlassCrackSmall,
        sora::GraphicsID::GlassCrackLarge };

    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(textures[m_glassHitCount]);
    DrawRotaGraph(static_cast<int>(m_glassCenter.x), static_cast<int>(m_glassCenter.y),
        1.0, 0.0, handle, TRUE);
}


/// <summary>
/// 今のウィンドウを閉じて、次の文章を予約する
/// </summary>
void TutorialScene::ChangeMessage(const std::wstring& message)
{
    // すでに閉じる途中なら、Close() は重ねて呼ばない
    if (!m_nextMessage && !m_textWindow.IsClosed())
    {
        m_textWindow.Close();
    }
    m_nextMessage = message;
}


/// <summary>
/// テキストウィンドウの更新（閉じ終わったら次の文章を開く）
/// </summary>
void TutorialScene::UpdateTextWindow(float elapsedTime)
{
    m_textWindow.Update(elapsedTime);

    if (m_nextMessage && m_textWindow.IsClosed())
    {
        OpenTextWindow(*m_nextMessage);
        m_nextMessage.reset();
    }
}


/// <summary>
/// テキストウィンドウを開く
/// </summary>
void TutorialScene::OpenTextWindow(const std::wstring& message)
{
    m_textWindow.Open(message, MakeTextWindowConfig(m_fontHandle));
}