#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    getline(cin, s);//输入一行字符串，包含空格，防止用cin识别到空格就结束输入

    string res = "";
    res += toupper(s[0]);//to upper（a）函数用于将小写字母转为大写，大写转为小写是函数tolower（a）函数
    for (int i = 0; i < s.size(); ++i) {
        if (s[i - 1] == ' ') {
            res += toupper(s[i]);
        }
    }

    cout << res;

    return 0;
}