/**
 * @file   TitleSlime.cpp
 *
 * @brief  タイトル画面で左右に動かせるスライム
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

// ヘッダファイルの読み込み ===================================================
#include "pch.h"
#include "TitleSlime.h"
#include <algorithm>

#include "Game/Common/GameContext.h"
#include "Game/Player/PlayerConstants.h"



/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
/// <param name="area">配置と移動範囲</param>
TitleSlime::TitleSlime(GameContext& gameContext, const Area& area)
	: m_gameContext{ gameContext }
	, m_area{ area }
{
}



/// <summary>
/// 初期化
/// </summary>
void TitleSlime::Initialize()
{
	m_x = 1000;
	m_isFacingRight = true;
	m_state = State::Idle;

	PlayCurrentAnimation();
}



/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間（秒）</param>
/// <param name="keyCondition">現在のキー情報（押している間）</param>
void TitleSlime::Update(float elapsedTime, int keyCondition)
{
	const int direction = GetMoveDirection(keyCondition);

	if (direction != 0)
	{
		m_isFacingRight = (direction > 0);
		m_x += direction * PlayerConstants::MOVE_SPEED * elapsedTime;
		m_x = std::clamp(m_x, m_area.minX, m_area.maxX);
	}

	ChangeState(direction == 0 ? State::Idle : State::Run);

	m_animator.Update(elapsedTime);
}



/// <summary>
/// 描画
/// </summary>
void TitleSlime::Render() const
{
	const int handle = m_animator.GetCurrentHandle();
	if (handle == -1) return;

	const int x = static_cast<int>(m_x);
	const int y = static_cast<int>(m_area.footY - PlayerConstants::SPRITE_HEIGHT / 2);

	// 元の画像が右向きである前提で、左を向くときは反転する
	const int isFlipped = m_isFacingRight ? FALSE : TRUE;

	DrawRotaGraph(x, y, 1.0, 0.0, handle, TRUE, isFlipped);
}



/// <summary>
/// 左右入力を取得する
/// </summary>
/// <param name="keyCondition">現在のキー情報</param>
/// <returns>左:-1, なし:0, 右:1（同時押しは0）</returns>
int TitleSlime::GetMoveDirection(int keyCondition)
{
	int direction = 0;

	if (keyCondition & PAD_INPUT_RIGHT) { direction += 1; }
	if (keyCondition & PAD_INPUT_LEFT) { direction -= 1; }

	return direction;
}



/// <summary>
/// 状態の変更
/// </summary>
/// <param name="nextState">次の状態</param>
void TitleSlime::ChangeState(State nextState)
{
	// 同じ状態で再生し直すと、アニメーションが先頭から進まなくなる
	if (m_state == nextState) return;

	m_state = nextState;
	PlayCurrentAnimation();
}



/// <summary>
/// 現在の状態のアニメーションを再生する
/// </summary>
void TitleSlime::PlayCurrentAnimation()
{
	// TODO: IdleState / RunState の GetAnimationID() が返すIDに合わせる
	const sora::AnimationID animationId = (m_state == State::Run)
		? sora::AnimationID::SlimeRun
		: sora::AnimationID::SlimeIdle;

	m_animator.Play(
		&m_gameContext.m_resourceManager.GetAnimationHandles(animationId),
		FRAME_DURATION);
}
