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
	const float HANABI_RADIUS = 1.0;
	const float HANABI_LIFETIME = 1.5f;
	const float HANABI_SPEED = 200.0f;
}


Hanabe::Hanabe(Vec2 pos)
	:CharaBase("Hanabe")
{
	for (int i = 0; i < HANABI_NUM; ++i)
	{
		Particle* p = new Particle();
		p->pos = pos;
		float angle = (float)GetRand(360);
		float VelRand = (float)(GetRand(350) + 50);
		//float VelRand = HANABI_SPEED;
		p->vel = Vec2(VelRand * cos(angle / 180.0 * DX_PI), VelRand * sin(angle / 180.0 * DX_PI));
		p->color = GetColor(GetRand(255), GetRand(255), GetRand(255));
		p->lifeTime = 0.3f + GetRand(500) / 1000.0f;
		particles_.push_back(p);
	}

}

Hanabe::Hanabe(float x, float y)
	:CharaBase("Hanabe")
{
	for (int i = 0; i < HANABI_NUM; ++i)
	{
		Particle* p = new Particle();
		p->pos = {x, y};
		float angle = (float)GetRand(360);
		float VelRand = (float)(GetRand(350) + 50);
		//float VelRand = HANABI_SPEED;		
		p->vel = Vec2(VelRand*cos(angle/180.0*DX_PI), VelRand*sin(angle/180.0*DX_PI));
		p->color = GetColor(GetRand(255), GetRand(255), GetRand(255));
		p->lifeTime = 0.3f + GetRand(500) / 1000.0f;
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
			elm->vel = { elm->vel.x * 0.95f, elm->vel.y * 0.95f };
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
			float t = elm->lifeTime / HANABI_LIFETIME;
			float alpha = (int)(255 * (1.0f - powf(1.0f - t, 4.0f)));

			SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
			DrawCircle((int)elm->pos.x, (int)elm->pos.y, 
				HANABI_RADIUS, elm->color, TRUE);
			const float TRAIL_TIME = 0.05f;

			DrawLine(
				(int)elm->pos.x,
				(int)elm->pos.y,
				(int)(elm->pos.x - elm->vel.x * TRAIL_TIME),
				(int)(elm->pos.y - elm->vel.y * TRAIL_TIME),
				elm->color,
				1
			);

			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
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
