#include "Hanabe.h"
#include <DxLib.h>
#include "globals.h"

//Hanabe::Hanabe(std::string typeName)
//	:CharaBase(typeName)
//{
//}
namespace
{
	const int HANABI_NUM = 100;
	const float HANABI_RADIUS = 2.0;
	const float HANABI_LIFETIME = 2.0f;
}


Hanabe::Hanabe(Vec2 pos, std::string typeName)
	:CharaBase(typeName)
{
	for (int i = 0; i < HANABI_NUM; ++i)
	{
		Particle* p = new Particle();
		p->pos = pos;
		float angle = (float)GetRand(360);
		p->vel = Vec2(100.0f*cos(angle/180.0*DX_PI), 100.0f*sin(angle/180.0*DX_PI));
		p->color = GetColor(GetRand(255), GetRand(255), GetRand(255));
		p->lifeTime = HANABI_LIFETIME;
		particles_.push_back(p);
	}

}

Hanabe::Hanabe(float x, float y, std::string typeName)
	:CharaBase(typeName)
{
	for (int i = 0; i < HANABI_NUM; ++i)
	{
		Particle* p = new Particle();
		p->pos = {x, y};
		float angle = (float)GetRand(360);
		p->vel = Vec2(cos(angle/180.0*DX_PI), sin(angle/180.0*DX_PI));
		p->color = GetColor(GetRand(255), GetRand(255), GetRand(255));
		p->lifeTime = HANABI_LIFETIME;
		particles_.push_back(p);
	}

}

Hanabe::~Hanabe()
{
	Release();
}

void Hanabe::Update()
{
	isAlive_ = false;
	for (auto& elm : particles_)
	{
		if (elm)
		{
			if (elm->lifeTime <= 0.0f)
				continue;
			elm->lifeTime -= GetDeltaTime();
			elm->pos.x = elm->pos.x + elm->vel.x * GetDeltaTime();
			elm->pos.y = elm->pos.y + elm->vel.y * GetDeltaTime();
			isAlive_ = true;
		}
	}
	if (isAlive_ == false)
	{
		Dead();
	}
}

void Hanabe::Draw()
{
	for (auto& elm : particles_)
	{
		if (elm)
		{
			if (elm->lifeTime <= 0.0f)
				continue;
			DrawCircle((int)elm->pos.x, (int)elm->pos.y, 
				HANABI_RADIUS, elm->color, TRUE);
		}
	}
}

void Hanabe::Release()
{
	for (auto& elm : particles_)
	{
		if (elm)
		{
			delete elm;
			elm = nullptr;
		}
	}
	particles_.clear();
}
