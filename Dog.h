#pragma once
#include "Animal.h"

class Dog : public Animal 
{
public:
    void sound() const override 
    {
        printf("イヌ鳴き声：ワン\n");
    }

};

