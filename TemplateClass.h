#pragma once
#include <iostream>

//クラステンプレート
template <typename T1, typename T2 >
class TemplateClass 
{
public:
    // コンストラクタ（引数number1と2の値をメンバ変数Number1と2に退避）
    TemplateClass(T1 number1, T2 number2) :
        Number1(number1), Number2(number2) {}

    T1 Min()
    {
        if (Number1 < Number2)
            return static_cast<T1>(Number1);
        else
            return static_cast<T1>(Number2);
    }

private:
    T1 Number1; // number1の値を格納する変数1
    T2 Number2; // number2の値を格納する変数2
};


