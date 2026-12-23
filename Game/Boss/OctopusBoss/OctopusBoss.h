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
#include "Game/Screen.h"
#include <vector>
#include <memory>
#include <random>
class Tentacle;
class OctopusFace;
class AttackPattern;
struct AttackContext;
struct GameContext;

class OctopusBoss : public Boss, public ITentacleObserver
{
private:
	// 参照
	GameContext& m_gameContext;


	// ボス全体の基準位置（顔の中心）
	Vector2D m_position;
	// 各触手の付け根の相対位置（m_tentacles と同じ順）
	std::vector<Vector2D> m_rootLocal;
	bool  m_isFacingRight{ false };       // 今向いている向き
	float m_turnTimer{ 0.0f };            // 逆側にプレイヤーがいる時間
	static constexpr float TURN_DELAY = 2.0f;        // 振り向くまでの待ち時間
	static constexpr float TURN_DEAD_ZONE = 20.0f;   // この幅以内なら左右を判定しない
	static constexpr float INITIAL_FACE_X = Screen::CENTER_X; // 初期位置X
	static constexpr float INITIAL_FACE_Y = -300.0f;          // 初期位置Y 
	static constexpr float MOVE_SPEED = 220.0f;      // 攻撃時の移動速度
	static constexpr float RETREAT_SPEED = 40.0f;    // 攻撃していないときに 離れる速さ
	static constexpr float STOP_DISTANCE = 1.0f;     // この距離よりは近づかない
	// ボス基準位置のX座標の可動範囲（左端の踏み込み限界〜右端の基準限界）
	static constexpr float MIN_X = 400.0f, MAX_X = 1200.0f;
	// ボス基準位置のY座標の可動範囲（上端限界〜下端限界）
	static constexpr float MIN_Y = -300.0f, MAX_Y = 650.0f;
	// 触手ごとにずらす波の動きの 秒数
	static constexpr float WAVE_TIME_OFFSET_STEP = 1.3f;


	// 通常触手の本数
	static constexpr int TENTACLE_COUNT = 3;
	// 通常触手1つあたりの部位の数
	static constexpr int TENTACLE_SEGMENT_COUNT = 18;


	// 叩きつけ触手1つあたりの部位の数
	static constexpr int SLAM_SEGMENT_COUNT = 35;
	// 叩きつけ触手の根元
	static constexpr Vector2D SLAM_ROOT_POS = {0,720};// 仮出力のための位置


	// 突き触手1つあたりの部位の数
	static constexpr int THRUST_SEGMENT_COUNT = 30;



	// 最大HP
	static constexpr int MAX_HP = 1000;
	// 1部位壊れるごとに減るHP量
	static constexpr int DAMAGE_PER_SEGMENT = 5;



	// 攻撃の時間
	static constexpr float ATTACK_TIME = 3.0f;          // 攻撃フェーズ
	static constexpr float INTERVAL_TIME = 4.0f;        // インターバル
	static constexpr float INITIAL_ATTACK_TIMEINTERVAL = 1.0f;// 初めのインターバル

	// ビームのチャージの時間
	static constexpr float CHARGE_TIME = 6.0f;
	// ビームを撃つ時間（秒）
	static constexpr float FIRE_TIME = 1.0f;
	// ビームの長さと太さ
	static constexpr float BEAM_LENGTH = 1600.0f;
	static constexpr float BEAM_WIDTH = 40.0f;
	// ビームの向き（単位ベクトル。発射時に固定する）
	Vector2D m_beamDirection{ -1.0f, 0.0f };
	// チャージのエフェクト
	Animator m_chargeEffectAnimator;
	// チャージエフェクトの縮小率
	static constexpr float CHARGE_EFFECT_SCALE = 0.5f;

	// このHP以下になると、攻撃フェーズに追加アクションを行う（最大HPの3分の2）
	static constexpr int EXTRA_ACTION_HP = MAX_HP * 2 / 3;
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
	float m_attackPhaseTimer{ INITIAL_ATTACK_TIMEINTERVAL };



	// 顔のインスタンス
	std::unique_ptr<OctopusFace> m_face;

	// 通常触手のリスト
	std::vector<std::unique_ptr<Tentacle>> m_tentacles;

	// 叩きつけ触手
	std::unique_ptr<Tentacle> m_slamTentacle;
	// 突き触手
	std::unique_ptr<Tentacle> m_thrustTentacle;

	// 追加アクションの候補（ビーム、地面触手など）
	std::vector<std::unique_ptr<AttackPattern>> m_extraPatterns;
	// 今回の攻撃フェーズで実行中のアクション（なければ nullptr）。所有はしない
	AttackPattern* m_currentPattern{ nullptr };
	// 次に使う候補の番号（順番に使う）
	size_t m_nextPatternIndex{ 0 };



	// ランダムのための
	std::mt19937 m_random{ std::random_device{}() };

	std::vector<std::unique_ptr<AttackPattern>> m_phase1Patterns; // フェーズ1で使う攻撃パターンの候補リスト（叩きつけ・突きなど）をまとめて保持
	AttackPattern* m_currentPhase1Pattern{ nullptr };             // 現在の攻撃パターン
	float m_phase1Wait{ 0.0f };                                   // 次の技までの待ち時間
	static constexpr float PHASE1_INTERVAL = 3.0f;                // フェーズ１のインターバル時間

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

#pragma endregion





#pragma region 内部実装
private:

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
	/// フェーズ２か？
	/// </summary>
	/// <returns>フェーズ２か</returns>
	bool IsPhase2() const {
		return GetHp() <= EXTRA_ACTION_HP;
	}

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

