#pragma once
#include"Actor.h"

class Puyo;

class Stage : public Actor
{
private:
	// constは実行時に値が決まる。（初期化はできるが、代入ができない）
	// constexprはビルド時に値が決まる。(自分で定数を入れないといけない)
	static constexpr int Column = 6;	// 横のマス数（列）
	static constexpr int Row = 12;		// 縦のマス数（行）
	static constexpr int EraseCount = 4;	// ぷよが消える連結数

	static constexpr Vector2 TopLeft = Vector2(50, 0);	// 盤面の左上座標

	Puyo* m_board[Column][Row];	// 盤面

	// ぷよ削除の再帰関数
	void CheckErase(int x, int y, std::list<Puyo*>& eraseList);

public:
	Stage();

	// マス目から描画座標への変換
	static const Vector2 BoardToScreen(const Vector2& boardPos);

	// 描画座標からマス目への変換
	static const Vector2 ScreenToBoard(const Vector2& screenPos);

	// プレイヤーの操作が終了したぷよを盤面に配置する
	void FixPlay(Puyo* puyo, const Vector2& boardPos);

	// ぷよを落下させる
	void FallPuyo();

	// ぷよを削除
	bool ErasePuyo();

	// 落下中のぷよがいるかどうか
	bool IsFallingPuyo();

	// 指定したマスが空いているかどうか
	bool IsEmpty(const Vector2& boardPos);
};