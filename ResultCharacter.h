#pragma once
#include "Actor.h"

// リザルト画面のユニティちゃん
class ResultCharacter : public Actor
{
private:
	static constexpr Vector2 Size = Vector2(80, 80);
	static constexpr Vector2 Position = Vector2(100, 300);
	static constexpr float Scale = 3;

public:
	ResultCharacter();
};
