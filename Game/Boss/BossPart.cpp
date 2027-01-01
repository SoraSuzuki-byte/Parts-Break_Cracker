/**
 * @file   BossPart.cpp
 *
 * @brief  ボスの部位に関するソースファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年10月21日
 */
#include "pch.h"
#include <cmath>
#include <algorithm>
#include "BossPart.h"
#include "Game/Common/GameContext.h" 
#include "Library/MyLib/MyLibCircleCollision.h"


/// <summary>
/// コンストラクタ
/// </summary>
BossPart::BossPart(const Vector2D& pos, float radius, int maxHp)
	: m_hp             { maxHp }
	, m_maxHp          { maxHp }
	, m_centerPosition {pos}
	, m_radius         {radius}
{
	// 全要素の初期化
	std::fill(std::begin(m_images), std::end(m_images), -1);
}





/// <summary>
/// 初期化
/// </summary>
void BossPart::Initialize()
{
	m_hp = m_maxHp;
	m_lastAttackId = 0;
	ChangeState(&m_normalState);
}





/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void BossPart::Update(float elapsedTime)
{
	m_breakAnimator.Update(elapsedTime);
}





/// <summary>
/// 描画
/// </summary>
/// <param name="gameContext">ゲームコンテキストの参照</param>
void BossPart::Render(const GameContext& gameContext) const
{
	// テクスチャの代入
	const PartImage stateImage = m_state->GetImage();

	// BrokenStateなら描かない
	if (stateImage != PartImage::None)
	{

		// 攻撃中かつ、壊れていなければ Attack画像を使う
		PartImage image = stateImage;
		if (m_isAttacking && !IsBroken()) 
		{
			image = PartImage::Attack;
		}

		const int handle = m_images[static_cast<int>(image)];

		if (handle != (-1)) // 未設定なら何も描かない
		{
			// 画像の幅から、円の直径に合わせた拡大率を計算する
			int width = 0;
			int height = 0;
			GetGraphSize(handle, &width, &height);
			const double scale = m_hitBox ? 1.0 : (m_radius * 2.0) / width; // (m_hitBoxが設定されていれば)

			DrawRotaGraph(static_cast<int>(m_centerPosition.x),
				static_cast<int>(m_centerPosition.y),
				scale, 0.0, handle, TRUE);
		}
		// 状態固有の追加描画
		m_state->RenderEffect(*this);
	}


	// 破壊エフェクト(再生中だけ)
	if (m_breakAnimator.IsPlaying())
	{
		const int effect = m_breakAnimator.GetCurrentHandle();
		if (effect != (-1))
		{
			DrawRotaGraph(static_cast<int>(m_centerPosition.x),
				static_cast<int>(m_centerPosition.y),
				1.0, 0.0, effect, TRUE);
		}
	}



#pragma region デバッグ描画
	if (gameContext.m_isDebugDraw 
		&& !m_hitBox) // m_hitBoxが、設定されていなければ
	{
		DrawCircle(
			static_cast<int>(m_centerPosition.x),
			static_cast<int>(m_centerPosition.y),
			static_cast<int>(m_radius),
			m_state->GetBodyColor(),
			TRUE
		);

		DrawFormatString(
			static_cast<int>(m_centerPosition.x),
			static_cast<int>(m_centerPosition.y),
			GetColor(0, 0, 0),
			L"HP: %d / %d", m_hp, m_maxHp);
	}
	// 四角のヒットボックスなら（m_hitBoxが設定されていれば）
	if (gameContext.m_isDebugDraw && m_hitBox)
	{
		const float centerX = m_centerPosition.x + m_hitBox->offset.x;
		const float centerY = m_centerPosition.y + m_hitBox->offset.y;

		DrawBox(
			static_cast<int>(centerX - m_hitBox->halfSize.x),
			static_cast<int>(centerY - m_hitBox->halfSize.y),
			static_cast<int>(centerX + m_hitBox->halfSize.x),
			static_cast<int>(centerY + m_hitBox->halfSize.y),
			m_state->GetBodyColor(),
			FALSE);

		DrawFormatString(
			static_cast<int>(centerX), static_cast<int>(centerY),
			GetColor(255, 255, 255),
			L"HP: %d / %d", m_hp, m_maxHp);
	}
#pragma endregion
}






/// <summary>
/// 破壊アニメーションを開始させる
/// </summary>
void BossPart::StartBreakEffect()
{
	// 空なら進めない
	if (m_breakFrames == nullptr) {
		return;
	}

	// 1回だけ再生
	m_breakAnimator.Play(m_breakFrames, 0.05f, false);   
}





/// <summary>
/// 部位で使用する画像セット（通常・ダメージ・攻撃・破壊エフェクト）を設定する
/// </summary>
/// <param name="rm">リソースマネージャー</param>
/// <param name="set">設定する画像IDのセット</param>
void BossPart::SetImages(const ResourceManager& rm, const PartImageSet& set)
{
	SetImage(PartImage::Normal, rm.GetGraphicsHandle(set.normal));
	SetImage(PartImage::Damaged, rm.GetGraphicsHandle(set.damaged));
	SetImage(PartImage::Attack, rm.GetGraphicsHandle(set.attack));
	SetBreakFrames(&rm.GetAnimationHandles(set.breakEffect));

	// 破壊画像が設定されていれば、Broken状態の画像を設定する
	if (set.broken)
	{
		SetImage(PartImage::Broken, rm.GetGraphicsHandle(*set.broken));
	}
}






/// <summary>
/// 当たったかどうかの判定
/// </summary>
/// <param name="center">中心</param>
/// <param name="radius">半径</param>
/// <returns>当たったか</returns>
bool BossPart::IsHit(const Vector2D& center, float radius) const
{
	if (IsBroken()) return false; // 壊れた部位には当たらない

	if (m_hitBox) return IsOverlappingBox(center, radius);	// 四角の当たり判定が設定されていれば、円と四角の当たり判定をする


	// 円と円の当たり判定
	const mylib::BoundingCircle part{
	m_centerPosition,
	m_radius
	};
	const mylib::BoundingCircle attack{
		center,
		radius
	};

	return mylib::IsCircleHit(part, attack);
}





/// <summary>
/// ダメージを受け、HPが減る
/// </summary>
void BossPart::TakeDamage(int damage)
{
	if (IsBroken()) return; // 壊れていたらスキップする

	m_hp -= damage;
	if (m_hp < 0) m_hp = 0; // HPを0以下にしない

	// 現在の状態に「ダメージを受けた」と伝え、遷移先があれば切り替える
	BossPartState* nextState = m_state->OnDamaged(*this);
	if (nextState != nullptr)
	{
		ChangeState(nextState);
	}
}





/// <summary>
/// 部位破壊通知用のオブザーバーとパーツのインデックスを設定する
/// </summary>
/// <param name="observer">通知先となるオブザーバーのポインタ</param>
/// <param name="index">このパーツの識別インデックス</param>
void BossPart::SetObserver(IBossPartObserver* observer, int index)
{
	m_observer = observer;
	m_index = index;
}





/// <summary>
	/// パーツが破壊されたことをオブザーバーに通知する
	/// </summary>
void BossPart::NotifyBroken()
{
	// オブザーバー（通知先）が設定されている場合のみ通知する
	if (m_observer != nullptr)
	{
		m_observer->OnPartBroken(m_index);
	}
}





/// <summary>
/// パーツを強制的に破壊状態にする
/// </summary>
void BossPart::ForceBreak()
{
	if (IsBroken()) return;   // すでに壊れていたら何もしない

	m_hp = 0;
	ChangeState(&m_brokenState);
}





/// <summary>
/// 攻撃IDを確認し、未ヒットの攻撃であればダメージを受ける
/// </summary>
/// <param name="damage">受けるダメージ量</param>
/// <param name="attackId">攻撃の識別番号（多段ヒット防止用）</param>
/// <returns>ダメージを受けた場合はtrue、すでにヒット済みの場合はfalse</returns>
bool BossPart::TakeDamageFromAttack(int damage, int attackId)
{
	// この攻撃では、すでにダメージを受けている
	if (attackId == m_lastAttackId) return false;

	m_lastAttackId = attackId;
	TakeDamage(damage);
	return true;
}






/// <summary>
/// 円と重なっているか判定し、重なっていれば押し戻すベクトルを計算する
/// </summary>
/// <param name="center">円の中心</param>
/// <param name="radius">円の半径</param>
/// <param name="pushOut">円を押し出すベクトル（出力用）</param>
/// <returns>円と重なっているかどうか</returns>
bool BossPart::CalcPushOut(const Vector2D& center, float radius, Vector2D& pushOut) const
{
	if (IsBroken() && !m_isSolidWhenBroken) return false; // 壊れた部位は、すり抜ける(すり抜ける設定なら)

	// 四角い当たり判定が設定されていれば、
	// 円と四角の当たり判定をかわりにする
	if (m_hitBox) return CalcBoxPushOut(center, radius, pushOut);

	// 部位からPlayerへ向かうベクトル
	const float dx = center.x - m_centerPosition.x;
	const float dy = center.y - m_centerPosition.y;
	const float r  = m_radius + radius;
	const float distSq = (dx * dx) + (dy * dy);

	// 重なっていなければ、早期リターン
	if (distSq >= (r * r)) return false;


	// ほぼ 0 のときは、割るとエラーになる ー>　その場合は,上に押し出し処理
	if (distSq < 0.0001f) //(双方の中心座標の差がなければ)
	{
		pushOut.x = 0.0f;
		pushOut.y = -r;
		return true;
	}


	// めり込んだ深さの分、部位から離れる向きに押す
	{
		const float dist = std::sqrt(distSq); // 正確な大きさを使うため、2乗をもとの1乗に戻す（2乗は、大きさの比較なら使えた）

		// 斜めにめり込んだ量を計算
		const float depth = r - dist; // 

		// 斜めの めり込み量を XとYの比率に分けたあと、重なっている長さ(depth)を 掛ける
		pushOut.x = (dx / dist) * depth;
		pushOut.y = (dy / dist) * depth;

		return true;
	}
}





/// <summary>
/// 四角いと円の当たり判定を計算し、重なっていれば押し出すベクトルを計算して処理もする
/// </summary>
/// <param name="center">対象円の中心座標</param>
/// <param name="radius">対象円の半径</param>
/// <param name="pushOut">重なりを解消するための押し出しベクトル（出力）</param>
/// <returns>重なっていれば true、そうでなければ false</returns>	
bool BossPart::CalcBoxPushOut(const Vector2D& center, float radius, Vector2D& pushOut) const
{
	if (!IsOverlappingBox(center, radius)) return false;

	const float boxX = m_centerPosition.x + m_hitBox->offset.x;
	const float boxY = m_centerPosition.y + m_hitBox->offset.y;

	// 上下左右へ出るのに必要な距離
	const float left = center.x + radius - (boxX - m_hitBox->halfSize.x);
	const float right = boxX + m_hitBox->halfSize.x - (center.x - radius);
	const float up = center.y + radius - (boxY - m_hitBox->halfSize.y);
	const float down = boxY + m_hitBox->halfSize.y - (center.y - radius);

	// 一番短い方向に押し出す
	const float shortest = (std::min)({ left, right, up, down });

	if (shortest == up)        pushOut = { 0.0f, -up };
	else if (shortest == down) pushOut = { 0.0f, down };
	else if (shortest == left) pushOut = { -left, 0.0f };
	else                       pushOut = { right, 0.0f };

	return true;
}






/// <summary>
/// ステートを変更
/// </summary>
void BossPart::ChangeState(BossPartState* nextState)
{
	if (m_state)
	{
		m_state->Exit(*this);   // 古い状態の終了処理
	}

	m_state = nextState; // ポインタを切り替える
	m_state->Enter(*this); // 新しい状態の開始処理
}


/// <summary>
/// 破壊状態に関わらず、四角と円が重なっているかだけを判定する
/// </summary>
/// <param name="center">判定対象の円の中心座標</param>
/// <param name="radius">判定対象の円の半径</param>
/// <returns>重なっていれば true、そうでなければ false</returns>
bool BossPart::IsOverlappingBox(const Vector2D& center, float radius) const
{
	// 四角の当たり判定が設定されていれば、円と四角の当たり判定をする
	if (!m_hitBox) return false;
	
	const float boxX = m_centerPosition.x + m_hitBox->offset.x;
	const float boxY = m_centerPosition.y + m_hitBox->offset.y;

	// 四角の中で、円の中心に一番近い点
	const float nearestX = std::clamp(center.x, boxX - m_hitBox->halfSize.x, boxX + m_hitBox->halfSize.x);
	const float nearestY = std::clamp(center.y, boxY - m_hitBox->halfSize.y, boxY + m_hitBox->halfSize.y);

	const float dx = center.x - nearestX;
	const float dy = center.y - nearestY;
	return (dx * dx + dy * dy) < (radius * radius);
}
