#include <iostream>
#include <string> // 使用C++风格的字符串必备
using namespace std;

#define Day 7

int main() {
  const short month = 12; // const修饰的变量无法修改
  float f1 = 3.14f;
  char ch = 'a'; // 存ascll编码，单引号里只能有一个 a - 97  A - 65
  short num = ch;

  cout << "Hello_World" << endl;
  cout << Day << "天" << endl;

  cout << "short占用内存空间为：" << sizeof(short) << " 字节" << endl;
  cout << ch << endl;
  cout << num << endl;
  cout << (int)ch << endl; // 强转int

  // 水平制表符 \t 可以整齐的输出
  cout << "aaaaaa\thello" << endl;
  cout << "aaaa\thello" << endl;
  cout << "aa\thello" << endl;

  // 字符串
  char str1[] = "Hello_World";
  cout << str1 << endl;
  string str2 = "Hello_World"; // 要包含头文件
  cout << str2 << endl;
  bool flag = true;
  cout << flag << endl;
  flag = false;
  cout << flag << endl;

  // 前置递增和后置递增的区别，前置先递增再运算，后置先运算再递增

  // 一维数组
  int arr[] = {1, 20, 30, 40, 2, 3, 4, 5, 7, 8, 9};
  cout << "整个数组所占空间：" << sizeof(arr) << endl;
  cout << "单个数组元素所占空间：" << sizeof(arr[0]) << endl;
  cout << "数组元素数：" << sizeof(arr) / sizeof(arr[0]) << endl;
  cout << "数组首地址：" << arr << endl;
  cout << "数组第一个元素首地址：" << &arr[0] << endl;

  // 找数组中最大值
  int arr1[] = {200, 930, 300, 100, 50, 20};
  int max = 0;
  for (int i = 0; i < 6; i++) {
    if (max < arr1[i]) {
      max = arr1[i];
    }
  }
  cout << "最大值为：" << max << endl;

  // 数组元素逆置
  int arr2[] = {200, 930, 300, 100, 50, 20};
  int len = sizeof(arr2) / sizeof(arr2[0]); // 元素个数，循环要用它，别用被改掉的 end
  int start = 0;
  int end = len - 1;
  for (int i = 0; i < len; i++) {
    cout << "数组逆置前：" << arr2[i] << endl;
  }
  while (start < end) {
    int temp = arr2[start];
    arr2[start] = arr2[end];
    arr2[end] = temp;
    start++;
    end--;
  }
  for (int i = 0; i < len; i++) { // 这里原写 i <= end，end 已被减到 0，导致一个都不打印
    cout << "数组逆置后：" << arr2[i] << endl;
  }
  cin.get();

  return 0;
}
