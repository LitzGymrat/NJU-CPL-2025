# super-array.c

**文件路径**: `C:\C_language\nju_oj\24年第一次机试\super-array.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//判断超递增数列
int super_check(int arr[],int m){
    
    for(int i=1;i<m-1;i++){
        if(arr[i+1] - arr[i] <= arr[i] - arr[i-1]) return 0;

    }
    return 1;


}

int notsuper_check(int arr[],int m){
    
    for(int i=0;i<m-1;i++){
        if(arr[i] > arr[i+1]) return 0;

    }
    return 1;


}

int main(){
    int m;
    scanf("%d",&m);
    //calloc调用stdlib.h
    int* arr = (int*)calloc(m+1,sizeof(int));
    for(int i=0;i<m;i++){
        scanf("%d",&arr[i]);
    }
    if(super_check(arr,m)) printf("1\n");
    //表示选择：使用else if
    else if(super_check(arr,m) == 0 && notsuper_check(arr,m) == 1) printf("0\n");
    else printf("-1\n");
}
```
