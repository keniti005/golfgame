#pragma once
#include "Engine/GameObject.h"
#include <vector>
#include "Data.h"

class Stage :
    public GameObject
{
public:
    Stage(GameObject* parent);
    ~Stage();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    int GetModelHandle() const { return hModels_[stageNum_]; }
	int GetCsvWidth() const { return csvWidth_; }
	int GetCsvHeight() const { return csvHeight_; }
private:
    Data* data_;
    int stageNum_;
    std::vector<int> hModels_;
    int hModel_;
	int csvWidth_;
	int csvHeight_;
};

