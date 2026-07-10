#pragma once
#include "Engine/GameObject.h"
#include <vector>

class OutArea :
	public GameObject
{
public:
	OutArea(GameObject* parent);
	~OutArea();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	int GetModelHandle() const { return hModels_[stageModelNum_]; }
	void SetModelNum(int stageModelNum) { stageModelNum_ = stageModelNum; }
private:
	//int hModel_;
	std::vector<int> hModels_;
	int stageModelNum_;
};
