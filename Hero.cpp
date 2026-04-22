#include "Hero.hpp"
#include "Gamescene.hpp"

Hero::Hero(IMAGE& img) : heroimg(img){
    herorect.left=swidth/2-img.getwidth()/2;
    herorect.top=sheight-img.getheight();
    herorect.right=herorect.left+img.getwidth();
    herorect.bottom=sheight;
}

void Hero::Show(){
    putimage(herorect.left, herorect.top, &heroimg);
}

bool Hero::Control(){
    ExMessage mess;
    if(peekmessage(&mess, EM_MOUSE)){
        herorect.left=mess.x-heroimg.getwidth()/2;
        herorect.top=mess.y-heroimg.getheight()/2;
        herorect.right=herorect.left+heroimg.getwidth();
        herorect.bottom=herorect.top+heroimg.getheight();
    }
    flushmessage();
    return true;
}

RECT Hero::GetheroRect() const{
    return herorect;
}