#pragma once
#include "Engine/GameObject.h"
#include "Engine/Text.h"
#include "Engine/SceneManager.h"
#include <vector>
#include <string>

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
	int hResultTimer_;
	int hResultTurn_;

	float secondTimer_;
	float minuteTimer_;
	int turns_;
	int tutorialPhase_;
	std::string clearText_;
	std::string turnText_;
	Text* pText_;
	SCENE_ID sceneID_;
};

