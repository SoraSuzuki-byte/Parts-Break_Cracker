/**
 * @file   BeamBall.cpp
 *
 * @brief  ビームボールに関するソースファイル
 */
#include "pch.h"
#include "BeamBall.h"

#include "Game/Screen.h"
#include "Game/Common/ResourceManager.h"


namespace
{
	constexpr float SPEED = 900.0f; ///< 移動速度（ピクセル/秒）
	constexpr float RADIUS = 24.0f;  ///< 半径


	constexpr float LAUNCH_FRAME_TIME = 0.04f;
	constexpr float LOOP_FRAME_TIME = 0.05f;
	constexpr float HIT_FRAME_TIME = 0.04f;

	// 素材内の「光の玉の中心」。ここを弾の座標に合わせる
	constexpr float SHOT_CENTER_X = 362.0f;
	constexpr float SHOT_CENTER_Y = 128.0f;
	constexpr float SHOT_HEAD_SIZE = 175.0f; // 素材内の玉の直径
	constexpr double HIT_SCALE = 0.5;
}

/// <summary>
/// ビームボールで使用する各種アニメーションのハンドル配列を設定する
/// </summary>
/// <param name="launchFrames">発射直後に1回再生するアニメーションのフレーム配列</param>
/// <param name="loopFrames">飛行中にループ再生するアニメーションのフレーム配列</param>
/// <param name="hitFrames">命中時に1回再生するアニメーションのフレーム配列</param>
void BeamBall::SetAnimations(const std::vector<int>& launchFrames,
	const std::vector<int>& loopFrames,
	const std::vector<int>& hitFrames)
{
	m_launchFrames = &launchFrames;
	m_loopFrames = &loopFrames;
	m_hitFrames = &hitFrames;
}


/// <summary>
/// 発射する
/// </summary>
void BeamBall::Fire(const Vector2D& position, bool facingRight, int attackId)
{
	m_position = position;
	m_velocityX = facingRight ? SPEED : -SPEED;
	m_isActive = true;
	m_attackId = attackId;

	m_isLaunching = true;
	m_shotAnimator.Play(m_launchFrames, LAUNCH_FRAME_TIME, false);

	if (m_resourceManager != nullptr) {
		m_resourceManager->PlaySe(sora::SeID::BeamBallFlying, DX_PLAYTYPE_LOOP);
	}
}

/// <summary>
/// 命中した時の処理
/// </summary>
void BeamBall::OnHit()
{
	if (!m_isActive) return;

	m_hitPosition = m_position;
	m_hitAnimator.Play(m_hitFrames, HIT_FRAME_TIME, false);
	Deactivate();

	if (m_resourceManager != nullptr) {
		m_resourceManager->PlaySe(sora::SeID::BeamBallHit, DX_PLAYTYPE_BACK);
	}
}

/// <summary>
/// 移動し、画面外に出たら消す
/// </summary>
void BeamBall::Update(float elapsedTime)
{
	// 命中エフェクトは、弾が消えた後も再生する
	m_hitAnimator.Update(elapsedTime);

	if (!m_isActive) return;

	m_shotAnimator.Update(elapsedTime);

	// 発射の演出が終わったら、飛行のループに切り替える
	if (m_isLaunching && m_shotAnimator.IsFinished())
	{
		m_isLaunching = false;
		m_shotAnimator.Play(m_loopFrames, LOOP_FRAME_TIME);
	}

	m_position.x += m_velocityX * elapsedTime;

	const bool isOutOfScreen =
		m_position.x < -RADIUS ||
		m_position.x > static_cast<float>(Screen::WIDTH) + RADIUS;

	if (isOutOfScreen)
	{
		Deactivate();
	}
}


/// <summary>
/// 描画（テクスチャ実装までの仮表示）
/// </summary>
void BeamBall::Render() const
{
	const int shotHandle = m_shotAnimator.GetCurrentHandle();
	if (m_isActive && shotHandle != -1)
	{
		// 素材は右向き。左へ飛ぶときは180度回転する
		const double angle = (m_velocityX < 0.0f) ? DX_PI : 0.0;
		const double scale = RADIUS * 2.0f / SHOT_HEAD_SIZE;

		DrawRotaGraph2F(m_position.x, m_position.y,
			SHOT_CENTER_X, SHOT_CENTER_Y,
			scale, angle, shotHandle, TRUE);
	}

	const int hitHandle = m_hitAnimator.GetCurrentHandle();
	if (m_hitAnimator.IsPlaying() && hitHandle != -1)
	{
		DrawRotaGraph(static_cast<int>(m_hitPosition.x), static_cast<int>(m_hitPosition.y),
			HIT_SCALE, 0.0, hitHandle, TRUE);
	}

	// 【デバッグ用】弾がアクティブなら赤い丸を描く
	//if (m_isActive)
	//{
	//	DrawCircle(static_cast<int>(m_position.x), static_cast<int>(m_position.y), static_cast<int>(RADIUS), GetColor(255, 0, 0), TRUE);
	//}
}

/// <summary>
/// 消す（敵に当たったとき、初期化のとき）
/// </summary>
void BeamBall::Deactivate()
{
	m_isActive = false;

	if (m_resourceManager != nullptr) {
		m_resourceManager->StopSe(sora::SeID::BeamBallFlying);
	}
}

/// <summary>
/// 半径を取得
/// </summary>
/// <returns>ビームボールの半径</returns>
float BeamBall::GetRadius() const
{
	return RADIUS; 
}
