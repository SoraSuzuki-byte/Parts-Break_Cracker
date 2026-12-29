/**
 * @file   OctopusBoss.h
 *
 * @brief タコ型ボスのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月24日
 */

#pragma once
#include "Game/Boss/Boss.h"
#include "ITentacleObserver.h"

#include "Game/Common/Animator.h"
#include <vector>
#include <memory>
#include <random>
class Tentacle;
class OctopusFace;
class AttackPattern;
struct AttackContext;
struct GameContext;

// HP変動で変わる フェーズたち
enum class BossPhase
{
	Phase1, // HP > 2/3
	Phase2, // HP 2/3超〜1/3超
	Phase3, // HP <= 1/3
};


class OctopusBoss : public Boss, public ITentacleObserver
{
private:
	// 参照
	GameContext& m_gameContext;

	// 向きを変える時の、フェードの残り時間
	float m_turnFadeTimer = 0.0f; 
	bool  m_isFacingRight{ false }; // 今向いている向き
	float m_turnTimer{};            // 逆側にプレイヤーがいる時間

	// ボス全体の基準位置（顔の中心）
	Vector2D m_position;
	// 各触手の付け根の相対位置（m_tentacles と同じ順）
	std::vector<Vector2D> m_rootLocal;

	// ビームの向き（単位ベクトル。発射時に固定する）
	Vector2D m_beamDirection{ -1.0f, 0.0f };
	// チャージのエフェクト
	Animator m_chargeEffectAnimator;
	// チャージのキャンセルエフェクト演出の残り時間
	float m_cancelEffectTimer{};
	// ビームのエフェクト
	Animator m_beamAnimator; 

	// 攻撃フェーズ
	enum class AttackPhase
	{
		Attack,   // 技の実行中
		Charge,   // ビームのチャージ中
		Fire,     // ビームの発射
		Interval, // 待機中
	};
	// 現在の行動段階
	AttackPhase m_attackPhase{ AttackPhase::Interval };
	// 現在の段階の残り時間（秒）
	float m_attackPhaseTimer{};


	// 顔のインスタンス
	std::unique_ptr<OctopusFace> m_face;

	// 通常触手のリスト
	std::vector<std::unique_ptr<Tentacle>> m_tentacles;
	// 叩きつけ触手
	std::unique_ptr<Tentacle> m_slamTentacle;
	// 突き触手
	std::unique_ptr<Tentacle> m_thrustTentacle;

	// ランダムのための
	std::mt19937 m_random{ std::random_device{}() };

	std::vector<std::unique_ptr<AttackPattern>> m_tentaclePatterns; // 攻撃パターンの候補リスト（叩きつけ・突きなど）をまとめて保持
	AttackPattern* m_currentTentaclePattern{ nullptr };             // 現在の攻撃パターン
	float m_phase1Wait{ 0.0f };                                   // 次の技までの待ち時間

public:
#pragma region コンストラクタ・デストラクタ・コピーとムーブの禁止
	// コンストラクタ / デストラクタ
	OctopusBoss(GameContext& gameContext);
	~OctopusBoss() override;
	// 触手（Tentacle）が OctopusBoss の this を覚えるので、コピーおよびムーブを禁止する
	OctopusBoss(const OctopusBoss&) = delete;
	OctopusBoss& operator=(const OctopusBoss&) = delete;
	OctopusBoss(OctopusBoss&&) = delete;
	OctopusBoss& operator=(OctopusBoss&&) = delete;
#pragma endregion


#pragma region Boss からのオーバーライド

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() const override;
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const override;
	bool IsAttacking() const override;
	int TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId) override;

	// ITentacleObserver からのオーバーライド（
	// 部位が1つ壊れたときに呼ばれる）
	void OnSegmentBroken() override;

	// HPが減ったときの処理
	void OnHpReduced() override;

#pragma endregion





#pragma region 内部実装
private:
	/// <summary>
	/// 向きを変える時の、フェードを更新
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdateTurnFade(float elapsedTime);

	/// <summary>
	/// 透明度を取得（向きを変える時、フェードするため）
	/// </summary>
	/// <returns>現在の体の透明度</returns>
	int GetBodyAlpha() const;

	/// <summary>
	/// フェーズ1の触手パターンを更新する
	/// </summary>
	/// <param name="context">パターンに渡すコンテキスト</param>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdateTentaclePattern(AttackContext& context, float elapsedTime);

	/// <summary>
	/// ビームの描画
	/// </summary>
	void RenderBeam() const;

	/// <summary>
	/// チャージを中断して、ひるみ演出を始める
	/// </summary>
	void CancelCharge();

	/// <summary>
	/// チャージのキャンセル演出の描画
	/// </summary>
	void RenderChargeCancelEffect() const;

	/// <summary>
	/// チャージ演出をおでこの位置に描画する
	/// </summary>
	void RenderChargeEffect() const;

	/// <summary>
	/// 円がビームに当たっているか
	/// </summary>
	/// <param name="center">円の中心</param>
	/// <param name="radius">円の半径</param>
	/// <returns>当たっていれば true</returns>
	bool IsCollidingWithBeam(const Vector2D& center, float radius) const;

	/// <summary>
	/// ビーム発射時の初期化関数
	/// </summary>
	void BeginFire();

	/// <summary>
	/// ビームチャージを始める時の初期化関数
	/// </summary>
	void BeginCharge();

	/// <summary>
	/// 攻撃が終わったあとのインターバル状態に入るときの初期化関数
	/// </summary>
	void BeginInterval();

	/// <summary>
	/// 今のフェーズで、当たり判定の対象になる触手を返す
	/// </summary>
	std::vector<Tentacle*> GetBodyTentacles() const;

	/// <summary>
	/// フェーズ１の更新
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdatePhase1(float elapsedTime);

	/// <summary>
	/// 攻撃パターンをランダムで、決めて開始する
	/// </summary>
	void StartRandomPattern(AttackContext& context);

	/// <summary>
	/// 今のフェーズを取得
	/// </summary>
	/// <returns>今のフェーズ</returns>
	BossPhase GetPhase() const;


	/// <summary>
	/// 行動フェーズのタイマー更新と切り替え
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdateAttackPhase(float elapsedTime);

	/// <summary>
	/// 攻撃フェーズを始める
	/// </summary>
	void BeginAttack();

	/// <summary>
	/// 攻撃フェーズを終えて、Interval に入る
	/// </summary>
	void EndAttack();

	/// <summary>
	/// すべての通常触手の攻撃状態を一括で切り替える
	/// </summary>
	/// <param name="isAttacking">攻撃状態にする場合は true、解除する場合は false</param>
	void SetAllAttacking(bool isAttacking);

	/// <summary>
	/// 現在の向きを顔と触手に反映する
	/// </summary>
	void ApplyFacing();

	/// <summary>
	/// ボス基準位置を顔および全触手の付け根基準位置に反映する
	/// </summary>
	void ApplyPosition();

	/// <summary>
	/// プレイヤーのいる側へ向くまでの待ち時間管理と向き更新
	/// </summary>
	/// <param name="elapsedTime"></param>
	void UpdateFacing(float elapsedTime);

	/// <summary>
	/// 攻撃状態中の移動
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdateMovement(float elapsedTime);

	/// <summary>
	/// 攻撃状態じゃない時の移動
	/// </summary>
	void MoveAwayFromPlayer(float elapsedTime);

#pragma endregion
};

