#include"Player.h"
#include"Input.h"
#include"Puyo.h"
#include"Stage.h"
#include"Time.h"
#include"Lerp.h"

// 落下速度の倍率を取得
float Player::GetFallAcceleRate()
{
	return Input::GetInstance()->IsKeyPress(KEY_INPUT_DOWN) ? 
		FallAcceleRate :
		1.0f;
}

// 更新
void Player::Update()
{
	// 操作中でなければ何もしない
	if (!IsPlay()) return;
	
	// 落下させる
	m_position.y += FallSpeed * GetFallAcceleRate();

	// 移動アニメーション
	Vector2 puyoPos = m_position;
	if (m_moveTime > 0)
	{
		m_moveTime -= Time::GetInstance()->GetDeltaTime();
		if (m_moveTime < 0) m_moveTime = 0;

		int sign = m_position.x < m_puyo->GetPosition().x ? 1 : -1;
		puyoPos.x = Lerp::Exec(
			m_position.x + Puyo::Size.x * sign,
			m_position.x,
			1.0f - m_moveTime / MoveDuraiton
		);
	}

	// 左右に移動
	bool isKeyLeft = Input::GetInstance()->IsKeyDown(KEY_INPUT_LEFT);
	bool isKeyRight = Input::GetInstance()->IsKeyDown(KEY_INPUT_RIGHT);
	if (isKeyLeft || isKeyRight)
	{
		// 移動できるかチェック
		static constexpr Vector2 Left = Vector2(-1, 0);	// 1マス左を表す定数
		static constexpr Vector2 Right = Vector2(1, 0);	// 1マス右を表す定数
		Vector2 boardPos = Stage::ScreenToBoard(m_position);
		Vector2 next = isKeyLeft ? Left : Right;

		if (m_stageNode->IsEmpty(boardPos + next))
		{
			// 移動
			m_position.x += isKeyLeft ? -Puyo::Size.x : Puyo::Size.x;
			m_moveTime = MoveDuraiton;
		}
	}

	/*
	// 左に移動
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_LEFT))
	{
		// 移動できるかチェック
		static constexpr Vector2 Left = Vector2(-1, 0);	// 1マス左を表す定数
		Vector2 boardPos = Stage::ScreenToBoard(m_position);

		if (m_stageNode->IsEmpty(boardPos + Left))
		{
			// 移動
			m_position.x -= Puyo::Size.x;
		}
	}

	// 右に移動
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_RIGHT))
	{
		// 移動できるかチェック
		static constexpr Vector2 Right = Vector2(1, 0);	// 1マス右を表す定数
		Vector2 boardPos = Stage::ScreenToBoard(m_position);

		if (m_stageNode->IsEmpty(boardPos + Right))
		{
			// 移動
			m_position.x += Puyo::Size.x;
		}
	}
	*/
	// ぷよの座標を設定
	m_puyo->SetPosition(puyoPos);

	// 着地判定
	static constexpr Vector2 Down = Vector2(0, 1);	// 1マス下を表す定数
	Vector2 boardPos = Stage::ScreenToBoard(m_position);

	if (!m_stageNode->IsEmpty(boardPos + Down))
	{
		// ぷよの操作を終了する
		m_stageNode->FixPlay(m_puyo, boardPos);
		m_puyo = nullptr;
	}
}

// ぷよを出現させる
void Player::SpawnPuyo()
{
	// ぷよを生成
	m_puyo = new Puyo(Puyo::Color::Green, SpawnPos);
	m_stageNode->AddChild(m_puyo);

	// ぷよの生成位置にプレイヤーを移動
	m_position = Stage::BoardToScreen(SpawnPos);
}
