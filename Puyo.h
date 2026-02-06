#pragma once
#include"Actor.h"

class Puyo : public Actor
{
public:
	enum class Color
	{
		Red,
		Green,
		Blue,
		Yellow,
		Purple,

		Length,	// 要素数確保用
	};

	static constexpr Vector2 Size = Vector2(40, 40);

private:
	static const char* Texture[static_cast<int>(Color::Length)];
	static constexpr float FallSpeed = 15.0f;	// 落下速度
	
	Color m_color;	// 自分の色
	Vector2 m_boardPos;	// 盤面上の位置
	
	bool m_falling;	// 落下中

protected:
	virtual void Update() override;

public:
	Puyo(Color color, const Vector2& boardPos);

	// プレイヤーの操作が終了
	void FixPlay(const Vector2& boardPos);

	// 削除
	void Erase();

	// 落下先を指定
	void SetFallDest(int dest);

	Color GetColor() const
	{
		return m_color;
	}

	const Vector2& GetBoardPos() const
	{
		return m_boardPos;
	}

	bool IsFalling() const
	{
		return m_falling;
	}

	void SetPosition(const Vector2& pos)
	{
		m_transform.position = pos;
	}
};