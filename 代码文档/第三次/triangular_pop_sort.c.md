# triangular_pop_sort.c

**文件路径**: `C:\C_language\nju_oj\第三次\triangular_pop_sort.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

//冒泡排序：确保从大到小：用排序打破对称性 方便不对称的判断
void sort(long long int* sides){ //修改数组内容：传入数组名：退化成第一个元素指针，后续
                        //在连续内存中，可以有每个元素的地址进行修改值，相当于指针传递！
                        //若要修改第一个元素指针的指向，才需要传入二级指针
    //1->2,2->3,1->3
    if(sides[0] > sides[1]){
        long long int temp = sides[0];
        sides[0] = sides[1];
        sides[1] = temp;
    }
    if(sides[1] > sides[2]){
        long long int temp = sides[1];
        sides[1] = sides[2];
        sides[2] = temp;
    }
    //冒泡排序：每次减少一个单位：每一轮 相邻交换，把最大元素推到末尾
    //每一次都从头开始推，推的次数逐渐减少。
    if(sides[0] > sides[1]){
        long long int temp = sides[0];
        sides[0] = sides[1];
        sides[1] = temp;
    }
}


int main(){
    //整型溢出风险 10000*10000。调整好调整相应读取占位符
    long long int sides[3];//数组需要初始化大小
    scanf("%lld %lld %lld",&sides[0],&sides[1],&sides[2]);
    sort(sides);
    long long int a = sides[0],b = sides[1],c = sides[2];
    //1.判断能否构成三角形
    if(a + b <= c){
        puts("not triangle");
        return 0;
    }
    //2.判断是否构成等边三角形
    if(a == b && b == c){ //c不支持连续比较
        puts("equilateral triangle");
        return 0;
    }
    //3.判断是否构成直角三角形
    if(a*a + b*b == c*c){
        puts("right triangle");
        return 0;
    }
    //4.钝锐 等腰判断

    if(a*a + b*b > c*c){
        printf("acute ");
    }
    else if(a*a + b*b < c*c){
        printf("obtuse ");
    }
    if(a==b || b==c || a==c){//代码清晰度
        printf("isosceles ");
    }
    puts("triangle");


    return 0;
}
```
