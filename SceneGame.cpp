#include "SceneGame.h"
#include "Screen.h"
#include "Input.h"
#include"Time.h"
#include "Node.h"
#include "Actor.h"
#include"ImageLoader.h"
#include "DxLib.h"

#include"Puyo.h"
#include"Stage.h"
#include"Player.h"

// 初期化
void SceneGame::Initialize()
{
	for (auto image : ImagePreload)
	{
		ImageLoader::GetInstance()->Load(image);
	}

	// ルート
	m_rootNode = new Node();

	// 背景
	m_rootNode->AddChild(new Actor("Background", "game.png", Screen::Center));

	// アクターレイヤー
	Node* actorLayer = new Node();
	m_rootNode->AddChild(actorLayer);

	// UIレイヤー
	Node* uiLayer = new Node();
	m_rootNode->AddChild(uiLayer);

	// 盤面
	m_stage = new Stage();
	actorLayer->AddChild(m_stage);

	// プレイヤー
	m_player = new Player(m_stage);
	actorLayer->AddChild(m_player);
}

// 終了
void SceneGame::Finalize()
{
	// 事前読み込みした画像の破棄
	for (auto image : ImagePreload)
	{
		ImageLoader::GetInstance()->Delete(image);
	}

	// ノードの削除
	m_rootNode->TreeRelease();
	delete m_rootNode;
	m_rootNode = nullptr;
}

// 更新
SceneBase* SceneGame::Update()
{
	switch (m_phase)
	{
	case Phase::SpawnPuyo:	// ぷよ生成
		m_player->SpawnPuyo();
		m_phase = Phase::PlayPuyo;
		break;

	case Phase::PlayPuyo:	// ぷよ操作
		if(!m_player->IsPlay())
		{
			m_phase = Phase::Fall;
		}
		break;

	case Phase::Fall:		// ぷよ落下
		m_stage->FallPuyo();
		m_phase = Phase::WaitFall;
		break;

	case Phase::WaitFall:	// 落下待ち
		// 落下中のぷよがいなくなるまで待つ
		if (m_stage->IsFallingPuyo())
		{
			break;
		}
		DelayTransitionPhase(Phase::Erase, 0.2f);
		break;

	case Phase::Erase:		// ぷよ削除
		DelayTransitionPhase(m_stage->ErasePuyo() ? Phase::Fall : Phase::SpawnPuyo, 0.3f);
		break;

	case Phase::Delay:		// 遷移前の遅延
		m_elapsedTime += Time::GetInstance()->GetDeltaTime();
		if (m_elapsedTime >= m_duration)
		{
			m_phase = m_nextPhase;
		}
		break;
	}

	// ノードの更新
	m_rootNode->TreeUpdate();

	return this;
}

// 描画
void SceneGame::Draw()
{
	// ノードの描画
	m_rootNode->TreeDraw();
}

void SceneGame::DelayTransitionPhase(Phase phase, float duration)
{
	m_phase = Phase::Delay;
	m_nextPhase = phase;
	m_elapsedTime = 0;
	m_duration = duration;
}
