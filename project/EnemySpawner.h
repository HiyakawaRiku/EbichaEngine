#pragma once
#include <vector>

class Enemy;

class EnemySpawner
{
public:
	EnemySpawner() = default;
	~EnemySpawner() = default;
	void Update(float deltaTime, std::vector<Enemy*>& enemies);

private:
	float spawnTimer_ = 0.0f;   // 敵を出す間隔のタイマー
	float spawnInterval_ = 2.0f;   // 敵を出す間隔（秒）
};

