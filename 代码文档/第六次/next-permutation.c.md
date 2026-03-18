# next-permutation.c

**文件路径**: `C:\C_language\nju_oj\第六次\next-permutation.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>
//1.找出给出的排列的最长连续递降后缀，长度为m
//2.最长后缀之前那个数；最长后缀中最小的比那个数大的数
//3.后缀m个数翻转


int main(){
    int len;
    scanf("%d",&len);
    int* nums = (int*)calloc(len,sizeof(int));
    //读取
    for(int i=0;i<len;i++){
        scanf("%d",&nums[i]);
        
    }
    int count = 0;
    //找出给出的排列的最长连续递降后缀
    for(int i=1;i<len;i++){
        if(nums[len-i-1] < nums[len-i]){
            count = i;
            break;
        }
    }
    //最长后缀之前那个数；最长后缀中最小的比那个数大的数 并交换
    int p = nums[len-count-1];
    for(int i=1;i<=count;i++){
        if(nums[len-i] > p){
            nums[len-count-1] = nums[len-i];
            nums[len-i] = p;
            break;//及时跳出
        }
    }
    //分步骤调试，找出问题！
    printf("%d %d\n",p,count);

    for(int i=0;i<len;i++){
        printf("%d",nums[i]);
        if(i!=len-1) printf(" ");
    }
    printf("\n");

    //翻转
    for(int i=0;i<count / 2;i++){
        //注意索引的处理 i循环到count / 2即可
        int temp = nums[len-i-1];
        nums[len-i-1] = nums[len-count+i];
        nums[len-count+i] = temp;
    }
    //打印
    for(int i=0;i<len;i++){
        printf("%d",nums[i]);
        if(i!=len-1) printf(" ");
    }
    printf("\n");
    return 0;
}

```
