#include <stdio.h>
#include <stdlib.h>

//使用bsearch
//前提：有序数组（可以是各种类型，结构体，整型，浮点。。。）

// void *bsearch(const void *key,          // 要查找的目标元素的指针
//               const void *base,         // 数组首地址
//               size_t nmemb,             // 数组元素的个数
//               size_t size,              // 每个元素的大小（字节数）
//               int (*compar)(const void *, const void *)); // 比较函数指针

//1.构建比较函数（根据需要查找的类型处理）
//2.求出数组长度
//3.传参
//4.返回：查找目标的指针
//5.求下标：指针运算相减即可。

//构建比较函数
//key : 需要查找的数对应指针;elem：查找的元素对应指针
int compare(const void* key,const void* elem){

    // int k = *key;
    // int e = *elem;/
    //不能直接用Void类型指针解引用初始化，需要先做类型转换，编译器，才知道是什么
    int k = *(int*)key;
    int e = *(int*)elem;
    //返回值：默认处理升序排列的数组：
    if(k < e) return -1;
    else if(k > e) return 1;
    else if(k == e) return 0;
    //小于0，往左搜；大于0，往右搜

}

int main(){

    int num_elements,q;
    scanf("%d %d",&num_elements,&q);
    int* elements = (int*)calloc(num_elements,sizeof(int));

    //读取数组
    for(int i=0;i<num_elements;i++){
        scanf("%d",&elements[i]);

    }

    int target;
    int target_index;
    int* target_p;
    //遍历处理多次询问
    for(int i=0;i<q;i++){
        scanf("%d",&target);
        target_p = bsearch(&target,elements,num_elements,sizeof(int),compare);
        if(target_p != NULL){
            target_index = target_p - elements;
        }
        else{
            target_index = -1;
        }
        printf("%d\n",target_index);

    }



    free(elements);
    return 0;
}