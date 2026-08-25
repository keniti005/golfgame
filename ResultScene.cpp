#include "ResultScene.h"
#include "Player.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"
#include "Engine/Image.h"
#include "UI.h"
#include "Data.h"
#include <string>

//コンストラクタ
ResultScene::ResultScene(GameObject* parent)
	: GameObject(parent, "ResultScene"), pText_(nullptr)
{
}

//初期化
void ResultScene::Initialize()
{
	pText_ = new Text();
	pText_->Initialize();
}

//更新
void ResultScene::Update()
{
	SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
	Data* data = (Data*)FindObject("Data");
	if (Input::IsKey(DIK_T))
	{
		sceneManager->ChangeScene(SCENE_ID_TITLE);
	}
	if (Input::IsKey(DIK_SPACE))
	{
		sceneManager->ChangeScene(SCENE_ID_PLAY);
		data->NextStage();
	}
}

//描画
void ResultScene::Draw()
{
	UI* pUI = (UI*)FindObject("UI");
	transform_ = pUI->SetPicturePos(Direct3D::screenWidth_ / 2.0f, Direct3D::screenHeight_ / 2.0f);
	Image::SetTransform(Image::Load("ResultPict.png"), transform_);
	Image::Draw(Image::Load("ResultPict.png"));

	//Player* pPlayer = (Player*)FindObject("Player");
	//std::string resultString = ("Push SPACE Title");
	//std::string turnsStirng = ("turnsNum:");
	//std::string turnsStirng = ("turnsNum:" + std::to_string(pPlayer->Getturns()));
	//pText_->Draw(64, 64, "ResultScene");
	//pText_->Draw((1280 / 2.0f) - resultString.size() * 16 / 2.0f, (720 / 2.0f), resultString.c_str());
	//pText_->Draw((1280 / 2.0f) - turnsStirng.size() * 16 / 2.0f, (720 / 2.0f)- 16 * 2, turnsStirng.c_str());
}

//開放
void ResultScene::Release()
{
}
