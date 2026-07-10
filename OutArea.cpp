#include "OutArea.h"
#include "Engine/Model.h"
#include <string>

OutArea::OutArea(GameObject* parent)
	:GameObject(parent, "OutArea"), stageModelNum_(0)
{
}

OutArea::~OutArea()
{
}

void OutArea::Initialize()
{
	transform_.scale_.x = 1.0f;
	transform_.scale_.y = 1.0f;
	transform_.scale_.z = 1.0f;
	std::vector<std::string> fileName =
	{
		"tyutrialOutGround.fbx",
		"outGround.fbx"
	};
	for (int i = 0; i < fileName.size(); i++)
	{
		hModels_.push_back(Model::Load(fileName[i]));
		assert(hModels_[i] >= 0);
	}
	//hModel_ = Model::Load("outGround.fbx");
	//hModel_ = Model::Load("tyutrialOutGround.fbx");
	//assert(hModel_ >= 0);
}

void OutArea::Update()
{
}

void OutArea::Draw()
{
	//Model::SetTransform(hModel_, transform_);
	//Model::Draw(hModel_);
	Model::SetTransform(hModels_[stageModelNum_], transform_);
	Model::Draw(hModels_[stageModelNum_]);
}

void OutArea::Release()
{
}
