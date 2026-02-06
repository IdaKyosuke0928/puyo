#pragma once
#include"Node.h"
#include"Vector2.h"

class Puyo;
class Stage;

class Player : public Node
{
private:
	static constexpr Vector2 SpawnPos = Vector2(2, 0);	// ぷよの出現位置
	static constexpr float FallSpeed = 1;		// 落下速度
	static constexpr float FallAcceleRate = 10;	// 高速落下時の速度倍率
	static constexpr float MoveDuraiton = 0.05f;	// 移動にかける時間

	Stage* const m_stageNode;	// SceneGame上のStageノード
	Puyo* m_puyo;	// 操作の起点になるぷよ

	Vector2 m_position;	// 座標
	float m_moveTime;	// 移動時間

	float GetFallAcceleRate();	// 落下速度の倍率を取得

protected:
	virtual void Update() override;

public:
	Player(Stage* const stageNode) :
		m_stageNode(stageNode),
		m_puyo(nullptr){}

	void SpawnPuyo();	// ぷよを出現させる
	bool IsPlay() { return m_puyo != nullptr; };
	//bool IsPlay() { return m_puyo; };
};