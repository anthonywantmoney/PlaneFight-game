#include <iostream>
#include <easyx.h>
#include <graphics.h>
#include "Bk.hpp"
#include "Gamescene.hpp"

using namespace std;

int main(){
    cout << "hello world" << endl;
    Gamescene scene;
    bool is_live = true;
    scene.init();
    while(is_live){
        scene.Welcome();
        is_live = scene.Play();
    }
    system("pause");
    return 0;
}