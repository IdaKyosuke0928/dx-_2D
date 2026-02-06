#include "SceneTitle.h"
#include "SceneGame.h"
#include "DxLib.h"
#include "Input.h"
#include "Screen.h"
#include "Actor.h"
#include "PressAny.h"

// ‰Šú‰»
void SceneTitle::Initialize()
{
	m_rootNode = new Node();

	// ”wŒi
	m_rootNode->AddChild(new Actor(
		"Background",
		"game.png",
		Screen::Center
	));

	// ƒ^ƒCƒgƒ‹ƒƒS
	m_rootNode->AddChild(new Actor(
		"Logo",
		"logo.png",
		Screen::TopCenter + Vector2(0, Screen::Height / 3)
	));

	// Press Any Button
	m_rootNode->AddChild(new PressAny());
}

// I—¹
void SceneTitle::Finalize()
{
	m_rootNode->TreeRelease();
	delete m_rootNode;
	m_rootNode = nullptr;
}

// XV
SceneBase* SceneTitle::Update()
{
	// ‚¢‚¸‚ê‚©‚ÌƒL[‚ª‰Ÿ‚³‚ê‚½‚çƒQ[ƒ€ƒV[ƒ“‚Ö‘JˆÚ
	if (Input::GetInstance()->IsAnyKeyDown())
	{
		return new SceneGame();
	}

	// ƒm[ƒh‚ÌXV
	m_rootNode->TreeUpdate();

	return this;
}

// •`‰æ
void SceneTitle::Draw()
{
	// ƒm[ƒh‚Ì•`‰æ
	m_rootNode->TreeDraw();
}