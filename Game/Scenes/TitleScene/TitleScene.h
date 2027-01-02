/*
    @file   TitleScene.h
    @brief  タイトルシーンクラス
    @author 鈴木蒼良
    @date   2026年10月28日
*/

#pragma once
#include "Game/Scenes/IScene.h"
#include "TitleSlime.h"

// 前方宣言
class SceneManager;
struct GameContext;

enum TitleMenuOption
{
    Tutorial,
    BossPlay,
    Exit,

    Count
};

// クラスの定義
class TitleScene final // 「final」を付ければ、もし　このクラスの派生クラスを作っちゃっても、コンパイラでエラーにしてくれる
    : public IScene
{
/// 定数
private:
    // 決定に必要な長押し時間
    static constexpr float EnterConfirmDuration = 0.5f;

	// カーソルの点滅間隔（秒）
    static constexpr float CURSOR_BLINK_INTERVAL_MS = 0.5f;

/// 変数
private: 
    // ゲームコンテキスト
    GameContext& m_gameContext;

	// タイトル画面のスライム
    TitleSlime m_slime;

    // 選ばれているメニューオプションを保持する変数
    TitleMenuOption m_currentMenuOption = Tutorial;

    // Enterキー長押し時間（秒）
    float m_enterHoldTime{};

    // 選択中カーソルの点滅タイマー
    float m_cursorBlinkTimer{};

    // 前フレームのEnterキー押下状態（トリガー検出用）
    bool m_prevEnterPressed = false;

    // チラつき用のカウンタ
    int m_renderFrame{};

/// 関数
public:
    // コンストラクタ / デストラクタ
    explicit TitleScene(GameContext& gameContext);
    virtual ~TitleScene() override = default;

    // 初期化、更新、描画、後始末、デバッグ表示、ポーズできるか
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render()override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;
    virtual bool CanPause() const override { return false; }


private:
    // 選択中メニューの実行処理
    void ExecuteSelectedOption(SceneManager& sceneManager);
};