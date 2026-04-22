#ifndef ENEMY_HPP   // 防止重复包含
#define ENEMY_HPP

#include <easyx.h>
#include <graphics.h>
#include <iostream>
#include <vector>

class Enemy{
    public:
        Enemy(IMAGE& img, int x);
        bool Show();
        RECT GetenemyRect() const;
    private:
        IMAGE& enemyimg;
        RECT enemyrect;
};

#endif  // ENEMY_HPP