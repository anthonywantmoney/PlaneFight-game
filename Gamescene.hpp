#include <easyx.h>
#include <graphics.h>
#include <iostream>
#include <vector>
#include "Enemy.hpp"

constexpr auto swidth = 600;//480;
constexpr auto sheight = 1100;//880;

class Gamescene{
    public:
        bool PointInRect(int x, int y, RECT& r);
        void Welcome();
        void init();
        bool Play();
        bool RectDuangRect(const RECT& r1, const RECT& r2);
        bool AddEnemy(std::vector<Enemy*>& es, IMAGE& enemyimg);
        void Over(unsigned long long& kill);
    private:
};