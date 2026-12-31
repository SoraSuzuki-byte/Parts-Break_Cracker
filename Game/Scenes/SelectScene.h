/*
    @file   SelectScene.h
    @brief  セレクトシーンクラス
    @author 鈴木蒼良
    @date   2026年12月31日
*/

#pragma once
#include "Game/Scenes/IScene.h"
#include "Game/Common/BossID.h"

// 前方宣言
class SceneManager;
struct GameContext;

// クラスの定義
class SelectScene final 
    : public IScene
{
/// 関数
public:
    // コンストラクタ / デストラクタ
    explicit SelectScene(GameContext& gameContext);
    virtual ~SelectScene() override = default;

    // 初期化、更新、描画、後始末、デバッグ表示、ポーズできるか
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render()override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;
    virtual bool CanPause() const override { return false; }

// 内部処理
private:




    /// 定数
private:
    // 決定に必要な長押し時間
    static constexpr float EnterConfirmDuration = 0.5f;

    /// 変数
private:
    // ゲームコンテキスト
    GameContext& m_gameContext;

    // Enterキー長押し時間（秒）
    float m_enterHoldTime = 0.0f;
    // 前フレームのEnterキー押下状態（トリガー検出用）
    bool m_prevEnterPressed = false;


    // 今カーソルが指しているボス
    BossID m_cursor{ BossID::Octopus };

    // Enterが一度離されるまで待つか
    bool m_waitEnterRelease = true;

};