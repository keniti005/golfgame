#pragma once
#include "Engine/GameObject.h"
#include "Engine/SceneManager.h"
#include <vector>
#include <string>

enum SELECT
{
	NONE = 0,
	RIGHT,
	LEFT,
	MAX_SELECT
};

class UI :
    public GameObject
{
public:
    UI(GameObject* parent);
    ~UI();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	Transform SetPicturePos(int x, int y);
	void SetSceneFlag(SCENE_ID sceneID) { sceneID_ = sceneID; }
	void AddTurns() { turns_++; }

	void SetTutorialPhase(int phase) { tutorialPhase_ = phase; }
	int GetTutorialPhase() const { return tutorialPhase_; }
	void SetTitlePictPhase(int phase) { TitlePictPhase_ = phase; }
	int GetTitlePictPhase() const { return TitlePictPhase_; }
	//void SetTutorialPlayConfirmed(bool confirmed) { isTutorialPlayConfirmed_ = confirmed; }//はいでture、いいえでfalseの選択
	//bool IsTutorialPlayConfirmed() const { return isTutorialPlayConfirmed_; }
	void SetSelect(SELECT select) { select_ = select; }//はいでLEFT、いいえでRIGHTの選択
	SELECT GetSelect() const { return select_; }

	bool IsTutorialPhaseClub() const { return (tutorialPhase_ == 2 || tutorialPhase_ == 3); }//クラブの種類変更の操作が可能なフェーズ
	bool IsTutorialPhaseBoll() const { return tutorialPhase_ == 3; }//ボールの打つ操作が可能なフェーズ
	bool IsTutorialPhaseCamera() const { return (tutorialPhase_ == 4 || tutorialPhase_ == 5 || tutorialPhase_ == 6); }//カメラの視点変更操作が可能なフェーズ

private:
	void DrawTutorialText(int tutorialIndex,int x, int y);

	std::vector<int> timeNum_;
	std::vector<int> turnNum_;

	std::vector<int> hMetaPict_;
	std::vector<int> hClubPict_;
	std::vector<int> hTutorialPict_;
	Transform tHitMeta;
	Transform tArow;
	Transform tClub;
	Transform tTimerText;
	Transform tTurnText;
	int hArowPict_;
	int hTextPict_;
	int hTurnPict_;
	int hTimerPict_;
	int hTitlePict_;
	int hResultPict_;
	int hOperetionPict_;
	int hClearTextPict_;
	int hConfirmedPict_;
	int hNextSpacePict_;

	float secondTimer_;
	float minuteTimer_;
	int turns_;
	int tutorialPhase_;
	int TitlePictPhase_;//タイトルシーンの表示する管理用変数
	//bool isTutorialPlayConfirmed_;//tureではい、falseでいいえの選択
	SELECT select_;

	std::string clearText_;
	std::string turnText_;
	SCENE_ID sceneID_;
};

