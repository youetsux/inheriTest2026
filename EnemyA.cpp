#include "EnemyA.h"
#include "globals.h"
#include <DxLib.h>

namespace {
	const unsigned int ENEMY_COLOR = GetColor(225, 173, 1);
	const float CENTER_X = WIN_WIDTH / 2.0f;
	const float TOP_Y = 50.0f;
	const float ENEMY_SPEED = 3.0f; // enemyの移動速度
	const int ENEMY_WIDTH = 32; // enemyの幅
	const int ENEMY_HEIGHT = 32; // enemyの高さ
	const std::string ENEMY_NAME = "EnemyA";
	const float MOVE_SPAN = 2.0;// 方向を変えるまでの時間（秒）
}

EnemyA::EnemyA(std::string typeName)
	:CharaBase(typeName), name_(ENEMY_NAME), 
	color_(ENEMY_COLOR),moveTimer_(MOVE_SPAN)
{
	pos_ = Vec2(CENTER_X, TOP_Y);//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
}

EnemyA::EnemyA(Vec2 pos, std::string typeName)
	:CharaBase(typeName), name_(ENEMY_NAME), 
	color_(ENEMY_COLOR), moveTimer_(MOVE_SPAN)
{
	pos_ = pos;//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
}

EnemyA::EnemyA(float x, float y, std::string typeName)
	:CharaBase(typeName), name_(ENEMY_NAME), 
	color_(ENEMY_COLOR), moveTimer_(MOVE_SPAN)
{
	pos_ = Vec2(x, y);//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
}

EnemyA::~EnemyA()
{}

void EnemyA::Update()
{
	if(isAlive_)
		Move();//敵の移動処理
}

void EnemyA::Draw()
{
	const int FONT_SIZE = 12;
	if (isAlive_) {
		DrawBox((int)pos_.x, (int)pos_.y,
			(int)(pos_.x + width_), (int)(pos_.y + height_), color_, TRUE);
		DrawBox((int)pos_.x, (int)pos_.y,
			(int)(pos_.x + width_), (int)(pos_.y + height_), GetColor(55, 55, 55), FALSE, 1);

		SetFontSize(FONT_SIZE);
		DrawFormatString((int)pos_.x - 3, (int)pos_.y - FONT_SIZE - 3, GetColor(0, 0, 0), name_.c_str());
	}
}

void EnemyA::Release()
{}

void EnemyA::Move()
{
	Vec2 moveVec[MAX_DIR]{
		Vec2(0, -speed_), // UP
		Vec2(0, speed_),  // DOWN
		Vec2(-speed_, 0), // LEFT
		Vec2(speed_, 0),  // RIGHT
		Vec2(0, 0)   // NONE
	};

	pos_ = pos_.AddVec(moveVec[dir_]);//下方向に移動
	if (moveTimer_ <= 0.0f)
	{
		dir_ = (DIR)GetRand(MAX_DIR - 1); // 0からMAX_DIR-1までのランダムな整数を取得
		moveTimer_ = MOVE_SPAN; // MOVE_SPAN秒ごとに方向を変える
	}
	//タイマー減らす処理
	moveTimer_ = moveTimer_ - GetDeltaTime();
	//if (pos_.x < 0) pos_.x = 0;
	//if (pos_.x > WIN_WIDTH - width_) 
	//	pos_.x = WIN_WIDTH - width_;
	//if (pos_.y < 0) pos_.y = 0;
	//if (pos_.y > WIN_HEIGHT - height_) 
	//	pos_.y = WIN_HEIGHT - height_;

	if (pos_.x<0 || pos_.x > WIN_WIDTH - width_ || pos_.y < 0
		|| pos_.y > WIN_HEIGHT - height_)
	{
		DIR reverseDir[MAX_DIR] = { DOWN, UP, RIGHT, LEFT, NONE };
		dir_ = reverseDir[dir_];
	}
}
