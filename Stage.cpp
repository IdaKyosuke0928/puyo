#include"Stage.h"
#include"Puyo.h"

Stage::Stage() :
	Actor(
		"Stage",
		"stage.png",
		TopLeft + Vector2(Puyo::Size.x * Column, Puyo::Size.y * Row) / 2
	),
	m_board{ nullptr }
{

}

// マス目から描画座標への変換
const Vector2 Stage::BoardToScreen(const Vector2& boardPos)
{
	return TopLeft + Puyo::Size / 2 
		+ Vector2(Puyo::Size.x * boardPos.x, Puyo::Size.y * boardPos.y);
}

// 描画座標からマス目への変換
const Vector2 Stage::ScreenToBoard(const Vector2& screenPos)
{
	Vector2 tmp = screenPos - TopLeft - Puyo::Size / 2;
	// 落下中のぷよをどこかに所属させるためにキャストする
	return Vector2(static_cast<int>(tmp.x / Puyo::Size.x), static_cast<int>(tmp.y / Puyo::Size.y));
}

// プレイヤーの操作が終了したぷよを盤面に配置する
void Stage::FixPlay(Puyo* puyo, const Vector2& boardPos)
{
	puyo->FixPlay(boardPos);
	m_board[static_cast<int>(boardPos.x)][static_cast<int>(boardPos.y)] = puyo;
}

// ぷよを落下させる
void Stage::FallPuyo()
{
	for (int x = 0; x < Column; x++)
	{
		// 下から2段目より上を走査する
		for (int y = Row - 2; y >= 0; y--)
		{
			// ぷよがいないのなら次へ
			if (!m_board[x][y]) continue;

			// １つ下のマスが空いていないのなら次へ
			if (m_board[x][y + 1]) continue;

			// どこまで落下できるか調べる
			int dest = y + 1;
			while (dest + 1 < Row && !m_board[x][dest + 1])
			{
				dest++;
			}

			// ぷよに落下指示をだす
			m_board[x][y]->SetFallDest(dest);

			// 盤面上のぷよの位置を変更する
			m_board[x][dest] = m_board[x][y];
			m_board[x][y] = nullptr;
		}
	}
}

// ぷよを削除
bool Stage::ErasePuyo()
{
	bool result = false;
	for (int x = 0; x < Column; x++)
	{
		for (int y = 0; y < Row; y++)
		{
			// ぷよがいないのなら次へ
			if (!m_board[x][y]) continue;

			std::list<Puyo*> eraseList;
			CheckErase(x, y, eraseList);
			if (eraseList.size() >= EraseCount)
			{
				result = true;
				// 配列を全て走査する
				for (Puyo* puyo : eraseList)
				{
					// 盤面から削除
					Vector2 boardPos = puyo->GetBoardPos();
					m_board[static_cast<int>(boardPos.x)][static_cast<int>(boardPos.y)] = nullptr;

					// ぷよの削除
					puyo->Erase();
			
				}
			}
		}
	}

	return result;
}

// ぷよ削除の再帰関数
void Stage::CheckErase(int x, int y, std::list<Puyo*>& eraseList)
{
	// 削除予定リストに登録
	eraseList.push_back(m_board[x][y]);

	// 自身の色を取得
	Puyo::Color color = m_board[x][y]->GetColor();

	// 自身を盤面から一時的に除外する
	Puyo* puyo = m_board[x][y];	// Puyo*型の変数に自分をコピーする
	m_board[x][y] = nullptr;

	// 右隣りが同じ色？
	if (x + 1 < Column && m_board[x + 1][y] && color == m_board[x + 1][y]->GetColor())	// if文は左から判断されていく
	{
		CheckErase(x + 1, y, eraseList);
	}
	// 左隣りが同じ色？
	if (x - 1 >= 0 && m_board[x - 1][y] && color == m_board[x - 1][y]->GetColor())	// if文は左から判断されていく
	{
		CheckErase(x - 1, y, eraseList);
	}	
	// 下隣りが同じ色？
	if (y + 1 < Row && m_board[x][y + 1] && color == m_board[x][y + 1]->GetColor())	// if文は左から判断されていく
	{
		CheckErase(x, y + 1, eraseList);
	}
	// 上隣りが同じ色？
	if (y - 1 >= 0 && m_board[x][y - 1] && color == m_board[x][y - 1]->GetColor())	// if文は左から判断されていく
	{
		CheckErase(x, y - 1, eraseList);
	}	

	// 自身を盤面に戻す
	m_board[x][y] = puyo;
}

// 落下中のぷよがいるかどうか
bool Stage::IsFallingPuyo()
{
	for (int x = 0; x < Column; x++)
	{
		for (int y = 0; y < Row; y++)
		{
			// ぷよがいないのなら次へ
			if (!m_board[x][y]) continue;

			if (m_board[x][y]->IsFalling())
			{
				return true;
			}
		}
	}

	return false;
}

// 指定したマスが空いているかどうか
bool Stage::IsEmpty(const Vector2& boardPos)
{
	int x = static_cast<int>(boardPos.x);
	int y = static_cast<int>(boardPos.y);

	// 盤面の外を指定されたら空いていないことにする
	if (x < 0 || x >= Column) return false;
	if (y < 0 || y >= Row) return false;

	return !m_board[x][y];
}