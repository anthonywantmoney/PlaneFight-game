#include <easyx.h>
#include <graphics.h>
#include <iostream>

class Bk{
    public:
        Bk(IMAGE& img);
        void Show();

    private:
        IMAGE& bkimg;
        int y;
};