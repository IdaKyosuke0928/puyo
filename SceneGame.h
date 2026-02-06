#pragma once
#include "SceneBase.h"
#include<list>

class Node;
class Stage;
class Player;

// ゲームシーン
class SceneGame : public SceneBase
{
private:
	const std::list<const char*> ImagePreload =
	{
	};

	enum Phase
	{
		SpawnPuyo,
		PlayPuyo,
		Fall,
		WaitFall,
		Erase,
		Delay,
	};

	Phase m_phase;
	Node* m_rootNode;
	Stage* m_stage;
	Player* m_player;

	float m_elapsedTime;
	float m_duration;
	Phase m_nextPhase;
	
	void DelayTransitionPhase(Phase phase, float duration);

public:
	// コンストラクタ
	SceneGame() :
		m_phase(Phase::SpawnPuyo),
		m_rootNode(nullptr),
		m_stage(nullptr),
		m_player(nullptr),
		m_elapsedTime(0),
		m_duration(0),
		m_nextPhase(m_phase){}

	virtual void Initialize() override;		// 初期化
	virtual void Finalize() override;		// 終了
	virtual SceneBase* Update() override;	// 更新
	virtual void Draw() override;			// 描画
};
