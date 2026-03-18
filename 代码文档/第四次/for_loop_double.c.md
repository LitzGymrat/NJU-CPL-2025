# for_loop_double.c

**文件路径**: `C:\C_language\nju_oj\第四次\for_loop_double.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//题目暗示了规律：很可能是个有数学解法的题目，直接整可能复杂度高：O(n^2)，可以尝试用莽夫法找规律再写
void bit_reverse(int* bit,int n){
    for(int i = 0;i<n;i++){
        for(int j = i+1;j <=n;j = j+i+1){
            bit[j-1] = !bit[j-1];
        }
    }
}

int main(){
    int n;
    scanf("%d",&n);//scanf不需\n....
    int* bit = (int*)calloc(n,sizeof(int));
    bit_reverse(bit,n);
    //数组采用For循环打印
    for(int i = 0;i<n;i++){
        if (bit[i]) printf("%d ",i+1);//审题：编号而非整个序列
    }
    printf("\n");
    free(bit);//释放内存！
    return 0;
}
```
