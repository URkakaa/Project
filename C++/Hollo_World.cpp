#include <iostream>
#include <limits>
using namespace std;

#define Day 7

int main() {
  const short month = 12; // const修饰的变量无法修改

  cout << "Hello_World" << endl;
  cout << Day << "天" << endl;

  cout << "short占用内存空间为：" << sizeof(month) << " 字节" << endl;
  cout << "short能表示的范围：" << numeric_limits<short>::min()
       << " ~ " << numeric_limits<short>::max() << endl;
  cout << "unsigned short能表示的范围：0 ~ " << numeric_limits<unsigned short>::max() << endl;

  cin.get();

  return 0;
}
