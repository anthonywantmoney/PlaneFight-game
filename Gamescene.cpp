#include "Gamescene.hpp"
#include "Bk.hpp"
#include "Hero.hpp"
#include "Enemy.hpp"
#include "bullet.hpp"
#include <conio.h>
#include <vector>

void Gamescene::init(){
    initgraph(swidth,sheight,EW_NOMINIMIZE | EW_SHOWCONSOLE);
}

bool Gamescene::PointInRect(int x, int y, RECT& r){
    return (r.left <= x && x<=r.right && r.top <= y && y<= r.bottom);
}

void Gamescene::Welcome(){
    LPCTSTR title = _T("飞机大战");     //三个文字
    LPCTSTR tplay = _T("开始游戏");
    LPCTSTR texit = _T("退出游戏");

    RECT tplayr, texitr;        // 定义两个长方形的东西
    BeginBatchDraw();
    setbkcolor(WHITE);      //bg 白色
    cleardevice();
    settextstyle(60, 0, _T("黑体"));
    settextcolor(BLACK);        //字体黑色
    outtextxy(swidth/2-textwidth(title)/2,sheight/10,title);
    settextstyle(40, 0, _T("黑体"));

    tplayr.left = swidth/2-textwidth(tplay)/2;      //定义两个长方型位置
    tplayr.right = tplayr.left+textwidth(tplay);
    tplayr.top = sheight/5*2.5;
    tplayr.bottom = tplayr.top+textheight(tplay);

    texitr.left = swidth/2-textwidth(texit)/2;
    texitr.right = texitr.left+textwidth(texit);
    texitr.top = sheight/5*3;
    texitr.bottom = texitr.top+textheight(texit);

    setlinestyle(PS_SOLID, 7);
    setlinecolor(BLACK);

    rectangle(tplayr.left,tplayr.top,tplayr.right,tplayr.bottom);  
    rectangle(texitr.left,texitr.top,texitr.right,texitr.bottom);

    outtextxy(tplayr.left, tplayr.top, tplay);
    outtextxy(texitr.left, texitr.top, texit);

    EndBatchDraw();

    while(true){
        ExMessage mess;
        getmessage(&mess, EM_MOUSE);
        if(mess.lbutton){
            if(PointInRect(mess.x, mess.y, tplayr)){
                return;
            }
            else if(PointInRect(mess.x, mess.y, texitr)){
                exit(0);
            }
        }
    }
}

bool Gamescene::RectDuangRect(const RECT& r1, const RECT& r2){
    RECT r;
    r.left = r1.left - (r2.right - r2.left);
    r.right = r1.right;
    r.top = r1.top - (r2.bottom - r2.top);
    r.bottom = r1.bottom;

    return(r.left < r2.left && r2.left < r.right && r.top < r2.top && r2.top < r.bottom);
}

bool Gamescene::AddEnemy(std::vector<Enemy*>& es, IMAGE& enemyimg){
    Enemy* e = new Enemy(enemyimg, abs(rand())%(swidth-enemyimg.getwidth()));
    for(auto& i : es){
        if(RectDuangRect(i->GetenemyRect(), e->GetenemyRect())){
            delete e;
            return false;
        }
    }
    es.push_back(e);
    return true;
}

void Gamescene::Over(unsigned long long& kill){
    TCHAR* str = new TCHAR[128];
    _stprintf_s(str, 128, _T("击杀数：%llu"), kill);
    settextcolor(RED);
    outtextxy(swidth/2-textwidth(str)/2, sheight/5,str);

    LPCTSTR info = _T("按Enter返回");
    settextstyle(20, 0, _T("黑体"));
    outtextxy(swidth/2-textwidth(info)/2, sheight*4/5, info);

    while(true){
        ExMessage mess;
        getmessage(&mess, EM_KEY);
        if(mess.vkcode == 0x0D){
            return;
        }
    }
}

bool Gamescene::Play(){
    cleardevice();
    bool is_play = true;
    // bool is_paused = false;
    IMAGE heroimg, enemyimg, bkimg, bulletimg;
    loadimage(&heroimg, _T("F://plane_game//images//me1.png"));
    loadimage(&enemyimg, _T("F://plane_game//images//enemy1.png"));
    loadimage(&bkimg, _T("F://plane_game//images//bk2.png"),swidth,sheight*2);
    loadimage(&bulletimg, _T("F://plane_game//images//bullet1.png"));

    Bk bk = Bk(bkimg);
    Hero hero = Hero(heroimg);
    Bullet bullet = Bullet(bulletimg, hero.GetheroRect());
    
    std::vector<Enemy*> es;
    std::vector<Bullet*> bs;
    int bsing = 0;
    unsigned long long kill = 0;

    for(int i=0; i<5; i++){
        
        AddEnemy(es,enemyimg);
    }

    while(is_play){

        bsing++;        //子弹每30帧出一个
        if(bsing == 30){
            bsing = 0;
            bs.push_back(new Bullet(bulletimg, hero.GetheroRect()));
        }
        BeginBatchDraw();

        // ExMessage msg;
        // if (peekmessage(&msg, EM_KEY)) {  // 只检查，不会卡住游戏
        //     if (msg.message == WM_KEYDOWN && msg.vkcode == VK_SPACE) {  
        //         is_paused = !is_paused;  // 每次按空格切换状态
        //         while (peekmessage(&msg, EM_KEY)) {}  // 清空所有键盘消息，防止连续触发
        //     }
        // }
    
        // if (is_paused) {
        //     settextcolor(RED);
        //     settextstyle(30, 0, _T("黑体"));
        //     outtextxy(swidth / 2 - 50, sheight / 2, _T("游戏暂停"));
        //     FlushBatchDraw();
        //     EndBatchDraw();
        //     //Sleep(100);  // 防止CPU占用过高
        //     continue;  // 直接跳过这次循环，游戏不更新
        // }

        bk.Show();
        Sleep(6);
        hero.Control(); //鼠标控制飞机
        
        // if(_kbhit()){
        //     char v = _getch();
        //     if(v == 0x20){
        //         Sleep(500);
        //         while(true){
        //             if(_kbhit()){
        //                 v = _getch();
        //                 if(v == 0x20){
        //                     break;
        //                 }
        //             }
        //             Sleep(16);
        //         }
        //     }
        // }

        hero.Show();
        bullet.Show();

        for(auto& i : bs){      //子弹
            i->Show();
        }

        auto it = es.begin();
        while(it != es.end()){
            if(RectDuangRect((*it)->GetenemyRect(),hero.GetheroRect())){        //撞了return false
                is_play = false;
            }
            auto bit=bs.begin();
            while(bit != bs.end()){
                if(RectDuangRect((*bit)->GetbulletRect(),(*it)->GetenemyRect())){
                    delete (*it);
                    es.erase(it);
                    it = es.begin();
                    delete (*bit);
                    bs.erase(bit);
                    kill++;
                    break;
                }
                bit++;
            }
            if(!(*it)->Show()){
                delete (*it);
                es.erase(it);
                it = es.begin();
            }
            it++;
        }

        for(int i=0; i<5-es.size(); i++){
            AddEnemy(es,enemyimg);
        }

        FlushBatchDraw();
        EndBatchDraw();
    }
    Over(kill);
    return true;
}