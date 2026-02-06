#include"Puyo.h"
#include"Screen.h"
#include"Stage.h"

const char* Puyo::Texture[static_cast<int>(Color::Length)] =
{
	"puyo_red.png",
	"puyo_green.png",
	"puyo_blue.png",
	"puyo_yellow.png",
	"puyo_purple.png",
};

Puyo::Puyo(Color color, const Vector2& boardPos) :
	Actor(
		"Puyo",
		Texture[static_cast<int>(color)],
		Stage::BoardToScreen(boardPos)
	),
	m_color(color),
	m_boardPos(boardPos),
	m_falling(false)
{

}

// 更新
void Puyo::Update()
{
	if (!m_falling)
	{
		return;
	}

	//　盤面上の位置に向かって描画座標を移動（落下）させる
	m_transform.position.y += FallSpeed;

	// 行きすぎたら戻って終了
	const float screenPosY = Stage::BoardToScreen(m_boardPos).y;

	if (m_transform.position.y >= screenPosY)
	{
		m_transform.position.y = screenPosY;
		m_falling = false;
	}
}

// プレイヤーの操作が終了
void Puyo::FixPlay(const Vector2& boardPos) 
{
	m_boardPos = boardPos;
	m_transform.position = Stage::BoardToScreen(m_boardPos);
}

// 落下先を指定
void Puyo::SetFallDest(int dest)
{
	m_boardPos.y = static_cast<float>(dest);
	m_falling = true;
}

// 削除
void Puyo::Erase()
{
	Destroy();
}