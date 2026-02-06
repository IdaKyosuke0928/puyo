#pragma once

class Lerp
{
private:
	static float(*m_funcTable[]) (float);	//関数ポインタ配列

	template<typename T>
	static T _Exec(T begin, T end, float rate)
	{
		return static_cast<T>(begin * (1.0f - rate) + end * rate);
	}

	static float Linear(float t);
	static float EaseInOutQuad(float t);

public:
	enum class Model
	{
		Linear,
		EaseInOutQuad,
	};

	template<typename T>
	static T Exec(T begin, T end, float t, Model model = Model::Linear)		//引数の型に応じて、戻り値の型を変える
	{
		float rate = (*m_funcTable[static_cast<int>(model)]) (t);	//前の括弧の中身が関数名、後ろの括弧は引数に相当する
		return _Exec(begin, end, rate);
	}
};