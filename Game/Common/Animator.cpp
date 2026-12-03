/*
 * @file   Animator.cpp
 * @brief  アニメーションの再生を管理するクラス
 * @author 鈴木蒼良
 * @date   2026年12月3日
 */

#include "pch.h"
#include "Animator.h"

void Animator::Play(const std::vector<int>* frames, float frameTime, bool loop)
{
    m_frames = frames;
    m_frameTime = frameTime;
    m_loop = loop;
    m_timer = 0.0f;
    m_index = 0;      // 必ず最初のコマから
    m_finished = false;
}

void Animator::Update(float elapsedTime)
{
    // 配列がない、または空なら何もしない
    if (m_frames == nullptr || m_frames->empty())
    {
        return;
    }

    m_timer += elapsedTime;

    // 時間がたまっていたら、次のコマへ
    while (m_timer >= m_frameTime)
    {
        m_timer -= m_frameTime;
        m_index++;

        // 最後まで行ったら最初に戻る（ループ）
        if (m_index >= static_cast<int>(m_frames->size()))
        {
            if (m_loop)
            {
                m_index = 0;
            }
            else
            {
                m_index = static_cast<int>(m_frames->size()) - 1; // 最後のコマで止める
                m_finished = true;
                break;
            }
        }
    }
}

int Animator::GetCurrentHandle() const
{
    if (m_frames == nullptr || m_frames->empty())
    {
        return (-1);
    }

    return (*m_frames)[m_index];
}