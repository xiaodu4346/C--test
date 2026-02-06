#include <iostream>
using namespace std;
#include <string>
struct System
{
    string name;
    string id;
    int age;
    string phonenumber;
    string address;
};//这里记得加一个结束符

int main(){
 System dnm = 
 {
"duniman",
"51092200608274346",
19,
"15328509328",
"sichuan"

 };
  System hjh =
  {
   "hejiahao",
   "510922200607104636",
   19,
   "15196927697",
   "sichuan"

  };
  cout<<"欢迎进入查询系统"<<endl;
  string name;
    cout<<"请输入姓名：";
    cin>>name;
    if(name==dnm.name)
    {
        cout<<"姓名："<<dnm.name<<endl;
        cout<<"身份证号："<<dnm.id<<endl;
        cout<<"年龄："<<dnm.age<<endl;
        cout<<"电话号码："<<dnm.phonenumber<<endl;
        cout<<"地址："<<dnm.address<<endl;
    }
    else if(name==hjh.name)
    {
        cout<<"姓名："<<hjh.name<<endl;
        cout<<"身份证号："<<hjh.id<<endl;
        cout<<"年龄："<<hjh.age<<endl;
        cout<<"电话号码："<<hjh.phonenumber<<endl;
        cout<<"地址："<<hjh.address<<endl;
    }
    else
    {
        cout<<"查无此人"<<endl;
    }


}
