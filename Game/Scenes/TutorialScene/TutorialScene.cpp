/*
    @file   TutorialScene.cpp
    @brief  チュートリアルシーンクラス
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#include "pch.h"
#include "TutorialScene.h"
#include "Game/Scenes/SceneID.h"
#include "Game/Scenes/SceneManager.h"
#include "Game/Screen.h"
#include "Game/GameConstants.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"

#include "Game/Player/PlayerConstants.h"
#include "Game/Player/Player.h"

#include <cassert>
//#include <algorithm>


namespace
{
    constexpr float GLASS_CENTER_POS_X = 200.0f;  // ガラスケースの位置

    // スイッチと扉の位置（ステージに合わせて調整する）
    constexpr float SWITCH_X = Screen::WIDTH - 20.0f;
    constexpr float SWITCH_PLATFORM_Y = GameConstants::GROUND_Y - 230.0f;  // 撃つ足場の上面
    constexpr float DOOR_X = Screen::WIDTH - 100.0f;

    constexpr float BROKEN_MESSAGE_TIME = 3.0f;  // 「割れた」を表示する秒数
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
    const wchar_t* const MESSAGE_SWITCH =
        L"スイッチを作動させるには...\n"
        L"足場の上で Spaceキーを\"長押し\"してみよう";
    const wchar_t* const MESSAGE_DOOR =
        L"扉が開いた！\n"
        L"先へ進もう";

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
    , m_glass{ gameContext }
    , m_switchDoor{ gameContext }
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
    // 足場の読み込み
    const bool loaded = m_oneWay.Load("Resources/Stage/Tutorial.csv");
    assert(loaded && "oneway.csv が読み込めません");

    m_step = Step::BreakGlass;
    m_nextMessage.reset();
    m_messageTimer = 0.0f;

    m_player->Initialize();

    m_glass.Initialize(GLASS_CENTER_POS_X);

    // スイッチは、足場から撃ったビームボールが通る高さに置く
    m_switchDoor.Initialize(
        { SWITCH_X, SWITCH_PLATFORM_Y - PlayerConstants::BODY_RADIUS },
        { DOOR_X, GameConstants::GROUND_Y });

    OpenTextWindow(MESSAGE_GLASS);

    //m_gameContext.m_resourceManager.PlayBgm(sora::BgmID::Title, true);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void TutorialScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    if (m_player->GetHp() <= 0) 
    {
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
    // 足場とPlayerの当たり判定
    UpdateOneWayPlatform();
    m_glass.Update(*m_player, elapsedTime);
    m_switchDoor.Update(*m_player);

    // ステップの進行
    UpdateStep(sceneManager, elapsedTime);

    // テキストウィンドウの更新
    UpdateTextWindow(elapsedTime);

}

/// <summary>
/// 描画
/// </summary>
void TutorialScene::Render()
{
    const int graphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgTutorial);
    DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle, TRUE);

    m_switchDoor.Render();
    m_player->Render();

    // 足場を描画
    const int op_Gh = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::OnewayPlatformTutorial);
    m_oneWay.Render(op_Gh);

    m_glass.RenderBack();
    m_glass.RenderFront();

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
/// チュートリアルの進行
/// </summary>
void TutorialScene::UpdateStep(SceneManager& sceneManager, float elapsedTime)
{
    // スイッチは、案内の表示を待たずに押されても進める
    if (m_switchDoor.IsOpen() && (m_step == Step::GlassBroken || m_step == Step::HitSwitch))
    {
        m_step = Step::ExitDoor;
        ChangeMessage(MESSAGE_DOOR);
    }

    switch (m_step)
    {
    case Step::BreakGlass:
        if (m_glass.IsBroken())
        {
            m_step = Step::GlassBroken;
            ChangeMessage(MESSAGE_BROKEN);
        }
        break;

    case Step::GlassBroken:
        // ウィンドウが「割れた」に切り替わってから時間を数える
        if (m_nextMessage) break;

        m_messageTimer += elapsedTime;
        if (m_messageTimer >= BROKEN_MESSAGE_TIME)
        {
            m_step = Step::HitSwitch;
            ChangeMessage(MESSAGE_SWITCH);
        }
        break;

    case Step::ExitDoor:
        if (m_switchDoor.IsPassed(*m_player))
        {
            m_step = Step::Finished;
            sceneManager.RequestNextSceneID(SceneID::TitleSceneID);
        }
        break;

    case Step::HitSwitch:
    case Step::Finished:
        break;
    }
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




/// <summary>
  /// Playerと足場の当たり判定
  /// </summary>
void TutorialScene::UpdateOneWayPlatform()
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
