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
	void StageNextLoad(int Index);

	void ResultSave(float time, int turn);
	void ResultLoad(float time, int turn);
private:
	int stageDataNum_;

	float timeData_;
	int turnData_;
};