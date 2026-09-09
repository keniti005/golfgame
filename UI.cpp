#include "UI.h"
#include "Player.h"
#include "Goal.h"
#include "GolfClub.h"
#include "Data.h"
#include "Engine/Image.h"
#include "Engine/Global.h"

UI::UI(GameObject* parent)
	:GameObject(parent, "UI"),clearText_("GameClear"),turnText_("trun:"),
	hArowPict_(-1), secondTimer_(0.0f), minuteTimer_(0.0f), tutorialPhase_(0),hTimerPict_(-1), 
	hTurnPict_(-1), hTitlePict_(-1), hResultPict_(-1),hTextPict_(-1), hClearTextPict_(-1), hConfirmedPict_(-1),
	hNextSpacePict_(-1), sceneID_(SCENE_ID_TITLE), turns_(0), TitlePictPhase_(0), select_(NONE)
{
}

UI::~UI()
{
}

void UI::Initialize()
{
	hTitlePict_ = Image::Load("TitlePict.png");
	assert(hTitlePict_ >= 0);


	hMetaPict_.push_back(Image::Load("hitMeta.png"));
	hMetaPict_.push_back(Image::Load("hitMetaFrame.png"));
	for (int i = 0; i < hMetaPict_.size(); i++)
	{
		assert(hMetaPict_[i] >= 0);
	}

	hArowPict_ = (Image::Load("Arow.png"));
	assert(hArowPict_ >= 0);

	hClubPict_.push_back(Image::Load("ironClubUI.png"));
	hClubPict_.push_back(Image::Load("woodenClubUI.png"));
	hClubPict_.push_back(Image::Load("smallClubUI.png"));
	for (int i = 0; i < hClubPict_.size(); i++)
	{
		assert(hClubPict_[i] >= 0);
	}

	//チュートリアルのテキスト画像を読み込む
	std::vector<std::string> fileName = {
		"tutorialText_00.png",
		"tutorialText_01.png",
		"tutorialText_02.png",
		"tutorialText_03.png",
		"tutorialText_04.png",
		"tutorialText_05.png",
		"tutorialText_06.png",
		"tutorialText_07.png",
		"tutorialText_08.png",
		"tutorialText_09.png",
		"tutorialText_10.png",
		"tutorialText_11.png",
		"tutorialText_12.png",
		"tutorialText_13.png",
		"tutorialText_14.png"
	};
	for (int i = 0; i < fileName.size(); i++)
	{
		hTutorialPict_.push_back(Image::Load(fileName[i]));
		if (fileName[0] == "tutorialText_00.png");
		{
			hNextSpacePict_ = Image::Load(fileName[0]);
		}
	}

	for (int i = 0; i < hTutorialPict_.size(); i++)
	{
		assert(hTutorialPict_[i] >= 0);
	}

	hTurnPict_ = Image::Load("TurnText.png");
	assert(hTurnPict_ >= 0);
	hTimerPict_ = Image::Load("TimeText.png");
	assert(hTimerPict_ >= 0);
	hTextPict_ = Image::Load("Text.png");
	assert(hTextPict_ >= 0);
	hOperetionPict_ = Image::Load("operateKeybord.png");
	assert(hOperetionPict_ >= 0);
	hConfirmedPict_ = Image::Load("TutorialConfirmed.png");
	assert(hConfirmedPict_ >= 0);
	hClearTextPict_ = Image::Load("clearText.png");
	assert(hClearTextPict_ >= 0);


	//メータの位置
	tHitMeta.position_.x = 0.2f;
	tHitMeta.position_.y = 0.2f;
	tHitMeta.position_.z = 0.0f;
	//メータの矢印の位置
	tArow.position_.x = tHitMeta.position_.x + 0.11f;
	tArow.position_.y = tHitMeta.position_.y - 0.3f;
	tArow.position_.z = 0.0f;

	//クラブUIの位置
	tClub = SetPicturePos(1200, 50);

	tTimerText = SetPicturePos(200, 50);
	tTurnText = SetPicturePos(200, 100);

	timeNum_ = { 0,0,10,0,0 };//初期値は00:00
	turnNum_ = { 0,0 };//初期値は00

	hResultPict_ = Image::Load("ResultPict.png");
	assert(hResultPict_ >= 0);
}

void UI::Update()
{
	if (sceneID_ == SCENE_ID_PLAY)
	{
		Player* pPlayer = (Player*)FindObject("Player");
		Goal* pGoal = (Goal*)FindObject("Goal");
		float speed = 50.0f;
		float dt = deltaTime();
		/*パワー範囲
		赤	    0.44～0.5 4段階
		黄色    0.28～0.44 3段階
		緑	    0.1～0.28 2段階
		青	   -0.1～0.1 1段階
		*/
		//移動範囲-0.1～0.5(0.6の差)
		if (!(pPlayer->IsKeyRock()))
		{
			if (tArow.position_.y < 0.5f)
			{
				tArow.position_.y += 0.6f / speed;
			}
			else
			{
				tArow.position_.y = tHitMeta.position_.y - 0.3f;
			}
			float powerRange = tArow.position_.y;
			if (powerRange >= 0.44f)
			{
				pPlayer->SetRange(4);
			}
			else if (powerRange >= 0.28f && powerRange < 0.44f)
			{
				pPlayer->SetRange(3);
			}
			else if (powerRange >= 0.1f && powerRange < 0.28f)
			{
				pPlayer->SetRange(2);
			}
			else if (powerRange < 0.1f)
			{
				pPlayer->SetRange(1);
			}
		}
		if (!(pGoal->IsGoal()))
		{
			secondTimer_ += dt;
		}
		//OutputDebugStringA(("timer:" + std::to_string(secondTimer_) + "\n").c_str());
	}
}

void UI::Draw()
{
	Player* pPlayer = (Player*)FindObject("Player");
	Goal* pGoal = (Goal*)FindObject("Goal");
	GolfClub* pGolfClub = (GolfClub*)FindObject("GolfClub");
	Data* pData = (Data*)FindObject("Data");
	if (sceneID_ == SCENE_ID_TITLE)
	{
		if (TitlePictPhase_ == 0)
		{
			Transform tTitlePict = SetPicturePos(Direct3D::screenWidth_ / 2, Direct3D::screenHeight_ / 2);
			Image::SetTransform(hTitlePict_, tTitlePict);
			Image::Draw(hTitlePict_);
		}
		else if (TitlePictPhase_ == 1)
		{
			Transform tOperate = SetPicturePos(Direct3D::screenWidth_ / 2, Direct3D::screenHeight_ / 2);
			Image::SetTransform(hOperetionPict_, tOperate);
			Image::Draw(hOperetionPict_);
			Transform tNextSpace = SetPicturePos(Direct3D::screenWidth_ / 2, 650);
			Image::SetTransform(hNextSpacePict_, tNextSpace);
			Image::Draw(hNextSpacePict_);
		}
		else if (TitlePictPhase_ == 2)
		{
			Transform tConfirmed = SetPicturePos(Direct3D::screenWidth_ / 2, Direct3D::screenHeight_ / 2);
			Image::SetTransform(hConfirmedPict_, tConfirmed);
			Image::Draw(hConfirmedPict_);
			if (select_ == LEFT)
			{
				Transform tSelect = SetPicturePos(Direct3D::screenWidth_ / 2 - 30, Direct3D::screenHeight_ / 2 + 165);
				Image::SetTransform(hArowPict_, tSelect);
				Image::Draw(hArowPict_);
			}
			else if(select_ == RIGHT)
			{
				Transform tSelect = SetPicturePos(Direct3D::screenWidth_ / 2 + 320, Direct3D::screenHeight_ / 2 + 165);
				Image::SetTransform(hArowPict_, tSelect);
				Image::Draw(hArowPict_);
			}
		}
	}
	if (sceneID_ == SCENE_ID_PLAY)
	{
		int currentClub = pGolfClub->GetClub();//クラブの種類を取得

		if (pGoal->IsGoal())//ゲームクリアの文字表示
		{
			Transform tClearText = SetPicturePos(Direct3D::screenWidth_ / 2, 50);
			Image::SetTransform(hClearTextPict_, tClearText);
			Image::Draw(hClearTextPict_);
		}
		else if (!(pGoal->IsGoal()) && pPlayer->CameraMode() == PLAYER)
		{
			for (int i = 0; i < hMetaPict_.size(); i++)
			{
				if (!(pPlayer->IsShoot()) && !(pGolfClub->GetAnimStart()))
				{
					//パワーメータ
					Image::SetTransform(hMetaPict_[i], tHitMeta);
					Image::Draw(hMetaPict_[i]);
					//矢印
					Image::SetTransform(hArowPict_, tArow);
					Image::Draw(hArowPict_);
				}
			}
			//クラブの種類を表示
			Image::SetTransform(hClubPict_[currentClub], tClub);
			Image::Draw(hClubPict_[currentClub]);
		}

		if (!(pGoal->IsGoal()))
		{
			Image::SetTransform(hTimerPict_, tTimerText);//ターン数表示用のテキスト画像
			Image::Draw(hTimerPict_);
			Image::SetTransform(hTurnPict_, tTurnText);//ターン数表示用のテキスト画像
			Image::Draw(hTurnPict_);
			//60秒で1分に更新
			if (secondTimer_ > 60.0f)
			{
				minuteTimer_ += 1.0f;
				secondTimer_ = 0.0f;
			}
			//Image::SetTransform(hTextPict_, tNumberText);//タイマー表示用のテキスト画像
			//Image::SetRect(hTextPict_, 25 * 0, 0, 25, 32);
			//Image::Draw(hTextPict_);

			timeNum_[0] = ((int)minuteTimer_ / 10);//分の10の位
			timeNum_[1] = ((int)minuteTimer_ % 10);//分の1の位
			timeNum_[3] = ((int)secondTimer_ / 10);//秒の10の位
			timeNum_[4] = ((int)secondTimer_ % 10);//秒の1の位

			//timeNum_.push_back((int)minuteTimer_ / 10);//分の10の位
			//timeNum_.push_back((int)minuteTimer_ % 10);//分の1の位
			//timeNum_.push_back(10);//:(コロン)の位置
			//timeNum_.push_back((int)secondTimer_ / 10);//秒の10の位
			//timeNum_.push_back((int)secondTimer_ % 10);//秒の1の位

			for (int i = 0; i < timeNum_.size(); i++)//タイマーの表示
			{
				Transform tTimeNumber = SetPicturePos(250 + 25 * i, 50);
				Image::SetTransform(hTextPict_, tTimeNumber);
				Image::SetRect(hTextPict_, 25 * timeNum_[i], 0, 25, 32);
				Image::Draw(hTextPict_);
			}


			//turnNum_.push_back(turns_ / 10);//ターン数の10の位
			//turnNum_.push_back(turns_ % 10);//ターン数の1の位

			turnNum_[0] = ((turns_ / 10));//ターン数の10の位
			turnNum_[1] = ((turns_ % 10));//ターン数の1の位

			for (int i = 0; i < turnNum_.size(); i++)//ターン数の表示
			{
				Transform tTurnNumber = SetPicturePos(250 + 25 * i, 100);
				Image::SetTransform(hTextPict_, tTurnNumber);
				Image::SetRect(hTextPict_, 25 * turnNum_[i], 0, 25, 32);
				Image::Draw(hTextPict_);
			}
		}
		else
		{
			pData->ResultSave(minuteTimer_, secondTimer_, turns_);
		}

		if (pPlayer->IsShoot())//矢印の位置を初期化
		{
			tArow.position_.y = tHitMeta.position_.y - 0.3f;
		}

		if (pData->IsTutorialFlag() == true)
		{
			if (!(IsTutorialPhaseBoll()))
			{
				pPlayer->SetKeyRock(true);//チュートリアル中はキー操作をロックする
			}
			else
			{
				pPlayer->SetKeyRock(false);//ボールを打つ操作が可能なフェーズではキー操作をロックしない
			}

			if (tutorialPhase_ == 0)
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(1, 300, 200);
			}
			else if (tutorialPhase_ == 1)
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(2, 300, 200);
				DrawTutorialText(3, 300, 300);
			}
			else if (tutorialPhase_ == 2)//チュートリアルの3段階目　クラブの種類を変更する操作の説明
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(4, 300, 200);
				DrawTutorialText(5, 300, 400);
			}
			else if (tutorialPhase_ == 3)//チュートリアルの3段階目　ここでボールを打つ操作をする
			{
				DrawTutorialText(6, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(7, 300, 200);
			}
			else if (tutorialPhase_ == 4)//チュートリアルの4段階目　ステージを見下ろす操作をさせる
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(8, 300, 200);
				DrawTutorialText(9, 300, 300);

			}
			else if (tutorialPhase_ == 5)
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(10, 300, 200);
				DrawTutorialText(11, 300, 300);
			}
			else if (tutorialPhase_ == 6)
			{
				DrawTutorialText(0, Direct3D::screenWidth_ / 2, 600);
				DrawTutorialText(12, 300, 200);
			}
			else if (tutorialPhase_ == 7)
			{
				DrawTutorialText(13, 300, 200);
				DrawTutorialText(14, Direct3D::screenWidth_ / 2, 600);
			}
			else if (tutorialPhase_ == 8)//ここでチュートリアルは終了　初期化をしてゲームを開始する
			{
				minuteTimer_ = 0.0f;
				secondTimer_ = 0.0f;
				turns_ = 0;
				pPlayer->SetPosition(pData->GetPlayerSpawnPos().position_);
				pPlayer->SetKeyRock(false);
				pPlayer->SetCameraMode(PLAYER);
				pData->SetTutorialFlag(false);
			}
		}
	}
	else if (sceneID_ == SCENE_ID_RESULT)
	{
		Data* pData = (Data*)FindObject("Data");
		pData->ResultLoad(minuteTimer_, secondTimer_, turns_);
		timeNum_[0] = ((int)minuteTimer_ / 10);//分の10の位
		timeNum_[1] = ((int)minuteTimer_ % 10);//分の1の位
		timeNum_[3] = ((int)secondTimer_ / 10);//秒の10の位
		timeNum_[4] = ((int)secondTimer_ % 10);//秒の1の位

		turnNum_[0] = turns_ / 10;//ターン数の10の位
		turnNum_[1] = turns_ % 10;//ターン数の1の位

		Transform tResultPict = SetPicturePos(Direct3D::screenWidth_ / 2, Direct3D::screenHeight_ / 2);
		Image::SetTransform(hResultPict_, tResultPict);
		Image::Draw(hResultPict_);

		Transform tResultTimer = SetPicturePos(Direct3D::screenWidth_ / 2, 200);
		Image::SetTransform(hTimerPict_, tResultTimer);
		Image::Draw(hTimerPict_);

		Transform tResultTurn = SetPicturePos(Direct3D::screenWidth_ / 2, 300);
		Image::SetTransform(hTurnPict_, tResultTurn);
		Image::Draw(hTurnPict_);

		for (int i = 0;i < timeNum_.size();i++)
		{
			Transform tTimer = SetPicturePos(Direct3D::screenWidth_ / 2 + 50 + 25 * i, 200);
			Image::SetTransform(hTextPict_, tTimer);
			Image::SetRect(hTextPict_, 25 * timeNum_[i], 0, 25, 32);
			Image::Draw(hTextPict_);
		}
		for (int i = 0;i < turnNum_.size();i++)
		{
			Transform tTurn = SetPicturePos(Direct3D::screenWidth_ / 2 + 50 + 25 * i, 300);
			Image::SetTransform(hTextPict_, tTurn);
			Image::SetRect(hTextPict_, 25 * turnNum_[i], 0, 25, 32);
			Image::Draw(hTextPict_);
		}
	}
}

void UI::DrawTutorialText(int textPictIndex, int x, int y)
{
	if (textPictIndex < 0 || textPictIndex >= hTutorialPict_.size())
	{
		return;
	}

	Transform tTutorial = SetPicturePos(x, y);
	Image::SetTransform(hTutorialPict_[textPictIndex], tTutorial);
	Image::Draw(hTutorialPict_[textPictIndex]);
}

Transform UI::SetPicturePos(int x, int y)
{
	//Textクラスからの計算
	float px, py;

	px = (float)(x - Direct3D::screenWidth_ / 2);
	py = (float)(-y + Direct3D::screenHeight_ / 2);	//Y軸は+-反転

	px /= (float)(Direct3D::screenWidth_ / 2.0f);
	py /= (float)(Direct3D::screenHeight_ / 2.0f);

	Transform tmpTransform;
	tmpTransform.position_.x = px;
	tmpTransform.position_.y = py;
	tmpTransform.position_.z = 0.0f;

	return tmpTransform;
}

void UI::Release()
{
}
