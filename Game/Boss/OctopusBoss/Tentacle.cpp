/*
	@file   Tentacle.cpp
	@brief  触手クラスのソースファイル
	@author 鈴木蒼良
	@date   2026年11月4日
*/
#include "pch.h"
#include "Tentacle.h"
#include "ITentacleObserver.h"
#include "Game/Common/GameContext.h" 

#include <cmath>
#include <algorithm>

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="root">付け根の位置</param> 
Tentacle::Tentacle(GameContext& gameContext, const Vector2D& root, int segmentCount)
	: m_gameContext{ gameContext }
	, m_homeRoot{ root }
	, m_root{ root }
	, m_segmentCount{ std::max(0, segmentCount) }
{
	// 先に確保（途中で vector が再確保されてしまわないように）
	m_parts.reserve(m_segmentCount);


	// リソースマネージャー
	auto& rm = m_gameContext.m_resourceManager;

	for (int i = 0; i < m_segmentCount; i++)
	{
		// 付け根から右へ、一定の間隔で並べる
		Vector2D pos = m_root;
		pos.x += SEGMENT_LENGTH * i;
		// 根元から先端に向けて、だんだん細くする
		const float radius = BASE_RADIUS * (1.0f - 0.5f * static_cast<float>(i) / m_segmentCount);

		// その場で部位を作る（BossPartはコピーできないため、emplace_back）
		m_parts.emplace_back(std::make_unique<BossPart>(pos, radius, PART_MAX_HP));
		m_parts.back()->SetObserver(this, i); // 「壊れた」の通知先は、この触手。と登録

		m_parts.back()->SetImage(PartImage::OctopusNormal, rm.GetGraphicsHandle(sora::GraphicsID::TentacleNormal));
		m_parts.back()->SetImage(PartImage::OctopusDamaged, rm.GetGraphicsHandle(sora::GraphicsID::TentacleDamaged));
		m_parts.back()->SetBreakFrames(&rm.GetAnimationHandles(sora::AnimationID::TentacleBroken));
		m_parts.back()->SetImage(PartImage::OctopusAttack, rm.GetGraphicsHandle(sora::GraphicsID::TentacleAttack));
		m_parts.back()->Initialize(); // HPは入っているので、状態（Normal）に入れる	
	}
}





/// <summary>
/// デストラクタ
/// </summary>
Tentacle::~Tentacle()
{
}






/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間（秒）</param>
void Tentacle::Update(float elapsedTime)
{
	if (!m_isActive) return;

	// 経過時間を蓄積
	m_time += elapsedTime;

	// 座標の初期値は付け根
	Vector2D currentPos = m_root;

	// 向きの角度は初期値
	float currentAngle = m_rootAngle;


	// 部位ごとに計算し 位置とアニメを更新
	for (int i = 0; i < m_segmentCount; i++)
	{
		// いまの位置を、この部位に入れる
		m_parts[i]->SetPosition(currentPos);// 最初にこの行を実行することで、0番目の部位（i = 0）の座標が確実に付け根の位置（m_root）に固定されます。

		// 攻撃中フラグを渡して更新する
		m_parts[i]->SetAttacking(m_isAttacking);
		// 破壊エフェクトなどのアニメを進める
		m_parts[i]->Update(elapsedTime);

		// 角度を曲げる(部位ごとに波をずらすので、波が付け根から先端へ伝わる)
		currentAngle += BEND + AMPLITUDE * std::sin(m_time * SPEED - i * PHASE);

		// 現在の部位から見た『次の部位が伸びている方向（進行方向）』に、1部位ぶん進む
		currentPos.x += std::cos(currentAngle) * SEGMENT_LENGTH * m_lengthScale;
		currentPos.y += std::sin(currentAngle) * SEGMENT_LENGTH * m_lengthScale;
	}



	// 崩壊を始める
	UpdateCollapse(elapsedTime);
}





/// <summary>
/// 描画
/// </summary>
void Tentacle::Render() const
{
	if (!m_isActive) return;



	// 先端から描くと、根元の円が手前に重なる
	for (int i = m_segmentCount - 1; i >= 0; i--)
	{
		m_parts[i]->Render(m_gameContext);
	}


	// デバッグ描画
	if (m_gameContext.m_isDebugDraw)
	{
		// 攻撃中は、壊れていない部位に赤い輪郭を付ける
		if (m_isAttacking)
		{
			for (const auto& part : m_parts)
			{
				if (part->IsBroken()) continue;

				const Vector2D c = part->GetCenter();

				DrawCircle(static_cast<int>(c.x),
					static_cast<int>(c.y),
					static_cast<int>(part->GetRadius()) + 2,
					GetColor(255, 60, 60),
					FALSE,
					3);   // 線の太さ
			}
		}
	}
}





/// <summary>
/// プレイヤーの攻撃を受ける（当たった部位の個数を返す）
/// </summary>
/// <param name="center">円の中心</param>
/// <param name="radius">円の半径</param>
/// <param name="damage">ダメージ量</param>
/// <returns></returns>
int Tentacle::TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId)
{
	if (!m_isActive) return 0;

	int hitCount = 0;
	for (int i = 0; i < m_segmentCount; i++)
		{
			if (m_parts[i]->IsHit(center, radius)) {				
				if (m_parts[i]->TakeDamageFromAttack(damage, attackId))// 同じ攻撃ですでに当たった部位ならfalse
				{
					hitCount++;
				}
			}
		}

	return hitCount;
}





/// <summary>
/// index番目の部位にダメージを与える
/// </summary>
/// <param name="index">部位の番号</param>
/// <param name="damage">ダメージ量</param>
void Tentacle::TakeDamage(int index, int damage)
{
	// 範囲外の番号は無視する
	if (index < 0 || index >= m_segmentCount) return;

	m_parts[index]->TakeDamage(damage);
}





/// <summary>
/// 部位が 壊れた時に呼ばれる（Observer）
/// </summary>
/// <param name="index">壊れた部位の番号</param>
void Tentacle::OnPartBroken(int index)
{
	// ボスクラスへ「部位が1つ壊れた」と通知する
	if (m_observer != nullptr) {
		m_observer->OnSegmentBroken();
	}

	// 壊れた部位より１つ先端側から 崩壊を始める
	const int next = index + 1;

	// もし先端が壊れたのであれば、崩れる部位がない
	if (next >= m_segmentCount) return;

	// 崩壊していないか、より根元に近い部位が壊れたなら、そこから崩壊をやり直す
	if (m_collapseIndex == -1 || next < m_collapseIndex)
	{
		m_collapseIndex = next;
		m_collapseTimer = COLLAPSE_INTERVAL;
	}
}





/// <summary>
/// 円（プレイヤ等）と触手の各部位との当たり判定を行い、押し戻しベクトルを計算する
/// </summary>
/// <param name="center">円の中心座標</param>
/// <param name="radius">円の半径</param>
/// <param name="pushOut">円を押し出すベクトル</param>
/// <returns>いずれかの部位と重なっているか</returns>
bool Tentacle::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const
{
	if (!m_isActive) { dealsDamage = false; return false; }
	dealsDamage = false;
	pushOut.x = 0.0f;
	pushOut.y = 0.0f;
#pragma region そもそも 触手全体を囲む 大きな円と重なっていなければ早期リターン
	const float dx = center.x - m_root.x;
	const float dy = center.y - m_root.y;
	const float reach = CalcReach() + radius;
	if ((dx * dx) + (dy * dy) > (reach * reach)) return false;
#pragma endregion

#pragma region 各部位を調べて最も深くめり込んでいる押し出しを 採用する
	bool isHit = false;
	for (int i = 0; i < m_segmentCount; i++)
	{
		Vector2D push;
		//　当たっていなければ、スキップ
		if (!m_parts[i]->CalcPushOut(center, radius, push)) continue;

		isHit = true;
		dealsDamage = m_isAttacking;

		// 同じ向きの押し出しが重なっても2倍にならないよう、絶対値が大きい方を採用する
		if (std::abs(push.x) > std::abs(pushOut.x)) {
			pushOut.x = push.x;
		};
		if (std::abs(push.y) > std::abs(pushOut.y)) {
			pushOut.y = push.y;
		};
	}
#pragma endregion

	return isHit;
}





/// <summary>
/// 本来の位置からのずらし量（オフセット）を設定する
/// </summary>
/// <param name="offset">基準位置からの移動量</param>
void Tentacle::SetRootOffset(const Vector2D& offset)
{
	m_root = m_homeRoot + offset;
}





/// <summary>
/// 壊れた部位と崩壊状態を元に戻す
/// </summary>
void Tentacle::Restore()
{
	for (auto& part : m_parts)
	{
		part->Revive();
	}

	m_collapseIndex = -1;
	m_collapseTimer = 0.0f;
}






/// <summary>
/// 根元の初期位置を設定
/// </summary>
	/// <param name="homeRoot">初期位置</param>

void Tentacle::SetHomeRoot(const Vector2D& homeRoot)
{
	m_homeRoot = homeRoot;
	m_root = homeRoot;
}





/// <summary>
/// 向きを設定
/// </summary>
/// <param name="angle">付け根の向き（ラジアン）</param>
void Tentacle::SetRootAngle(float angle)
{
	m_rootAngle = angle;
}





/// <summary>
/// 伸び具合を設定（0.0f〜1.0f ）
/// </summary>
/// <param name="scale">伸び具合</param>
void Tentacle::SetLengthScale(float scale)
{
	m_lengthScale = std::clamp(scale, 0.0f, 1.0f);
}





/// <summary>
/// アクティブにする
/// </summary>
/// <param name="isActive">有効にする場合は true、無効にする場合は false</param>
void Tentacle::SetActive(bool isActive)
{
	m_isActive = isActive;

	if (m_isActive)
	{
		Restore();
	}

	if (!m_isActive)
	{
		m_isAttacking = false;
		m_collapseIndex = -1;
		m_collapseTimer = 0.0f;
	}
}





/// <summary>
/// 崩壊を進める
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間（秒）</param>
void Tentacle::UpdateCollapse(float elapsedTime)
{
	// 崩壊していないなら何もしない
	if (m_collapseIndex == -1) return;

	// 次の部位を壊すまで待つ
	m_collapseTimer -= elapsedTime;
	if (m_collapseTimer > 0.0f) return;// 0より大きければ以下をスキップ

	// 1部位 壊して、次の部位へ進む
	// （壊れた部位の通知で OnPartBroken が呼ばれるが、先端側であるため、m_collapseIndex は変わらない）
	m_parts[m_collapseIndex]->ForceBreak();
	m_collapseIndex++;
	m_collapseTimer = COLLAPSE_INTERVAL;

	// 先端まで壊し終えたら、崩壊を終わる
	if (m_collapseIndex >= m_segmentCount)
	{
		m_collapseIndex = -1;
	}
}