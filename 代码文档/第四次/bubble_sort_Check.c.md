# bubble_sort_Check.c

**文件路径**: `C:\C_language\nju_oj\第四次\bubble_sort_Check.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>

int bubble_sort_check(int* arr,int n){
    int check = 1;
    for(int i=0;i<n-1;i++){
        if(arr[n-1] < arr[i]) check = 0;
    }
    return check;
}

int* arr_read(int* arr){

}


int main(){
    int T,n;

    scanf("%d",&T);
    for(int i=0;i<T;i++){
        scanf("%d",&n);
        int* arr = calloc(n,sizeof(int));
        if(!arr) exit(1);
        for(int j = 0;j<n;j++){
            scanf("%d",&arr[j]);
        }
        bubble_sort_check(arr,n) ? puts("Yes") : puts("No");
        free(arr);
    }
    
    return 0;
}
```
