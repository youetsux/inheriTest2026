#pragma once
#include "CharaBase.h"
#include <string>

class EnemyB :
    public CharaBase
{
public:
	EnemyB(std::string typeName);
	EnemyB(Vec2 pos, std::string typeName);
	EnemyB(float x, float y, std::string typeName);
	~EnemyB();
	void Update() override;
	void Draw() override;
	void Release();
	void SetName(std::string name)
	{
		name_ = name;
	}//名前のセッター
private:
	void Move();
	std::string name_;
	signed int color_;
	float moveTimer_;
	void DrawEnemy(DIR dir);
};

