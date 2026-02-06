#include "Gem.h"
#include "BoxCollider2D.h"
#include "Time.h"

Gem::Gem(const Vector2& position, int score) :
	Actor("Gem", "diamond.png", position),
	m_fallFlg(true),
	m_score(score),
	m_elapsedTime(0)
{
	m_collider = new BoxCollider2D(Size);
}

void Gem::Update()
{
	if (m_fallFlg)
	{
		// 落下処理
		m_velocity.y += Gravity;
		m_transform.position += m_velocity;
	}
	else
	{
		// 一定時間後に消える
		m_elapsedTime += Time::GetInstance()->GetDeltaTime();
		if (m_elapsedTime >= AliveTime)
		{
			Destroy();
		}
	}
}

void Gem::Draw()
{
	// 消えるまでの時間がBlinkTimeを下回ったら点滅させる
	if (AliveTime - m_elapsedTime <= BlinkTime)
	{
		// 経過時間の小数点第1位が奇数なら非表示
		if (static_cast<int>(m_elapsedTime * 10) % 2)
		{
			return;
		}
	}

	// 本来の描画処理
	Actor::Draw();
}

void Gem::OnCollision(const Actor* other)
{
	// 地面に接したら落下をやめる
	if (other->GetName() == "Ground" && m_fallFlg)
	{
		m_fallFlg = false;
		m_transform.position.y = other->GetPosition().y - Size.y / 2;
	}

	// プレイヤーに当たったら消える
	if (other->GetName() == "Player")
	{
		Destroy();
	}
}
