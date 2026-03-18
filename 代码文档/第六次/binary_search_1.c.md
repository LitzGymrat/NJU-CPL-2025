# binary_search_1.c

**文件路径**: `C:\C_language\nju_oj\第六次\binary_search_1.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//经验：对题目先进行数学上条件转换，分解问题
//双数组约束优化配对问题

//1.找到最大的a
//2.算出相应的bm
//3.二分查找符合条件的最大b
//4.找到--跳出.

int binary_search_max(int a[],int target,int len){
    //!!!
    //二分查找：作用于有序数列。
    int l = 0;
    int r = len-1;
    int index = -1;
    while(l<=r){//找到后自动跳出
        //二分：左+（右减左）/2
        int mid = l + (r-l) / 2;
        if(a[mid]<=target){
            //合法，记录
            index = mid;
            //尝试找更大的
            l = mid + 1;
        }else{
            //太大，尝试找更小的
            r = mid - 1;
        }

    }
    return index;
}

int main(){
    int n,m,t;
    scanf("%d %d %d",&n,&m,&t);
    int* a = (int*)calloc(n,sizeof(int));
    int* b = (int*)calloc(m,sizeof(int));
    //读取
    for(int i=0;i<n;i++){
        scanf("%d",&a[i]);
    }
    for(int i=0;i<m;i++){
        scanf("%d",&b[i]);
    }
    int consist = 0;
    //1.处理边界状况 检查-1.
    for(int i=0;i<m;i++){
        
        if(b[i] + a[0] <= t){
            consist = 1;
            break;
        }
    }
    if(consist == 0){
        printf("-1\n");
        return 0;
    }
    int sum = 0;
    //遍历无序的b，对有序的a进行二分查找
    for(int i=0;i<m;i++){
        int target = t - b[i];
        if(target < 0) continue;
        int index = binary_search_max(a,target,n);
        if(index != -1){
            if(b[i] + a[index] > sum){//比较大小迭代循环
                sum = b[i] + a[index];
            }
        }

    }
    int minus = t - sum;
    printf("%d\n",minus);
    return 0;

}
```
