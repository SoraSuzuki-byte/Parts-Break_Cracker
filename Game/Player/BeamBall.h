/**
 * @file   BeamBall.h
 *
 * @brief  ビームボールに関するヘッダファイル
 */
#pragma once
#include <vector>
#include "Library/GameMath.h"
#include "Game/Common/Animator.h"
class ResourceManager;

class BeamBall
{
private:
	Vector2D m_position{};
	float    m_velocityX{};
	bool     m_isActive{};
	int  m_attackId{};

	const std::vector<int>* m_launchFrames = nullptr;
	const std::vector<int>* m_loopFrames = nullptr;
	const std::vector<int>* m_hitFrames = nullptr;
	Animator m_shotAnimator;            // 発射 → 飛行
	Animator m_hitAnimator;             // 命中
	Vector2D m_hitPosition{ 0.0f, 0.0f };
	bool m_isLaunching = false;         // 発射の演出中か

	// リソースマネージャーのポインタを入れる変数
	const ResourceManager* m_resourceManager = nullptr;

public:
	/// <summary>
	/// ビームボールで使用する各種アニメーションのハンドル配列を設定する
	/// </summary>
	/// <param name="launchFrames">発射直後に1回再生するアニメーションのフレーム配列</param>
	/// <param name="loopFrames">飛行中にループ再生するアニメーションのフレーム配列</param>
	/// <param name="hitFrames">命中時に1回再生するアニメーションのフレーム配列</param>
	void SetAnimations(const std::vector<int>& launchFrames,
		const std::vector<int>& loopFrames,
		const std::vector<int>& hitFrames);

	/// <summary>
	/// 攻撃IDをゲット
	/// </summary>
	/// <returns>攻撃ID</returns>
	int  GetAttackId() const { return m_attackId; }

	/// <summary>
	/// 命中した時の処理
	/// </summary>
	void OnHit();

	/// <summary>発射する</summary>
	/// <param name="position">発射位置</param>
	/// <param name="facingRight">右向きに飛ばすか</param>
	void Fire(const Vector2D& position, bool facingRight, int attackId);

	void Update(float elapsedTime);
	void Render() const;

	// 消す（敵に当たったとき、初期化のとき）
	void Deactivate();

	// 当たり判定で使う情報
	bool     IsActive() const    { return m_isActive; }
	Vector2D GetPosition() const { return m_position; }
	float    GetRadius() const;




	// リソースマネージャーのポインタをセット
	void SetResourceManager(const ResourceManager* resourceManager) { m_resourceManager = resourceManager; }
};
