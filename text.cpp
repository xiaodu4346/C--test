#include <iostream>
using namespace std;
#include <string>

int main(){
    string n;
    for(int i=1;i<500;++i)
{
    n += to_string(i);

}
int a;
cin >> a;
cout <<n[a-1]<<endl;

   return 0;

}