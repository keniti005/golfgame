#pragma once
#include "Engine/GameObject.h"

class Data : 
	public GameObject
{
public:
	Data(GameObject* parent);
	~Data();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	void StageNumSave(int Index);
	void SetMaxStage(int Index);
	void NextStage();
	int StageLoad();

	void ResultSave(float minuteTime, float secondTime, int turn);
	void ResultLoad(float& minuteTime, float& secondTime, int& turn);
private:
	int stageDataNum_;
	int stageDataMaxNum_;

	float timeData_;
	int turnData_;
	bool tutorialFlag_;
};