#include"UiSpeechBubble.h"
#include"Player.h"

UiSpeechBubble::UiSpeechBubble(Player* playerNode) :
	m_playerNode(playerNode),
	m_iscol(false)
{
	m_transform.position = m_playerNode->GetPosition();

	m_speechBubble.Register("speech_bubble.png");
}

void UiSpeechBubble::Load()
{
	m_speechBubble.Load();
}

void UiSpeechBubble::Release()
{
	m_speechBubble.Release();
}

void UiSpeechBubble::Update()
{
	// 吹き出しの位置を更新
	m_transform.position = m_playerNode->GetPosition();
	m_iscol = m_playerNode->IsCol();

	m_speechBubble.Update();
}

void UiSpeechBubble::Draw()
{
	if (m_iscol)
	{
		m_speechBubble.Draw(m_transform);
	}
}