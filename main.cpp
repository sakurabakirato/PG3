#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// コールバック関数のプロトタイプ宣言
typedef void (*Callback)(int result);

// サイコロの出目を決定する関数
int roll_dice() 
{
    return rand() % 6 - 1;
}

// 判定を行うコールバック関数
void judge_result(int result) 
{

    int input;

    printf("サイコロの出目が奇数(1)か偶数(2)か入力:");
    scanf_s("%d", &input);

    printf("判定中...\n");

    Sleep(3000);

    if ((result % 2 == 1 && input == 1) || (result % 2 == 0 && input == 2)) 
    {
        printf("正解\n");
    } 
    else 
    {
        printf("不正解\n");
    }

    printf("サイコロの目は%d\n", result);
}

void DelayReveal(void (*fn)(int, int), unsigned int delayMs, int roll, int userGuess)
{
    Sleep(delayMs);

    fn(roll, userGuess);
}

void ShowResult(int roll,int userGuess)
{

    Sleep(3000);

    if ((roll % 2 == 1 && userGuess == 1) || (roll % 2 == 0 && userGuess == 2))
    {
        printf("正解\n");
    } 
    else
    {
        printf("不正解\n");
    }

    printf("出目は%dでした\n", roll);
}

// メイン関数
int main() {

    srand((int)time(NULL)); 

    int dice_result = roll_dice();
    int roll = 0;
    int userGuess = 0;

    scanf_s("%d", &userGuess);


    DelayReveal(ShowResult,3000,roll,userGuess);

    Callback callback = judge_result/*実行したい関数のアドレス*/;

    Sleep(dice_result);
    /*サイコロの値を引数にして関数ポインタから関数を実行*/

    return 0;
}
