/*
    @file   TitleScene.cpp
    @brief  タイトルシーンクラス
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#include "pch.h"
#include "Fade.h"
#include "Game/Screen.h"
#include <algorithm>

namespace
{
    constexpr float FADE_TIME = 0.5f;
    constexpr float MAX_DELTA_TIME = 1.0f / 30.0f;  // 読み込み直後の飛びを防ぐ
}











/// <summary>
/// だんだん黒く
/// </summary>
void Fade::StartOut()
{
    m_darkness = 0.0f;
    m_isFadingOut = true;
}


/// <summary>
/// だんだん明るく
/// </summary>
void Fade::StartIn()
{
    m_darkness = 1.0f;
    m_isFadingOut = false;
}


/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void Fade::Update(float elapsedTime)
{
    const float delta = (std::min)(elapsedTime, MAX_DELTA_TIME) / FADE_TIME;
    m_darkness = std::clamp(
        m_darkness + (m_isFadingOut ? delta : -delta), 0.0f, 1.0f);
}


/// <summary>
/// 描画
/// </summary>
void Fade::Render() const
{
    if (m_darkness <= 0.0f) return;

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(255 * m_darkness));
    DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/// <summary>
/// フェード処理が進行中かどうかを返す
/// </summary>
/// <returns>
/// フェードアウト中は暗転度合いが 1.0 未満、フェードイン中は 0.0 超の場合に true
/// </returns>
bool Fade::IsFading() const
{
    return m_isFadingOut ? m_darkness < 1.0f : m_darkness > 0.0f;
}