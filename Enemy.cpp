#include "Enemy.hpp"
#include "Gamescene.hpp"

Enemy::Enemy(IMAGE& img, int x) : enemyimg(img){
    enemyrect.left=x;
    enemyrect.top=-img.getheight();
    enemyrect.right=enemyrect.left+img.getwidth();
    enemyrect.bottom=0;
}

bool Enemy::Show(){
    if(enemyrect.top >= sheight){
        return false;
    } 
    enemyrect.top += 4;
    enemyrect.bottom += 4;
    putimage(enemyrect.left, enemyrect.top, &enemyimg);
    return true;
}

RECT Enemy::GetenemyRect() const{
    return enemyrect;
}
