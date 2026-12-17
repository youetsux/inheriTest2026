#pragma once
#include "CharaBase.h"
#include <list>

class Hanabe :
    public CharaBase
{
public:
	//Hanabe(std::string typeName);
	Hanabe(Vec2 pos, std::string typeName);
	Hanabe(float x, float y, std::string typeName);
	~Hanabe();
	void Update() override;
	void Draw() override;
	void Release();
private:
	struct Particle
	{
		Vec2 pos;
		Vec2 vel;
		unsigned int color;
		float lifeTime;
	};
	std::list<Particle *> particles_;
	void Move();
};

