/*
 * @file   PauseMenu.h
 * @brief  ポーズメニュークラス
 * @author 鈴木蒼良
 * @date   2026年12月30日
 */
#pragma once

// 前方宣言
struct GameContext;

class PauseMenu
{
public:
    explicit PauseMenu(GameContext& gameContext);

    void Update(float elapsedTime, int keyTrigger);
    void Render() const;
    void Reset();

// 取得
public:
    /// <summary>
    /// 有効中か
    /// </summary>
    /// <returns>開いていれば true</returns>
    bool IsActive() const { return m_state != State::Closed; }

    /// <summary>
    /// タイトルへ戻るか？
    /// </summary>
    /// <returns>タイトルに戻るのか</returns>
    bool IsTitleRequested() const { return m_state == State::TitleDecided; }

// 内部実装
private:
    // ポーズメニューの状態
    enum class State { Closed, Open, CancelBlink, TitleBlink, TitleDecided };

    /// <summary>
    /// ポーズメニューが開いている状態（Open）の更新処理を行う
    /// </summary>
    /// <param name="elapsedTime">前フレームからの経過時間（秒）</param>
    /// <param name="keyTrigger">今フレームで押された入力フラグ</param>
    void UpdateOpen(float elapsedTime, int keyTrigger);

    /// <summary>
    /// ゲージの更新
    /// </summary>
    /// <param name="elapsedTime">前フレームからの経過時間</param>
    void UpdateGauge(float elapsedTime);

    /// <summary>
    /// 状態を切り替える
    /// </summary>
    /// <param name="state">切り替える状態</param>
    void ChangeState(State state);

    /// <summary>
    /// 選択中項目を光らせる（点滅状態を含む）を描画する
    /// </summary>
    void DrawHighlight() const;

    /// <summary>
    /// ゲージSEの再生・停止
    /// </summary>
    /// <param name="isCharging">ゲージが進んでいるか</param>
    void UpdateGaugeSe(bool isCharging);  

// 取得
private:
    /// <summary>
    /// 点滅演出で現在表示するフェーズかどうかを返す
    /// </summary>
    /// <returns>表示するタイミングなら true、非表示なら false</returns>
    bool IsBlinkVisible() const;

    GameContext& m_gameContext;
    State m_state = State::Closed;
    float m_timer = 0.0f;  // 点滅の経過時間
    float m_gauge = 0.0f;  // 0:空 1:満タン

    bool m_isGaugeSePlaying = false; // ゲージSEが再生中か
};