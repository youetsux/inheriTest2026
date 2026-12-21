#include "DxLib.h"
#include "globals.h"
#include "input.h"
#include "Player.h"
#include "EnemyA.h"
#include "EnemyB.h"
#include "Beam.h"
#include <list>
#include "Hanabe.h"

namespace
{
	const int BGCOLOR[3] = {192, 163, 202}; // 背景色{ 255, 250, 205 }; // 背景色
	//const int BGCOLOR[3] = { 0, 0, 0 }; // 背景色{ 255, 250, 205 }; // 背景色

	int crrTime;
	int prevTime;
	//Player* player = nullptr;
	//EnemyA* enemyA = nullptr;
	//std::vector<EnemyA*> enemies;//敵の配列
	std::list<CharaBase*> objList; //オブジェクトのリスト

}

void BeamVSEnemyA();
void BeamVSEnemyB();
void BeamVSEnemyA()
{
	//BeamとEnemyAの当たり判定
	std::vector<Beam*> beams;
	Player* p = nullptr;
	for (auto& elm : objList)
	{	
		if(elm == nullptr)
			continue;
		if (elm->GetTypeName() == "Player")
		{	
			p = (Player*)(elm);
			beams = p->GetBeams();
			break;
		}
	}
	
	if (p == nullptr)
		return;
	for (auto& beam : beams)
	{
		if (beam != nullptr && beam->IsAlive())
		{
			for (auto& elm : objList)
			{
				if(elm == nullptr || elm->IsAlive() == false)
					continue;
				if (elm->GetTypeName() == "EnemyA")
				{
					Vec2 enemyCenter=
						Vec2(elm->GetX() + elm->GetWidth() / 2.0f,
							elm->GetY() + elm->GetHeight() / 2.0f);
					Vec2 beamCenter = Vec2(beam->GetX() + beam->GetWidth() / 2.0f,
						                   beam->GetY());
					Vec2 diff = Vec2(enemyCenter.x - beamCenter.x, enemyCenter.y - beamCenter.y);
					float distance = diff.Length();
					if (distance < 16.0f)
					{
						objList.push_back(
							new Hanabe(enemyCenter)
						);
						elm->Dead();
						beam->Dead();
					}
				}
			}
		}
	}
}
void BeamVSEnemyB()
{
	//BeamとEnemyAの当たり判定
	std::vector<Beam*> beams;
	Player* p = nullptr;
	for (auto& elm : objList)
	{
		if (elm == nullptr)
			continue;
		if (elm->GetTypeName() == "Player")
		{
			p = (Player*)(elm);
			beams = p->GetBeams();
			break;
		}
	}

	if (p == nullptr)
		return;
	for (auto& beam : beams)
	{
		if (beam != nullptr && beam->IsAlive())
		{
			for (auto& elm : objList)
			{
				if (elm == nullptr || elm->IsAlive() == false)
					continue;
				if (elm->GetTypeName() == "EnemyB")
				{
					Vec2 enemyCenter =
	 					Vec2(elm->GetX() + elm->GetWidth() / 2.0f,
							elm->GetY() + elm->GetHeight() / 2.0f);
					Vec2 beamCenter = Vec2(beam->GetX() + beam->GetWidth() / 2.0f,
						beam->GetY());
					Vec2 diff = Vec2(enemyCenter.x - beamCenter.x, enemyCenter.y - beamCenter.y);
					float distance = diff.Length();
					if (distance < 16.0f)
					{		
						objList.push_back(
							new Hanabe(enemyCenter)
						);
						elm->Dead();
						beam->Dead();

					}
				}
			}
		}
	}

}
//関数のプロトタイプ宣言 これがないと書いた順番でしか呼び出せないよ
void Init();  //Initialize 初期化
void Update(); //ゲームの１フレームの更新処理
void Draw();   //ゲームの１フレームの描画処理
void Release();//ゲームの終了処理（いろんなメモリとかオブジェクトの解放）
//void MyGame(); //1フレームのゲーム処理（Update+Draw）

float gDeltaTime = 0.0f; // フレーム間の時間差

void DxInit()
{
	ChangeWindowMode(true);
	SetWindowSizeChangeEnableFlag(false, false);
	SetMainWindowText("TITLE");
	SetGraphMode(WIN_WIDTH, WIN_HEIGHT, 32);
	SetWindowSizeExtendRate(1.0);
	SetBackgroundColor(BGCOLOR[0],BGCOLOR[1],BGCOLOR[2]);

	// ＤＸライブラリ初期化処理
	if (DxLib_Init() == -1)
	{
		DxLib_End();
	}

	SetDrawScreen(DX_SCREEN_BACK);
}

//void MyGame()
//{
//
//	DrawFormatString(100, 100, GetColor(0, 0, 0), "ウィンドウのテスト");
//	static int timer = 0;
//	timer++;
//	DrawFormatString(100, 150, GetColor(0, 0, 0), "%010d", timer);
//}



int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	DxInit();
	crrTime = GetNowCount();
	prevTime = GetNowCount();
	Init();

	while (true)
	{
		ClearDrawScreen();
		Input::KeyStateUpdate(); // キー入力の状態を更新

		crrTime = GetNowCount(); // 現在の時間を取得
		// 前回の時間との差分を計算
		float deltaTime = (crrTime - prevTime) / 1000.0f; // 秒単位に変換
		gDeltaTime = deltaTime; // グローバル変数に保存

		//ここにやりたい処理を書く Mygame()=Update+Draw
		Update();
		Draw();

		ScreenFlip();
		WaitTimer(16);

		prevTime = crrTime; // 現在の時間を前回の時間として保存

		if (ProcessMessage() == -1)
			break;
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1)
			break;
	}

	Release(); //解放処理
	DxLib_End();
	return 0;
}

void Init()
{
	const int ENEMY_COUNT = 15; // 敵の数
	//Player* player = new Player(); //引数なしのコンストラクタを呼び出す
	//enemyA = new EnemyA(Vec2(100, 100)); //引数ありのコ??ストラクタを呼び出す
	objList.push_back(new Player("Player"));
	for (int i = 0; i < ENEMY_COUNT; ++i)
	{
		EnemyA* enemy = new EnemyA("EnemyA");
		enemy->SetName("EnemyA" + std::to_string(i + 1));
		objList.push_back(enemy);
	}
	for (int i = 0; i < ENEMY_COUNT; ++i)
	{
		EnemyB* enemy = new EnemyB("EnemyB");
		enemy->SetName("EnemyB" + std::to_string(i + 1));
		objList.push_back(enemy);
	}

	//objList
	//	│
	//	├─ CharaBase* ──→ Player
	//	├─ CharaBase* ──→ EnemyA
	//	├─ CharaBase* ──→ EnemyA
	//	├─ CharaBase* ──→ EnemyB
	//	└─ CharaBase* ──→ EnemyB
	//for (auto& elm : objList)
	//{
	//	if (elm->GetTypeName() == "Player")
	//	{
	//		// playerに対する処理
	//		int a = 0;
	//		a++;
	//	}
	//}
}

void Update()
{

	for(auto& elm: objList)
	{
		if (elm)
		{
			elm->Update();
		}
	}
	//if (player)
	//{
	//	player->Update();
	//}
	//for (int i = 0; i < enemies.size(); ++i)
	//{
	//	if (enemies[i])
	//	{
	//		enemies[i]->Update();
	//	}
	//}
	//for (auto& itr : enemies)
	//{
	//	if (itr)
	//	{
	//		itr->Update();
	//	}
	//}
	//if (enemyA)
	//{
	//	enemyA->Update();
	//}
	BeamVSEnemyA();
	BeamVSEnemyB();

	for (auto& elm : objList)
	{
		if (elm && elm->IsAlive() == false)
		{
			delete elm;
			elm = nullptr;
		}
	}
}

void Draw()
{
	for (auto& elm : objList)
	{
		if (elm)
		{
			elm->Draw();
		}
	}
	//if (player)
	//{
	//	player->Draw();
	//}
	////if (enemyA)
	////{
	////	enemyA->Draw();
	////}
	////for (int i = 0; i < enemies.size(); ++i)
	////{
	////	if (enemies[i])
	////	{
	////		enemies[i]->Draw();
	////	}
	////}
	//for (auto& enemy : enemies)
	//{
	//	if (enemy)
	//	{
	//		enemy->Draw();
	//	}
	//}
}

void Release()
{
	//if (player) {
	//	delete player;
	//	player = nullptr;
	//}
	//if (enemyA)
	//{
	//	delete enemyA;
	//	enemyA = nullptr;
	//}
}

