#pragma once
#include "CharaBase.h"
class Beam :
    public CharaBase
{
public:
    Beam(std::string typeName);
	Beam(const Vec2& pos, std::string typeName);
	~Beam();
	void Update() override;
	void Draw() override;
	void Release();
	bool IsOutScreen();
private:
	unsigned int color_;//ƒr[ƒ€‚ÌF
	void Move();
};

