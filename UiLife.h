#pragma once
#include "Node.h"
#include "Transform.h"
#include "Sprite.h"

class Player;

class UiLife : public Node
{
private:
	static constexpr Vector2 Position = Vector2(49, 44);

	Sprite m_heart;
	Sprite m_heartLoss;
	Transform m_transform;

	const Player* m_player;

protected:
	virtual void Load() override;
	virtual void Release() override;
	virtual void Update() override;
	virtual void Draw() override;

public:
	UiLife(const Player* player);
};
