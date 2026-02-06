#include "Player.h"
#include "Screen.h"
#include "Bullet.h"
#include "Input.h"
#include "Time.h"
#include "BoxCollider2D.h"
#include "ActorCollision.h"
#include "UiScore.h"
#include"StageScroll.h"
#include "Gem.h"

// コンストラクタ
Player::Player(UiScore* uiScore, StageScroll* stageNode) :
	Actor("Player"),
	m_enhanceSpeed(Speed),
	m_enhanceBulletCooldown(BulletCooldown),
	m_health(MaxHealth),
	m_invincibleTime(0),
	m_bulletCooldown(0),
	m_uiScore(uiScore),
	m_stageNode(stageNode),
	m_seDamage(0),
	m_seGameover(0), 
	m_anime(Anime::Idle),
	m_isCol(false)
{
	// 初期位置
	m_transform.position = Screen::BottomCenter + SpawnOffset;

	// 衝突判定
	m_collider = new BoxCollider2D(HitBoxSize, HitBoxOffset);

	// アニメーション
	m_sprite = new Sprite();
	for (int i = 0; i < static_cast<int>(Anime::Length); i++)
	{
		m_sprite->Register(AnimeName[i], AnimeData[i]);
	}
	m_sprite->gridSize = GridSize;
}

// リソースの読み込み
void Player::Load()
{
	Actor::Load();

	m_seDamage = LoadSoundMem("Resource/sound/damage.wav");
	ChangeVolumeSoundMem(128, m_seDamage);

	m_seGameover = LoadSoundMem("Resource/sound/gameover.wav");
	ChangeVolumeSoundMem(128, m_seGameover);
}

// リソースの破棄
void Player::Release()
{
	Actor::Release();

	DeleteSoundMem(m_seDamage);
	DeleteSoundMem(m_seGameover);
}

// 更新
void Player::Update()
{
	m_anime = Anime::Idle;

	// 死んでるなら動かない
	if (IsDeath())
	{
		return;
	}

	// 無敵時間のカウントダウン
	if (m_invincibleTime > 0)
	{
		m_invincibleTime -= Time::GetInstance()->GetDeltaTime();
	}

	// 背景が端までスクロールされると移動できる
	if (m_stageNode->IsLeft() || m_stageNode->IsRight())
	{
		// キー入力で移動
		if (Input::GetInstance()->IsKeyPress(KEY_INPUT_LEFT) && m_anime != Anime::Attack)
		{
			
			m_transform.position.x -= m_enhanceSpeed;
			if (m_transform.position.x < Screen::Left + ApparentWidth / 2)
			{
				m_transform.position.x = Screen::Left + ApparentWidth / 2;
			}
		}
		if (Input::GetInstance()->IsKeyPress(KEY_INPUT_RIGHT) && m_anime != Anime::Attack)
		{
			m_transform.position.x += m_enhanceSpeed;
			if (m_transform.position.x > Screen::Right - ApparentWidth / 2)
			{
				m_transform.position.x = Screen::Right - ApparentWidth / 2;
			}
		}

		// プレイヤーが移動 => 背景が移動　の切り替え条件
		if (m_stageNode->IsLeft())
		{
			if (m_transform.position.x >= Screen::Center.x) 
			{
				m_stageNode->CanScroll();
				m_transform.position.x = Screen::Center.x;
			}
		}
		else if (m_stageNode->IsRight())
		{
			if (m_transform.position.x <= Screen::Center.x) 
			{
				m_stageNode->CanScroll();
				m_transform.position.x = Screen::Center.x;
			}
		}
	}

	// 移動アニメーション切り替え
	// キー入力で移動
	if (Input::GetInstance()->IsKeyPress(KEY_INPUT_LEFT) && m_anime != Anime::Attack)
	{
		m_sprite->flipX = false;
		m_anime = Anime::Run;
	}
	if (Input::GetInstance()->IsKeyPress(KEY_INPUT_RIGHT) && m_anime != Anime::Attack)
	{
		m_sprite->flipX = true;
		m_anime = Anime::Run;
	}

	// アニメーション
	m_sprite->Play(AnimeName[static_cast<int>(m_anime)]);
}

// 描画
void Player::Draw()
{
	// 無敵時間中は表示/非表示を繰り返して点滅させる
	if (m_invincibleTime > 0)
	{
		// 無敵時間の小数点第1位が奇数なら非表示
		if (static_cast<int>(m_invincibleTime * 10) % 2)
		{
			return;
		}
	}

	// 本来の描画処理
	Actor::Draw();
}

// 衝突イベント
void Player::OnCollision(const Actor* other)
{
	// 敵
	if (other->GetName() == "Enemy")
	{
		// ダメージを受ける
		Damage(1);
	}

	// 木材を採取可能か
	if (!m_isCol)
	{
		if (other->GetName() == "Wood")
		{
			//m_isCol = true;
			//other->
		}
	}
}

// ダメージを受ける
void Player::Damage(int damage)
{
	// 無敵中はダメージを受けない
	if (m_invincibleTime > 0)
	{
		return;
	}

	m_anime = Anime::GetHit;

	// 無敵時間をセット
	m_invincibleTime = InvincibleTime;

	// 体力を減らす
	m_health -= damage;

	// 死んだら衝突判定を無くす
	if (IsDeath() && m_collider)
	{
		ActorCollision::GetInstance()->Remove(this);
		delete m_collider;
		m_collider = nullptr;

		// SE:死亡
		PlaySoundMem(m_seGameover, DX_PLAYTYPE_BACK);
	}
	else
	{
		// SE:被ダメージ
		PlaySoundMem(m_seDamage, DX_PLAYTYPE_BACK);
	}
}

// 強化
void Player::Enhance(EnhanceType enhanceType)
{
	switch (enhanceType)
	{
	case EnhanceType::RunSpeed:
		m_enhanceSpeed += EnhanceSpeedAdd;
		break;

	case EnhanceType::BulletCooldown:
		m_enhanceBulletCooldown *= EnhanceBulletCooldownMult;
		break;

	case EnhanceType::Heal:
		m_health++;
		break;
	}
}
