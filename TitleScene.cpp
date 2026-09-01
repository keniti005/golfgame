#include "TitleScene.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"
#include "Engine/Image.h"
#include "UI.h"
#include "Data.h"
#include <string>

//コンストラクタ
TitleScene::TitleScene(GameObject * parent)
	: GameObject(parent, "TitleScene")
{
}

//初期化
void TitleScene::Initialize()
{
	Instantiate<UI>(this);
	UI* pUI = (UI*)FindObject("UI");
	pUI->SetSceneFlag(SCENE_ID_TITLE);
}

//更新
void TitleScene::Update()
{
	Data* pData = (Data*)FindObject("Data");
	if (Input::IsKeyDown(DIK_SPACE))
	{
		SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
		sceneManager->ChangeScene(SCENE_ID_PLAY);
		pData->StageNumSave(0);
	}
	if(Input::IsKeyDown(DIK_T))
	{
		SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
		sceneManager->ChangeScene(SCENE_ID_PLAY);
		pData->SetTutorialFlag(true);
	}
}

//描画
void TitleScene::Draw()
{
	//UI* pUI = (UI*)FindObject("UI");
	//transform_ = pUI->SetPicturePos(Direct3D::screenWidth_ / 2.0f, Direct3D::screenHeight_ / 2.0f);
	//Image::SetTransform(Image::Load("TitlePict.png"),transform_);
	//Image::Draw(Image::Load("TitlePict.png"));
	//std::string startString = ("Push SPACE Start");
	//pText_->Draw(64, 64, "TitleScene");
	//pText_->Draw((1280 / 2.0f) - startString.size() * 16 / 2.0f, (720 / 2.0f), startString.c_str());
}

//開放
void TitleScene::Release()
{
}
