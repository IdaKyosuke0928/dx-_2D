#include "Bullet.h"
#include "CircleCollider2D.h"

// コンストラクタ
Bullet::Bullet(const Vector2& position) :
	Actor("Bullet", "bullet.png", position),
	m_se(0)
{
	m_collider = new CircleCollider2D(HitCircleRadius);
}

// リソースの読み込み
void Bullet::Load()
{
	Actor::Load();

	m_se = LoadSoundMem("Resource/sound/bullet.wav");
	ChangeVolumeSoundMem(64, m_se);
	PlaySoundMem(m_se, DX_PLAYTYPE_BACK);
}

// リソースの破棄
void Bullet::Release()
{
	Actor::Release();

	DeleteSoundMem(m_se);
}

// 更新
void Bullet::Update()
{
	// 画面の上方向に移動
	m_transform.position.y += Speed;

	// 画面外に行ったら削除
	if (m_transform.position.y <= -100)
	{
		Destroy();
	}
}

// 衝突イベント
void Bullet::OnCollision(const Actor* other)
{
	// 敵と当たったら消滅
	if (other->GetName() == "Enemy")
	{
		Destroy();
	}
}
