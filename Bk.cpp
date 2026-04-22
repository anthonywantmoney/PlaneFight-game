#include "Bk.hpp"
#include "Gamescene.hpp"

Bk::Bk(IMAGE& img) : bkimg(img) {
    y = -sheight;
}
void Bk::Show(){
    if(y == 0){
        y=-sheight;
    }
    y += 4;     // y的倍数
    putimage(0,y,&bkimg);     //在0，y的位置布置图片
}