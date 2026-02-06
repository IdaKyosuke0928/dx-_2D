#include "EnemyFactory.h"
#include "Enemy.h"
#include "Time.h"
#include "DxLib.h"

// リソースの読み込み
void EnemyFactory::Load()
{
	m_se = LoadSoundMem("Resource/sound/explosion.wav");
	ChangeVolumeSoundMem(128, m_se);
}

// リソースの破棄
void EnemyFactory::Release()
{
	DeleteSoundMem(m_se);
}

void EnemyFactory::Update()
{
	m_spawnTime -= Time::GetInstance()->GetDeltaTime();
	if (m_spawnTime > 0)
	{
		return;
	}

	// 出現
	AddChild(new Enemy(m_se));

	// 次回の出現時間をセット
	m_spawnTime = m_spawnInterval;

	// 出現間隔を短くしていく
	m_spawnInterval *= AccelSpawnInterval;
	if (m_spawnInterval < FastestSpawnInterval)
	{
		m_spawnInterval = FastestSpawnInterval;
	}
}
