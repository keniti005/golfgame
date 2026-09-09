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

	void SetTutorialFlag(bool flag) { tutorialFlag_ = flag; }//trueで表示中する,falseで非表示
	bool IsTutorialFlag() const { return tutorialFlag_; }

	void playerSpawnPos(Transform pos) { tPlayerSpawnPos_ = pos; }
	Transform GetPlayerSpawnPos() const { return tPlayerSpawnPos_; }
private:
	int stageDataNum_;
	int stageDataMaxNum_;
	Transform tPlayerSpawnPos_;//プレイヤーの初期スポーン位置

	float timeData_;
	int turnData_;
	bool tutorialFlag_;
};