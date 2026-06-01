#include <iostream>
#include "circle_oop.h"
using namespace std;

void Circle :: setCircle()
{
    cout << "请依次输入半径,x点,y点"  << endl;
    cin >> r >> x >> y;
    cout << "输入成功!" << endl;
}

void Circle :: judgePosition()
{
    cout << "请输入要判断的点坐标" << endl;
    int x1;
    int y1;
    cin >> x1 >> y1;
    int juLi = r*r;
    int juLi2 = (x1-x)*(x1-x)+(y1-y)*(y1-y);
    if(juLi2 < juLi)
    {
        cout << "在圆内" << endl;

    }
    else if(juLi ==juLi2)
    {
        cout << "在圆上" << endl;

    }
    else if (juLi < juLi2)
    {
        cout << "在圆外" << endl;
    }
}