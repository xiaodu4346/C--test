#include <iostream>
#include <string>
using namespace std;
struct book
{
   string shuming;
   string zuozhe;
   string chubanshijian;
};
class teacher
{
public:
    string t_name;
    string t_id;
    string t_quanxian;
    string t_shujimingzi;
    string t_jieyueshijian;
 void setteacher(string name1,string id,string quanxian1,string shujimingzi1,string jieyueshijian1){
    t_name = name1;\
    t_id = id;
    t_quanxian = quanxian1;
    t_shujimingzi = shujimingzi1;
    t_jieyueshijian = jieyueshijian1;
 }
void show(){
    cout << "姓名：" << t_name << endl;
    cout << "ID：" << t_id << endl;
    cout << "权限：" << t_quanxian << endl;
    cout << "书籍名称：" << t_shujimingzi << endl;
    cout << "借阅时间：" << t_jieyueshijian << endl;
    }
    

};

int main(){

    cout <<" * * * * * * * * * * * * * * * *"<<endl;
    cout <<" * * 欢迎进入图书馆管理系统！* * "<<endl;
    cout <<" * * * * * * * * * * * * * * * *"<<endl;
    cout <<" * * 查询书籍请按1       * * * *"<<endl;
    cout <<" * * 导入人员信息请按2   * * * *"<<endl;
    cout <<" * * 查询借阅情况请按3  * * * *"<<endl;
    cout <<" * * 退出系统请按4       * * * *"<<endl;
    cout <<" * * * * * * * * * * * * * * * *"<<endl;
    cout <<" * * * * * * * * * * * * * * * *"<<endl;

    book a1 ={
        "C++ Primer Plus",
        "Stephen Prata",
        "2013"
    };
   
    cout << "请输入您的选择："<< endl;
    int n;
    cin >> n;
    teacher b1;
    switch (n)
    {
        case 1:{
        cout<< "书籍名称：" << a1.shuming << endl;
        cout<< "作者：" << a1.zuozhe << endl;
        cout<< "出版时间：" << a1.chubanshijian << endl;
        break;
    }
        case 2:{
        cout << "请输入"<<endl;
        b1.setteacher("张三","123456","A","C++ Primer Plus","2026");
        break;
    }
        case 3:{
       
        b1.show();
        break;
   }
       
    }
 
   
      return 0;

}
