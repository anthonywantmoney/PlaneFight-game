#include <easyx.h>
#include <graphics.h>
#include <iostream>

class Bullet{
    public:
        Bullet(IMAGE& bulletimg, RECT pr);
        bool Show();
        RECT GetbulletRect() const;
    private:
        IMAGE& bulletimg;
        RECT bulletrect;
};