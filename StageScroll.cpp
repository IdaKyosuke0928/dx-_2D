#include"StageScroll.h"
#include"Input.h"
#include"Screen.h"

#include"Wood.h"

StageScroll::StageScroll() :
	Actor("StageBack"),
	m_isLeft(false),
	m_isRight(false)
{
	m_transform.position = Vector2(Width / 2, Height / 2 + 40);

	m_sprite = new Sprite();
	m_sprite->Register("game_long.png");

	AddChild(new Wood("wood_green.png", 3.0f, Vector2(100, 350), Vector2(74, 128), this));
}

void StageScroll::Load()
{
	Actor::Load();
}

void StageScroll::Release()
{
	Actor::Release();
}

void StageScroll::Update()
{
	// キー入力で移動
	if (!m_isRight && Input::GetInstance()->IsKeyPress(KEY_INPUT_LEFT))
	{
		m_transform.position.x += Speed;
		
		// カメラが画面外に行かないよう調整（左端）
		if (m_transform.position.x > HomePos.x)
		{
			m_transform.position.x = HomePos.x;
		}
	}
	if (!m_isLeft && Input::GetInstance()->IsKeyPress(KEY_INPUT_RIGHT))
	{
		m_transform.position.x -= Speed;

		// カメラが画面外に行かないよう調整（右端）
		if (m_transform.position.x + Width / 2 < Screen::Right)
		{
			m_transform.position.x = Screen::Right - Width / 2;
		}
	}
	// 背景が画面端かを判定
	// 左端
	if (m_transform.position.x >= HomePos.x) m_isLeft = true;
	// 右端
	if (m_transform.position.x <= Screen::Right - Width / 2) m_isRight = true;
}

void StageScroll::Draw()
{
	Actor::Draw();
}