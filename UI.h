#pragma once
#include "Engine/GameObject.h"
#include "Engine/Text.h"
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

	int tutorialPhase_;
private:
	void DrawTutorialText(int tutorialIndex,int x, int y);
	Transform SetPicturePos(int x, int y);

	std::vector<int> hMetaPict_;
	std::vector<int> hClubPict_;
	std::vector<int> hTutorialPict_;
	Transform tHitMeta;
	Transform tArow;
	Transform tClub;
	int hArowPict_;
	float secondTimer_;
	float minuteTimer_;
	std::string clearText_;
	std::string turnText_;
	Text* pText_;
};

