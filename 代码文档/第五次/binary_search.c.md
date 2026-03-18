# binary_search.c

**文件路径**: `C:\C_language\nju_oj\第五次\binary_search.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main () {
    char res [10];
  
    // [modify if you want]                       //无符号整型最大：2的32次方-1
    //pow溢出风险（浮点函数），采用位运算
    long long unsigned int guess = 1LLU << 31 ;//2的32次方 /2 = 2的31次方
    long long unsigned int right = (1LLU << 32) -1;
    long long unsigned int left = 0;
    while (1) {
        printf ("%llu\n", guess);//百分号后无空格！默认格式出问题
        fflush (stdout);
        scanf ("%s", res);

        switch (res [0]) {
            case 'G': {
                //二分查找关键
                //1.左右边界标识，以及动态调整
                //2.严格地缩小边界，在Mid基础上+/-1；否则可能在挨得近时无限循环
                right = guess-1;
                guess = (right + left) / 2;//每次都用边界进行二分查找缩小范围，而非查找值，边界 ！= 查找值
                
                break;
            }
            case 'L': {
                left = guess+1;
                guess = (left + right) / 2;
                
                break;
            }
            case 'E': return 0;
            case 'O': return 0;
        }
    }
}
```
