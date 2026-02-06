#include "UiLife.h"
#include "Player.h"

UiLife::UiLife(const Player* player) :
	m_player(player)
{
	m_transform.position = Position;

	m_heart.Register("heart.png");
	m_heartLoss.Register("heart_loss.png");
}

void UiLife::Load()
{
	m_heart.Load();
	m_heartLoss.Load();
}

void UiLife::Release()
{
	m_heart.Release();
	m_heartLoss.Release();
}

void UiLife::Update()
{
	m_heart.Update();
	m_heartLoss.Update();
}

void UiLife::Draw()
{
	int hp = m_player->GetHealth();

	Transform transform = m_transform;
	for (int i = 1; i <= Player::MaxHealth; i++)
	{
		if (i <= hp)
		{
			m_heart.Draw(transform);
		}
		else
		{
			m_heartLoss.Draw(transform);
		}
		transform.position.x += 59;
	}
}
