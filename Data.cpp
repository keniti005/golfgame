#include "Data.h"

Data::Data(GameObject* parent)
	: GameObject(parent,"Data"), stageDataNum_(0), stageDataMaxNum_(0), timeData_(0), turnData_(0)
{
}

Data::~Data()
{
}

void Data::Initialize()
{
}

void Data::Update()
{
}

void Data::Draw()
{
}

void Data::Release()
{
}

void Data::StageNumSave(int Index)
{
	stageDataNum_ = Index;
}

void Data::SetMaxStage(int Index)
{
	stageDataMaxNum_ = Index;
}

void Data::NextStage()
{
	if (stageDataNum_ >= stageDataMaxNum_)
	{
		return;
	}
	stageDataNum_++;
}

int Data::StageLoad()
{
	return stageDataNum_;
}

void Data::ResultSave(float time, int turn)
{
	timeData_ = time;
	turnData_ = turn;
}

void Data::ResultLoad(float time, int turn)
{
	time = timeData_;
	turn = turnData_;
}
