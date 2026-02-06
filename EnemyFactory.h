#pragma once
#include "Node.h"

// Enemyを一定時間毎に生成する
class EnemyFactory : public Node
{
private:
	static constexpr float InitSpawnInterval = 5.0f;	// 出現間隔の初期値
	static constexpr float AccelSpawnInterval = 0.98f;	// 出現間隔の加速度
	static constexpr float FastestSpawnInterval = 0.5f;	// 最速の出現間隔

	float m_spawnInterval;	// 出現間隔
	float m_spawnTime;		// 出現までの残り時間

	int m_se;

protected:
	virtual void Load() override;	// リソースの読み込み
	virtual void Release() override;// リソースの破棄
	virtual void Update() override;	// 更新

public:
	EnemyFactory() :
		m_spawnInterval(InitSpawnInterval),
		m_spawnTime(0),
		m_se(0) {}
};
