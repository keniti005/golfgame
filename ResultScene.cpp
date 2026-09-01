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
	: GameObject(parent, "ResultScene")
{
}

//初期化
void ResultScene::Initialize()
{
	Instantiate<UI>(this);
	UI* pUI = (UI*)FindObject("UI");
	pUI->SetSceneFlag(SCENE_ID_RESULT);
}

//更新
void ResultScene::Update()
{
	SceneManager* sceneManager = (SceneManager*)FindObject("SceneManager");
	Data* pData = (Data*)FindObject("Data");
	if (Input::IsKey(DIK_T))
	{
		sceneManager->ChangeScene(SCENE_ID_TITLE);
	}
	if (Input::IsKey(DIK_SPACE))
	{
		sceneManager->ChangeScene(SCENE_ID_PLAY);
		pData->NextStage();
	}
}

//描画
void ResultScene::Draw()
{
}

//開放
void ResultScene::Release()
{
}
