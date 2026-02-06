#include"Wood.h"
#include"BoxCollider2D.h"
#include"StageScroll.h"
#include"Input.h"

Wood::Wood(
	const char* textureName, 
	const float speed, 
	const Vector2 pos,
	const Vector2 gridSize,
	StageScroll* stageNode
) :
	Actor("Wood"),
	Speed(speed),
	m_stageNode(stageNode)
{
	m_sprite = new Sprite();
	m_sprite->Register(textureName);
	if (!gridSize.IsZero()) m_sprite->gridSize = gridSize;

	// “–‚½‚è”»’è‚ðì¬
	m_collider = new BoxCollider2D(ColSize, ColOffset);

	m_transform.position = pos;
	m_pastPos = m_transform.position;
}

void Wood::Update()
{
	// ‰æ–Ê‚ÍŽž‚É‚¢‚éŠÔ‚Í‰½‚à‚µ‚È‚¢
	if (m_stageNode->IsLeft() || m_stageNode->IsRight()) return;

	// ƒL[“ü—Í‚ÅˆÚ“®
	if (Input::GetInstance()->IsKeyPress(KEY_INPUT_LEFT))
	{
		m_transform.position.x += Speed;
		m_pastPos = m_transform.position;
	}
	if (Input::GetInstance()->IsKeyPress(KEY_INPUT_RIGHT))
	{
		m_transform.position.x -= Speed;
		m_pastPos = m_transform.position;
	}
}

void Wood::ScrollLeft()
{
	m_transform.position.x += Speed;
}

void Wood::ScrollRight()
{
	m_transform.position.x -= Speed;
}