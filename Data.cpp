#include "Data.h"

Data::Data(GameObject* parent)
	: GameObject(parent,"Data"), stageDataNum_(0), timeData_(0), turnData_(0)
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

void Data::StageNextLoad(int Index)
{
	Index = stageDataNum_ + 1;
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
