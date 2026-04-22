#include <easyx.h>
#include <graphics.h>
#include <iostream>

class Hero{
    public:
        Hero(IMAGE& img);
        void Show();
        bool Control();
        RECT GetheroRect() const;
    private:
        IMAGE& heroimg;
        RECT herorect;
};