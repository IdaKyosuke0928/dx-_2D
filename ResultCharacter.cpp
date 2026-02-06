#include "ResultCharacter.h"

ResultCharacter::ResultCharacter() :
	Actor("ResultCharacter")
{
	m_sprite = new Sprite();
	m_sprite->Register("Idle", Animation("Unitychan_Idle.png", 4));
	m_sprite->gridSize = Size;

	m_transform.position = Position;
	m_transform.scale = Scale;
}
