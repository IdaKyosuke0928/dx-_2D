#include "Enemy.h"
#include "Screen.h"
#include "CircleCollider2D.h"
#include "Lerp.h"
#include "Gem.h"
#include "Time.h"

// コンストラクタ
Enemy::Enemy(int seExplosion) :
	Actor("Enemy"),
	m_phase(Phase::Spawn),
	m_health(GetRand(MaxHealth - MinHealth) + MinHealth),
	m_passWall(true),
	m_score(m_health),
	m_se(seExplosion)
{
	// アニメーション
	m_sprite = new Sprite();
	m_sprite->Register("Alive", Animation("bomb_loop.png", GridNum));
	m_sprite->gridSize = GridSize;

	// 衝突判定
	m_collider = new CircleCollider2D(HitCircleRadius, HitCircleOffset);

	// 移動量
	m_velocity = Vector2((GetRand(SpeedRange) - SpeedRange / 2) / 10.0f, 0.1f);
	m_velocity.x += m_velocity.x > 0 ? 0.5f : -0.5f;	// 横移動が0にならないように符号方向に0.5ずらす

	// 移動の向きに応じて出現位置を決める
	m_transform.position = Vector2(
		m_velocity.x > 0 ? Screen::Left : Screen::Right,
		GetRand(Screen::Height / 3)
	);

	// 体力に応じて大きさを変える
	ChangeScale();
}

// 体力に応じた拡縮
void Enemy::ChangeScale()
{
	m_transform.scale = Lerp::Exec(
		MinScale, MaxScale,
		static_cast<float>(m_health) / MaxHealth
	);
}

// 更新
void Enemy::Update()
{
	switch (m_phase)
	{
	case Phase::Spawn:
		if (m_passWall)
		{
			// 壁抜け処理
			m_transform.position.x += m_velocity.x;
			m_passWall = false;
		}
		else
		{
			// falseだったということはOnCollisionを通らなかった
			// つまり壁を抜けたのでRunへ移行する
			m_phase = Phase::Run;
		}
		break;

	case Phase::Run:
		// 重力
		m_velocity.y += Gravity;

		// 移動
		m_transform.position += m_velocity;
		break;
	}
}

// 衝突イベント
void Enemy::OnCollision(const Actor* other)
{
	// 弾
	if (other->GetName() == "Bullet")
	{
		// 体力を減らす
		m_health--;

		// 体力に応じて大きさを変える
		ChangeScale();

		// 体力がなくなったら削除
		if (m_health <= 0)
		{
			// スコアアイテムを生成
			GetParent()->AddChild(new Gem(m_transform.position, m_score));

			// SE
			PlaySoundMem(m_se, DX_PLAYTYPE_BACK);

			Destroy();
		}
	}

	// 壁
	if (other->GetName() == "Wall")
	{
		if (m_phase == Phase::Spawn)
		{
			// 壁抜け中
			m_passWall = true;
		}
		else
		{
			// 跳ね返る
			m_velocity.x *= -1;
		}
	}

	// 床
	if (other->GetName() == "Ground")
	{
		m_velocity.y *= -1;

		// 床から出しておく
		m_transform.position += m_velocity;
	}
}
