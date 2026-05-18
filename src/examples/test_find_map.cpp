#include <map>
#include <string>
#include <algorithm>
using namespace std;
int main() {
    map<string, double> studentScore = {{"张三", 85.0}};
    string name = "张三";
    auto it = find(studentScore.begin(), studentScore.end(), name);
    return 0;
}
