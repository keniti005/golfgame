#include "Stage.h"
#include "Engine/Model.h"
#include "Player.h"
#include "Tree.h"
#include "LakeArea.h"
#include "SandArea.h"
#include "OutArea.h"
#include "Goal.h"
#include "Engine/CsvReader.h"
#include <string>

Stage::Stage(GameObject* parent)
	:GameObject(parent, "Stage"), hModel_(-1), stageNum_(0), data_(nullptr)
{
}

Stage::~Stage()
{
}

void Stage::Initialize()
{
	data_ = (Data*)FindObject("Data");
	if (data_ != nullptr)
	{
		stageNum_ = data_->StageLoad();
	}

	transform_.scale_.x = 1.0f;
	transform_.scale_.y = 1.0f;
	transform_.scale_.z = 1.0f;
	std::vector<std::string> stageFileName =
	{
		"tyutrialGround.fbx",
		"ground.fbx"
	};
	for (int i = 0; i < stageFileName.size();i++)
	{
		hModels_.push_back(Model::Load(stageFileName[i]));
		assert(hModels_[i] >= 0);
	}

	std::vector<std::string> stageCsvFileName =
	{
		"Stage00.csv",
		"Stage01.csv"
	};
	//hModel_ = Model::Load("ground.fbx");
	//hModel_ = Model::Load("tyutrialGround.fbx");
	//assert(hModel_ >= 0);
	CsvReader csv;
	csv.Load(stageCsvFileName[stageNum_]);
	const int COLUMN = csv.GetWidth();
	const int ROW = csv.GetHeight();
	for (int cy = 0; cy < ROW; cy++)
	{
		for (int cx = 0; cx < COLUMN; cx++)
		{
			if (csv.GetValue(cx, cy) == 11)//プレイヤー
			{
				Player* player = Instantiate<Player>(this);
				Transform tPlayerPos;
				tPlayerPos.position_.x = (10.0f * cx + player->GetScale().x);
				tPlayerPos.position_.y = 0.0f;
				tPlayerPos.position_.z = -(10.0f * cy + player->GetScale().z);
				player->SetPosition(tPlayerPos.position_);
				Data* pData = (Data*)FindObject("Data");
				pData->playerSpawnPos(tPlayerPos);
			}
			else if (csv.GetValue(cx, cy) == 1)
			{
				Tree* tree = Instantiate<Tree>(this);
				Transform tTreePos;
				tTreePos.position_.x = (10.0f * cx + tree->GetScale().x);
				tTreePos.position_.y = 0.0f;
				tTreePos.position_.z = -(10.0f * cy + tree->GetScale().z);
				RayCastData data;
				float rayStart = 20.0f;
				data.start = tTreePos.position_;//レイの発射位置
				data.start.y = rayStart;
				data.dir = XMFLOAT3(0, -1, 0);//レイの方向
				Model::RayCast(hModels_[stageNum_], &data);//レイを発射

				//レイが当たったら
				if (data.hit)
				{
					//その分位置を下げる
					tTreePos.position_.y = -data.dist + data.start.y;
				}
				tree->SetPosition(tTreePos.position_);
			}
			else if (csv.GetValue(cx, cy) == 10)
			{
				Goal* goal = Instantiate<Goal>(this);
				float gposX = (10.0f * cx + goal->GetScale().x);
				float gposZ = -(10.0f * cy + goal->GetScale().z);
				goal->SetPosition(gposX, 0.0f, gposZ);
			}
			else if (csv.GetValue(cx, cy) == 21)
			{
				LakeArea* lakeArea = Instantiate<LakeArea>(this);
				Transform tLakePos;
				tLakePos.position_.x = (10.0f * cx + lakeArea->GetScale().x);
				tLakePos.position_.y = 0.3f;
				tLakePos.position_.z = -(10.0f * cy + lakeArea->GetScale().z);
				lakeArea->SetPosition(tLakePos.position_);
			}
			else if (csv.GetValue(cx, cy) == 22)
			{
				SandArea* sandArea = Instantiate<SandArea>(this);
				Transform tSandPos;
				tSandPos.position_.x = (10.0f * cx + sandArea->GetScale().x);
				tSandPos.position_.y = 0.3f;
				tSandPos.position_.z = -(10.0f * cy + sandArea->GetScale().z);
				sandArea->SetPosition(tSandPos.position_);	
			}
		}
	}
	OutArea* outArea = Instantiate<OutArea>(this);
	outArea->SetModelNum(stageNum_);
	//Instantiate<OutArea>(this);
	csvWidth_ = COLUMN;
	csvHeight_ = ROW;
	data_->SetMaxStage(hModels_.size() - 1);
}

void Stage::Update()
{
}

void Stage::Draw()
{
	Model::SetTransform(hModels_[stageNum_], transform_);
	Model::Draw(hModels_[stageNum_]);
	//Model::SetTransform(hModel_, transform_);
	//Model::Draw(hModel_);
}

void Stage::Release()
{
	if (data_ != nullptr)
	{
		data_->StageNumSave(stageNum_);
	}
}
