#include <iostream>
using namespace std;

int main() {

  cout << "Hello_World" << endl;

  // Linux 下没有 Windows 的 pause 命令（system("pause") 会报 "pause: 未找到命令"）
  // 用 cin.get() 等待回车代替
  cin.get();

  return 0;
}
