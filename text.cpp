#include <iostream>
#include <string>
using namespace std;

int main() {
   string qizi[]={"elephant","tiger","cat","mouse"};
   string niuniu;
   cin >> niuniu;
   cout <<"牛牛的棋子是："<<niuniu<<endl;
   string niumei;
   cin >> niumei;
   cout <<"牛妹的棋子是："<<niumei<<endl;
   if(niuniu==qizi[0]&&niumei==qizi[1])
   {
    cout<<"win"<<endl;

   }
   

}
