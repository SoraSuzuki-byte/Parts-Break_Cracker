/**
 * @file   OctopusBoss.cpp
 *
 * @brief タコ型ボスのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月24日
 */

#include "pch.h"
#include "OctopusBoss.h"
#include "Tentacle.h"
#include "OctopusFace.h"
#include "Patterns/AttackPattern.h"

/// <summary>
/// コンストラクタ
/// </summary>
OctopusBoss::OctopusBoss(GameContext& gameContext)
	: Boss{ MAX_HP }
	, m_gameContext{ gameContext }
	, m_position{ FACE_HOME_X, FACE_HOME_Y }
{
	// 顔のインスタンスを作る
	m_face = std::make_unique<OctopusFace>(m_gameContext, Vector2D{ 1280.0f, 590.0f });

	// 左右（2方向）× 各4本分のメモリを事前確保し、m_tentacles と m_rootLocal の要素順を対応させる
	m_tentacles.reserve(TENTACLE_COUNT * 2);
	m_rootLocal.reserve(TENTACLE_COUNT * 2);


#pragma region 触手

	const PartImageSet tentacleImages// 触手部位で使う画像
	{
		sora::GraphicsID::TentacleNormal,
		sora::GraphicsID::TentacleDamaged,
		sora::GraphicsID::TentacleAttack,
		sora::AnimationID::TentacleBroken,
	};

	// 触手の本数と配置（付け根のYを等間隔にずらして重ならないようにする）
	constexpr float ROOT_X = 1280.0f;
	constexpr float ROOT_BOTTOM_Y = 700.0f;   // 一番下の触手のY（元の座標）
	constexpr float ROOT_INTERVAL_Y = 40.0f;   // 触手どうしの縦の間隔

	// メモリ上のキャパシティを予約
	m_tentacles.reserve(TENTACLE_COUNT);

	// 通常の触手（顔に付いた8本）が常時ゆらゆら揺れるためのパラメータ
	WaveParams wave;
	wave.bend = 0.02f;
	wave.amplitude = 0.18f;
	wave.speed = 1.2f;
	wave.phase = 0.26f;

	// 左右（2方向）× 各4本分の触手を生成する（side == 0: 左側、side == 1: 右側）
	for (int side = 0; side < 2; ++side)
	{
		// 左側は左向き（π rad）、右側は右向き（0 rad）に設定
		const float angle = (side == 0) ? DX_PI_F : 0.0f;

		for (int i = 0; i < TENTACLE_COUNT; ++i)
		{
			// 顔の中心（m_position）を基準とした付け根の相対位置を下から順に算出
			const Vector2D local{ 0.0f, (ROOT_BOTTOM_Y - FACE_HOME_Y) - ROOT_INTERVAL_Y * i };

			// 初期配置の付け根座標（基準位置 + 相対位置）で触手を生成
			auto tentacle = std::make_unique<Tentacle>(m_gameContext, m_position + local, TENTACLE_SEGMENT_COUNT, tentacleImages);

			// 触手に「壊れたら自分(this)に連絡してね」と登録する
			tentacle->SetObserver(this);

			// 付け根の向きを設定
			tentacle->SetRootAngle(angle);

			// 通常の触手はパターンに頼らず、常に揺れる設定を適用する
			tentacle->SetWaveShape(wave);

			// ApplyPosition() 時に同じインデックスで参照できるよう、相対位置と触手本体を同じ順で保持
			m_rootLocal.push_back(local);

			// すべての設定が終わった最後の1行で std::move を呼ぶのが鉄則
			m_tentacles.push_back(std::move(tentacle));
		}
	}

#pragma endregion

}





// unique_ptr<Tentacle> を正しく破棄するため .cpp 側に書く
OctopusBoss::~OctopusBoss() = default;





/// <summary>
/// 初期化
/// </summary>
void OctopusBoss::Initialize()
{
	m_position = Vector2D{ FACE_HOME_X, FACE_HOME_Y };
	ApplyPosition();

	// 壊れた節などを元の状態に戻す
	for (auto& tentacle : m_tentacles)
	{
		if (tentacle != nullptr) {
			tentacle->Restore();
		}
	}
	
for (auto& tentacle : m_groundTentacles)
	{
		if (tentacle != nullptr) { 
			tentacle->SetActive(false); 
		}
	}
}






/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">経過時間</param>
void OctopusBoss::Update(float elapsedTime)
{
	// 行動段階を更新
	UpdateStage(elapsedTime);

	// 攻撃中のボス移動を更新
	UpdateMovement(elapsedTime);
	
	// ボス基準位置を、顔と全触手の付け根の基準位置に反映する
	ApplyPosition();

	// 顔の更新
	m_face->Update(elapsedTime);


	// 触手を更新
	for (auto& tentacle : m_tentacles)
	{
		tentacle->Update(elapsedTime);
	}

	// 地面から出る触手の 更新
	for (auto& tentacle : m_groundTentacles) 
	{ 
		tentacle->Update(elapsedTime); 
	}
}






/// <summary>
/// 描画
/// </summary>
void OctopusBoss::Render() const
{
	// 触手の描画
	for (const auto& tentacle : m_tentacles)
	{
		tentacle->Render();
	}

	// 顔の描画
	m_face->Render();


	// 地面から出る触手の 描画
	for (auto& tentacle : m_groundTentacles)
	{
		tentacle->Render();
	}


	//if (m_stage == Stage::Chance)
	//{
	//	DrawString(580, 100, L"CHANCE!", GetColor(255, 255, 0));
	//}
}





/// <summary>
/// 触手および顔との当たり判定を行い、最大めり込み量から押し出しベクトルを計算する
/// </summary>
/// <param name="center">判定対象の円の中心座標</param>
/// <param name="radius">判定対象の円の半径</param>
/// <param name="pushOut">一番大きくめり込んだ部位・顔からの押し出しベクトル（出力）</param>
/// <param name="dealsDamage">接触ダメージが発生する部位に触れた場合 true、それ以外は false（出力）</param>
/// <returns>触手または顔のいずれかと衝突していれば true、していなければ false</returns>
bool OctopusBoss::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const
{
	bool isHit = false;
	Vector2D maxPushOut{ 0.0f, 0.0f };
	float maxLenSq = 0.0f;

	// 最初は「ダメージなし」にしておき、危険な触手に触れたときだけ true にする
	dealsDamage = false;

	// 触手との判定
	for (const auto& tentacle : m_tentacles)
	{
		Vector2D tempPushOut{ 0.0f, 0.0f };

		// 触手ごとの結果を一時変数で受ける（直接渡すと、前の触手の true が上書きされるため）
		bool tempDealsDamage{ false };

		if (tentacle->IsCollidingWithCircle(center, radius, tempPushOut, tempDealsDamage))
		{
			isHit = true;

			// 1本でも攻撃中の触手に触れていたら true にする（false は代入しない）
			if (tempDealsDamage)
			{
				dealsDamage = true;
			}

			// 一番大きくめり込んだ押し出し量を採用する
			const float lenSq = tempPushOut.x * tempPushOut.x + tempPushOut.y * tempPushOut.y;
			if (lenSq > maxLenSq)
			{
				maxLenSq = lenSq;
				maxPushOut = tempPushOut;
			}
		}
	}

	// 顔との判定（ダメージは与えないので dealsDamage は触らない）
	Vector2D facePush{ 0.0f, 0.0f };
	if (m_face->IsCollidingWithCircle(center, radius, facePush))
	{
		isHit = true;
		const float lenSq = facePush.x * facePush.x + facePush.y * facePush.y;
		if (lenSq > maxLenSq)
		{
			maxLenSq = lenSq;
			maxPushOut = facePush;
		}
	}

	if (isHit) {
		pushOut = maxPushOut;
	}
	return isHit;
}




/// <summary>
/// いま、触れたらダメージを与える状態か
/// </summary>
/// <returns>触れたらダメージを与える状態か</returns>
bool OctopusBoss::IsAttacking() const
{
	return m_stage == Stage::Attack;
}




/// <summary>
/// プレイヤーの攻撃を受ける（当たった部位の個数を返す）
/// </summary>
/// <param name="center">円の中心</param>
/// <param name="radius">円の半径</param>
/// <param name="damage">ダメージ量</param>
/// <returns></returns>
int OctopusBoss::TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId)
{
	int totalHitCount = 0;
	for (auto& tentacle : m_tentacles)
	{
		totalHitCount += tentacle->TakeDamageByCircle(center, radius, damage, attackId);
	}
	for (auto& tentacle : m_groundTentacles)
	{
		totalHitCount += tentacle->TakeDamageByCircle(center, radius, damage, attackId);
	}

	// 顔への攻撃（当たったらボスHPを減らし、ヒット数にも加える）
	if (m_face->TakeDamageByCircle(center, radius, attackId))
	{
		ReduceHp(FACE_DAMAGE);
		totalHitCount++;
	}
	return totalHitCount;
}





/// <summary>
/// 部位が1つ壊れたときに呼ばれる
/// </summary>
void OctopusBoss::OnSegmentBroken()
{
	// 触手の部位が1つ壊れるたびにボスのHPを減らす
	ReduceHp(DAMAGE_PER_SEGMENT);
}





/// <summary>
/// 攻撃状態中のボス移動を更新する
/// </summary>
/// <param name="elapsedTime">経過時間</param>
void OctopusBoss::UpdateMovement(float elapsedTime)
{
	// 攻撃状態のときだけ移動する
	if (!IsAttacking()) {
		return;
	}

	const Vector2D targetPos = GetTargetPosition();
	const float dx = targetPos.x - m_position.x;
	const float dy = targetPos.y - m_position.y;
	const float dist = std::sqrt(dx * dx + dy * dy);// ボスから、プレイヤーまでの距離

	// 距離が近すぎる場合は移動しない
	if (dist <= STOP_DISTANCE) return;

	// 今のフレームの最大移動量と、停止距離手前までの残り距離のうち 小さい方を採用する	
	const float step = std::min((MOVE_SPEED * elapsedTime), (dist - STOP_DISTANCE));

	// ターゲット方向へ移動する
	m_position.x += (dx / dist) * step;
	m_position.y += (dy / dist) * step;

	// ボス基準位置を、想定範囲外に出ないように制限する
	m_position.x = std::clamp(m_position.x, MIN_X, MAX_X);
	m_position.y = std::clamp(m_position.y, MIN_Y, MAX_Y);
}





/// <summary>
/// ボス基準位置を顔および全触手の付け根基準位置に反映する
/// </summary>
void OctopusBoss::ApplyPosition()
{
	// 顔の位置を、ボス全体の基準座標に合わせる
	m_face->SetHomeCenter(m_position);

	// 各触手の付け根基準位置に、あらかじめ保持しておいた相対位置を加算して反映
	for (size_t i = 0; i < m_tentacles.size(); ++i)
	{
		m_tentacles[i]->SetHomeRoot(m_position + m_rootLocal[i]);
	}
}





/// <summary>
/// 行動段階（登場→攻撃→チャンス→退場）のタイマー更新と切り替え
/// </summary>
/// <param name="elapsedTime">経過時間</param>
void OctopusBoss::UpdateStage(float elapsedTime)
{
	m_stageTimer -= elapsedTime;

	switch (m_stage)
	{
		case Stage::Enter:
		{
			if (m_stageTimer > 0.0f) break;

			m_stage = Stage::Attack;
			m_stageTimer = ATTACK_TIME;
			SetAllAttacking(true);

			if (m_pattern != nullptr)
			{
				m_pattern->Start(m_groundTentacles, GetTargetPosition());
			}
			break;
		}
		case Stage::Attack:
		{
			if (m_pattern != nullptr)
			{
				m_pattern->Update(elapsedTime, m_groundTentacles, GetTargetPosition());
			}

			// 時間が来て、かつパターンがあれば終了しているとき
			const bool patternDone = (m_pattern == nullptr) || m_pattern->IsFinished();
			if (m_stageTimer > 0.0f || !patternDone) break;

			if (m_pattern != nullptr) { m_pattern->End(m_groundTentacles); }
			SetAllAttacking(false);

			m_stage = Stage::Chance;
			m_stageTimer = CHANCE_TIME;
			break;
		}
		case Stage::Chance:
		{
			if (m_stageTimer > 0.0f) break;

			m_stage = Stage::Retreat;
			m_stageTimer = RETREAT_TIME;
			break;
		}
		case Stage::Retreat:
		{
			if (m_stageTimer > 0.0f) break;

			m_stage = Stage::Enter;
			m_stageTimer = ENTER_TIME;
			break;
		}
	}
}





/// <summary>
/// すべての通常触手の攻撃状態を一括で切り替える
/// </summary>
/// <param name="isAttacking">攻撃状態にする場合は true、解除する場合は false</param>
void OctopusBoss::SetAllAttacking(bool isAttacking)
{
	// 顔に付いた通常触手（m_tentacles）にのみ攻撃状態を反映する
	for (auto& tentacle : m_tentacles)
	{
		if (tentacle != nullptr)
		{
			tentacle->SetAttacking(isAttacking);
		}
	}
}