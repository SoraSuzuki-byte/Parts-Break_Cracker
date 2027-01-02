/**
 * @file   TitleSlime.h
 *
 * @brief  タイトル画面で左右に動かせるスライム
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */
#pragma once

#include "Game/Common/Animator.h"   // TODO: 実際の Animator のヘッダに合わせる

struct GameContext;                 // GameContext が class の場合は class に変更する

/// <summary>
/// タイトル画面用のスライム
/// 左右キーを押している間だけ、指定された範囲内を移動する
/// </summary>
class TitleSlime
{
public:
	/// <summary>
	/// 配置と移動範囲（X は画像の中心、Y は足元）
	/// </summary>
	struct Area
	{
		float minX;		// 移動できる左端
		float maxX;		// 移動できる右端
		float footY;	// 足元の高さ
	};

	TitleSlime(GameContext& gameContext, const Area& area);

	// 範囲の中央に、待機状態で配置する
	void Initialize();

	void Update(float elapsedTime, int keyCondition);

	void Render() const;

private:
	enum class State
	{
		Idle,
		Run,
	};

	// 左右入力（左:-1, なし:0, 右:1）
	static int GetMoveDirection(int keyCondition);

	// 状態が変わったときだけアニメーションを切り替える
	void ChangeState(State nextState);

	// 現在の状態に対応するアニメーションを先頭から再生する
	void PlayCurrentAnimation();

	static constexpr float FRAME_DURATION = 0.1f;	// 1コマの表示時間（秒）

	GameContext& m_gameContext;
	const Area m_area;

	Animator m_animator;
	State m_state = State::Idle;
	float m_x = 0.0f;
	bool m_isFacingRight = true;
};
