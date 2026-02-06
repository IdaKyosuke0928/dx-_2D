#pragma once
#include"Node.h"
#include"Sprite.h"

class Player;

class UiSpeechBubble : public Node
{
private:
	Sprite m_speechBubble;
	Transform m_transform;

	Player* m_playerNode;

	bool m_iscol;

protected:
	virtual void Load() override;
	virtual void Release() override;
	virtual void Update() override;
	virtual void Draw() override;

public:
	UiSpeechBubble(Player* playerNode);
};