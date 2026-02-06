#pragma once
#include"Actor.h"

class StageScroll;

class Wood : public Actor
{
private:
	static constexpr Vector2 ColSize = Vector2(17, 19);
	static constexpr Vector2 ColOffset = Vector2(0, 55);
	const float Speed;
	StageScroll* m_stageNode;
	Vector2 m_pastPos;

protected:
	virtual void Update() override;

public:
	Wood(
		const char* textureName,
		const float speed,
		const Vector2 pos,
		const Vector2 gridSize,
		StageScroll* stageNode
	);
	// ”wŒi‚Æˆê‚ÉƒXƒNƒ[ƒ‹‚·‚éŠÖ”
	void ScrollLeft();
	void ScrollRight();
};