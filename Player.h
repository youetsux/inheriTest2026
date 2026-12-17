#pragma once
#include "CharaBase.h"
#include <vector>

//namespace {
//	const int BEAM_MAX = 10;
//}

class Beam;

class Player :
    public CharaBase
{
public:
	Player(std::string typeName);
	~Player();
	void Update() override;
	void Draw() override;
	void Release();
	std::vector<Beam*>& GetBeams()
	{ return beams_; }
private:
	void Move();
	unsigned int color_;//プレイヤーの色
	std::vector<Beam*> beams_;
	//Beam* beams_[10];といっしょ
	//int beamMax_;
	
};

