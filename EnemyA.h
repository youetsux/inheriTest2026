#pragma once
#include "CharaBase.h"
#include <string>

class EnemyA :
    public CharaBase
{
public:
	EnemyA(std::string typeName);
	EnemyA(Vec2 pos, std::string typeName);
	EnemyA(float x, float y, std::string typeName);
	~EnemyA();
	void Update() override;
	void Draw() override;
	void Release();
	void SetName(std::string name)
	{ name_ = name; }//名前のセッター
private:
	void Move();
	std::string name_;
	unsigned int color_;
	float moveTimer_;
};

