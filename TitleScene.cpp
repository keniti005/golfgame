#include "TitleScene.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"
#include "Engine/Image.h"
#include "UI.h"
#include "Data.h"
#include <string>

//コンストラクタ
TitleScene::TitleScene(GameObject * parent)
	: GameObject(parent, "TitleScene"), titlePictPhase_(0)
{
}

//初期化
void TitleScene::Initialize()
{
	Instantiate<UI>(this);
	UI* pUI = (UI*)FindObject("UI");
	pUI->SetSceneFlag(SCENE_ID_TITLE);
	pUI->SetTitlePictPhase(0);
}

//更新
void TitleScene::Update()
{
	Data* pData = (Data*)FindObject("Data");
	UI* pUI = (UI*)FindObject("UI");
	if (Input::IsKeyDown(DIK_SPACE))
	{
		if (pUI->GetSelect() == LEFT)
		{
			SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
			sceneManager->ChangeScene(SCENE_ID_PLAY);
			pData->StageNumSave(0);
			pData->SetTutorialFlag(true);
		}
		else if (pUI->GetSelect() == RIGHT)
		{
			SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
			sceneManager->ChangeScene(SCENE_ID_PLAY);
			pData->StageNumSave(0);
			pData->SetTutorialFlag(false);
		}
		if (pUI->GetTitlePictPhase() < 2)
		{
			titlePictPhase_++;
			pUI->SetTitlePictPhase(titlePictPhase_);
		}
	}
	if (Input::IsKeyDown(DIK_RIGHT) && pUI->GetTitlePictPhase() == 2)
	{
		pUI->SetSelect(RIGHT);
	}
	if (Input::IsKeyDown(DIK_LEFT) && pUI->GetTitlePictPhase() == 2)
	{
		pUI->SetSelect(LEFT);
	}

	//if(Input::IsKeyDown(DIK_T))
	//{
	//	SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
	//	sceneManager->ChangeScene(SCENE_ID_PLAY);
	//	pData->SetTutorialFlag(true);
	//}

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
