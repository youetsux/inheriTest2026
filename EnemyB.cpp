#include "EnemyB.h"
#include <DxLib.h>
#include "globals.h"

namespace {
	const unsigned int ENEMY_COLOR = GetColor(74, 93, 35);
	const float CENTER_X = WIN_WIDTH / 2.0f;
	const float TOP_Y = 50.0f;
	const float ENEMY_SPEED = 3.0f; // enemyの移動速度
	const int ENEMY_WIDTH = 32; // enemyの幅
	const int ENEMY_HEIGHT = 32; // enemyの高さ
	const std::string ENEMY_NAME = "EnemyB";
	const float MOVE_SPAN = 1.0;// 方向を変えるまでの時間（秒）
}


EnemyB::EnemyB(std::string typeName)
	:CharaBase(typeName), name_(ENEMY_NAME),
	color_(ENEMY_COLOR), moveTimer_(MOVE_SPAN)
{
	pos_ = Vec2(CENTER_X, TOP_Y);//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
}

EnemyB::EnemyB(Vec2 pos, std::string typeName)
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

EnemyB::EnemyB(float x, float y, std::string typeName)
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

EnemyB::~EnemyB()
{}

void EnemyB::Update()
{
	Move();
}

void EnemyB::Draw()
{
	DrawEnemy(dir_);
	const int FONT_SIZE = 12;
	DrawBox((int)pos_.x, (int)pos_.y,
		(int)(pos_.x + width_), (int)(pos_.y + height_), GetColor(55, 55, 55), FALSE, 1);

	SetFontSize(FONT_SIZE);
	DrawFormatString((int)pos_.x - 3, (int)pos_.y - FONT_SIZE - 3, GetColor(0, 0, 0), name_.c_str());
}

void EnemyB::Release()
{}

void EnemyB::DrawEnemy(DIR dir)
{
	Vec2 rectPos[4] = {
		Vec2(pos_.x, pos_.y), // 左上
		Vec2(pos_.x + width_, pos_.y), // 右上
		Vec2(pos_.x + width_, pos_.y + height_), // 右下
		Vec2(pos_.x, pos_.y + height_) // 左下
	};
	Vec2 trianglePos[3];
	if(dir_ == DIR::UP)
	{
		trianglePos[0] = rectPos[2]; // 左下
		trianglePos[1] = rectPos[3]; // 右下
		trianglePos[2] = Vec2(pos_.x + width_ / 2.0f, pos_.y); // 上の頂点
	}
	else if (dir_ == DIR::DOWN)
	{
		trianglePos[0] = rectPos[0]; // 左上
		trianglePos[1] = rectPos[1]; // 右上
		trianglePos[2] = Vec2(pos_.x + width_ / 2.0f, pos_.y + height_); // 下の頂点
	}
	else if (dir_ == DIR::LEFT)
	{
		trianglePos[0] = rectPos[1]; // 左上
		trianglePos[1] = rectPos[2]; // 左下
		trianglePos[2] = Vec2(pos_.x, pos_.y + height_ / 2.0f); // 左の頂点
	}
	else if (dir_ == DIR::RIGHT)
	{
		trianglePos[0] = rectPos[0]; // 右上
		trianglePos[1] = rectPos[3]; // 右下
		trianglePos[2] = Vec2(pos_.x + width_, pos_.y + height_ / 2.0f); // 右の頂点
	}

	DrawTriangle(
		(int)trianglePos[0].x, (int)trianglePos[0].y,
		(int)trianglePos[1].x, (int)trianglePos[1].y,
		(int)trianglePos[2].x, (int)trianglePos[2].y,
		color_, TRUE);
}

void EnemyB::Move()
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


	if (pos_.x<0 || pos_.x > WIN_WIDTH - width_ || pos_.y < 0
		|| pos_.y > WIN_HEIGHT - height_)
	{
		DIR reverseDir[MAX_DIR] = { DOWN, UP, RIGHT, LEFT, NONE };
		dir_ = reverseDir[dir_];
	}
}
