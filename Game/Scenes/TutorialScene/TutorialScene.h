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
private:
    // チュートリアルの進行段階
    enum class Step
    {
        BreakGlass,     // ガラスを割る
        GlassBroken,    // ガラスが割れた後
    };

    static constexpr int GLASS_HITS_TO_BREAK = 3;  // 割れるまでの攻撃回数

    // ゲームコンテキスト
    GameContext& m_gameContext;

    //// シーンで保持するオブジェクト
    std::unique_ptr<Player> m_player;
    
    // ガラスケース
    GlassCase m_glass;

    // 足場クラスのインスタンス
    OneWayPlatform m_oneWay; 



    // テキストウィンドウ（上部横長・高速文字送り＆消去・左右中央収縮）
    mylib::TextWindow m_textWindow;
    std::optional<std::wstring> m_nextMessage;  // 閉じ終わったら表示する文章

    Step m_step = Step::BreakGlass;
    int m_fontHandle = -1; // チュートリアル文章用フォント
public:
    // コンストラクタ / デストラクタ
    explicit TutorialScene(GameContext& gameContext);
    virtual ~TutorialScene() override;

    // 初期化、更新、描画、後始末、デバッグ表示
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render()override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;

private:
    void ChangeMessage(const std::wstring& message);
    void UpdateTextWindow(float elapsedTime);
    void OpenTextWindow(const std::wstring& message);

    /// <summary>
    /// Playerと足場の当たり判定
    /// </summary>
    void UpdateOneWayPlatform();

};