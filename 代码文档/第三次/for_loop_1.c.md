# for_loop_1.c

**文件路径**: `C:\C_language\nju_oj\第三次\for_loop_1.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

int* pop_sort_3(int* arr){
    if(arr[0] > arr[1]){
        int temp = arr[1];
        arr[1] = arr[0];
        arr[0] = temp;
    
    }
    if(arr[1] > arr[2]){
        int temp = arr[2];
        arr[2] = arr[1];
        arr[1] = temp;
    
    }
    if(arr[0] > arr[1]){
        int temp = arr[1];
        arr[1] = arr[0];
        arr[0] = temp;
    
    }
    return arr;
}


int diff_calculate(int n){
    int digit[3];
    int result = 0;
    while(1){
        digit[0] = n / 100;
        digit[1] = (n - digit[0] * 100) / 10;
        digit[2] = n % 10;
        int* sorted_digit = pop_sort_3(digit);
        
        int big = sorted_digit[2] * 100 + sorted_digit[1] * 10 +sorted_digit[0];
        int small = sorted_digit[0] * 100 + sorted_digit[1] * 10 +sorted_digit[2];
        if (n - (big - small) > 0) result += n - (big - small);
        n = big - small;//更新参数，小心死循环！
        if(big - small == 495) break;

        
    }
    return result;
}
int main(){
    int n;
    scanf("%d",&n);
    printf("%d\n",diff_calculate(n));
    return 0;
}
```
