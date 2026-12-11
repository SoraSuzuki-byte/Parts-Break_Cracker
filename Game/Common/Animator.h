/*
 * @file   Animator.h
 * @brief  アニメーションの再生を管理するクラス
 * @author 鈴木蒼良
 * @date   2026年12月3日
 */
#pragma once
#include <vector>

class Animator
{
private:
    const std::vector<int>* m_frames = nullptr; // ハンドル配列（借りているだけ）
    float m_frameTime = 0.1f;                   // 1コマを表示する秒数
    float m_timer = 0.0f;                   // 今のコマの前フレームからの経過時間
    int   m_index = 0;                      // 今のコマ番号
    bool m_loop = true;        // ループさせるか
    bool m_finished = false;   // アニメーションが終わったか

public:
    // 再生開始
    void Play(const std::vector<int>* frames, float frameTime, bool loop = true);

    // 再生中か？
    bool IsPlaying() const { return (m_frames != nullptr) && !m_finished; }

    // アニメーションが終わったか？
    bool IsFinished() const { return m_finished; }

    // 時間を進める
    void Update(float elapsedTime);

    // 今のコマのハンドルを取得する（なければ -1）
    int GetCurrentHandle() const;
};