#pragma once
#include <cstdio>

using namespace std;

class Animal
{
public:
    // 鳴く関数（純粋仮想関数）
    virtual void sound() const = 0;

};

