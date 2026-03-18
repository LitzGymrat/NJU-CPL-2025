# behaviors.c

**文件路径**: `C:\C_language\nju_oj\第五次\behaviors.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//1.构建常量数组，索引对应题号，值对应答案；构建答案数组，初始化；构建最终答案数组，初始化
//2.读取题目数
//3.循环读取题号
//4.根据题号进行答案数组赋值
//5.循环按位运算得到最终答案

int main(){
    int n=0;
    int q[17] = {0,0,3,0,0,6,7,0,0,0,0,0,0,14,15,16,0};//就用0索引，稍作转换即可，能直接整就整
    int *result = (int*)calloc(17,sizeof(int));
    int final_result[3] = {-1,0,0};//-1，0，0分别在按位与，按位或，按位异或中等于对应的数
    scanf("%d",&n);
    int num;
    for(int i=0;i<n;i++){
        scanf("%d",&num);
        result[i] = q[num-1];
    }
    for(int i=0;i<n;i++){
        final_result[0] &=  result[i];
        final_result[1] |=  result[i];
        final_result[2] ^=  result[i];
    }
    //dont repeat yourself 一个循环解决
    // for(int i=0;i<n;i++){
    //     final_result[1] |=  result[i];
    // }
    // for(int i=0;i<n;i++){
    //     final_result[2] ^=  result[i];
    // }
    for(int i=0;i<3;i++){
        printf("%d",final_result[i]);
        if(i != 2) printf(" ");
    }
    printf("\n");
    free(result);
}
```
