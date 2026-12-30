/*
    @file   TutorialScene.h
    @brief  チュートリアルシーンクラス
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#pragma once
#include <memory>
#include <optional>
#include <string>
#include "Game/Scenes/IScene.h"
#include "Game/Scenes/TutorialScene/GlassCase.h"
#include "Game/Scenes/TutorialScene/SwitchDoor.h"
#include "Game/Stage/OneWayPlatform.h"
#include "Library/MyLib/MyLibTextWindow.h"

// 前方宣言
class SceneManager;
struct GameContext;
class Player;

// クラスの定義
class TutorialScene final
    : public IScene
{
public:
    // コンストラクタ / デストラクタ
    explicit TutorialScene(GameContext& gameContext);
    virtual ~TutorialScene() override;

    // 初期化、更新、描画、後始末、デバッグ表示、ポーズできるか
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render()override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;
    virtual bool CanPause() const override { return true; }

private:
    void UpdateStep(SceneManager& sceneManager, float elapsedTime);
    void ChangeMessage(const std::wstring& message);
    void UpdateTextWindow(float elapsedTime);
    void OpenTextWindow(const std::wstring& message);

    /// <summary>
    /// Playerと足場の当たり判定
    /// </summary>
    void UpdateOneWayPlatform();


private:
    // チュートリアルの進行段階
    enum class Step
    {
        BreakGlass,     // ガラスを割る
        GlassBroken,    // 「割れた」の表示中
        HitSwitch,      // ビームボールでスイッチを押す
        ExitDoor,       // 扉の先へ進む
        Finished,       // 終了（シーン遷移待ち）
    };

    // ゲームコンテキスト
    GameContext& m_gameContext;

    // Playerオブジェクト
    std::unique_ptr<Player> m_player;

    // ガラスケース
    GlassCase m_glass;

    // スイッチドア
    SwitchDoor m_switchDoor;

    // 足場
    OneWayPlatform m_oneWay;


    // テキストウィンドウ（上部横長・高速文字送り＆消去・左右中央収縮）
    mylib::TextWindow m_textWindow;
    std::optional<std::wstring> m_nextMessage;  // 閉じ終わったら表示する文章

    Step m_step = Step::BreakGlass;
    float m_messageTimer = 0.0f;  // 「割れた」を表示している時間
    int m_fontHandle = -1; // チュートリアル文章用フォント


};