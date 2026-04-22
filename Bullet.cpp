#include "Bullet.hpp"

Bullet::Bullet(IMAGE& img, RECT pr) : bulletimg(img){
    bulletrect.left=pr.left+(pr.right-pr.left)/2-(img.getheight()/2);
    bulletrect.top=pr.top-img.getheight();
    bulletrect.right=bulletrect.left+img.getwidth();
    bulletrect.bottom=pr.top+img.getheight();
}

bool Bullet::Show(){
    if(bulletrect.bottom <= 0){
        return false;
    } 
    bulletrect.top -= 3;
    bulletrect.bottom -= 3;
    putimage(bulletrect.left, bulletrect.top, &bulletimg);
    return true;
}

RECT Bullet::GetbulletRect() const{
    return bulletrect;
}