# Josephus.c

**文件路径**: `C:\C_language\nju_oj\第四次\Josephus.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//文件命名空格不可
int Josephus(int n,int k){
    //可求解的base case:一直往前递归到
    if(n==1) return 1;//一号幸存

    return (Josephus(n-1,k) + k - 1) % n + 1;
}

//与前一项相关的简单递推关系，可用for循环自下而上/自上而下处理：减轻栈的压力
int Josephus_forloop(int n,int k){
    int survivor = 1;
    for(int i=1;i<n;i++){
        survivor = (survivor + k - 1) % (i+1) + 1;//0 1索引差异的修正！
    }           //注意递归传递中参数的改变，嵌套的Josephus(n-1,k)中的% n变为%n-1，递推公式的调整
    return survivor;
}


int main(){
    int n,k;
    scanf("%d %d",&n,&k);
    printf("%d\n",Josephus_forloop(n,k));
    return 0;
}


```
