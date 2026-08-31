#pragma once
#include "Engine/GameObject.h"
#include <vector>

class Goal :
    public GameObject
{
public:
    Goal(GameObject* parent);
    ~Goal();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* pTarget) override;
    int GetModelHandle();
    bool IsGoal() { return isGoal_; }

	bool SetGoalFlag(bool flag) { isGoal_ = flag; return isGoal_; }//ゴールフラグをセットする（デバッグ用）
private:
    std::vector<int> hModels_;
    std::vector<std::string> fileName_;
    bool isGoal_;//ゴールしたか
};

