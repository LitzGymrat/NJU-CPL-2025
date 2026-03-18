#include <stdio.h>
#include <string.h>
#include <stdlib.h>



//1.编写字典序比较函数：strcmp:逐位的ASCII码值比较。
//s1<s2返回负值，反之返回正值，相等返回0
//2.字符串比较：传入的是二级指针，需要先做二级指针类型转换，再解引用

//3.strtok，分隔字符串
//4.采用字符串数组，随着strtok分割，替换，储存每次的开头地址。索引递增。

//qsort传给比较函数的是待比较对象的指针，
//这里传入qsort字符串数组，对应是字符串的指针，也就是二级指针
//const void
int compare(const void* a,const void* b){
    char* s1 = *(char**) a;
    char* s2 = *(char**) b;
    return (strcmp(s1,s2));
}
    //构建字符串数组储存子串（现在是空指针）
    //需要传指针，（strtok赋值）用指针数组，会比二维数组或指针数组 + 动态分配方便
    char *str_split[100];
    char str_original[1000000];
    
    
    int main(){
    //分割的字符，是给定的。。。审题。。
    //使用字符数组：贴合strtok需要传入Char*类型，更加通用，适配多个字符的分隔符
    //直接&c不行：按照char*的规则读取没有终止符'\0'，容易越界
    //%s:scanf自动加上'\0'
    char c_split[10];
    scanf("%s",str_original);
    scanf("%s",c_split);
    
    //strtok每次返回分隔符前面那个片段的开头指针！
    char *token = strtok(str_original,c_split);
    int i = 0;
    while(token != NULL){
        //索引自增大法。顺便记录个数（后增）
        str_split[i++] = token;

        token = strtok(NULL,c_split);
    }

    qsort(str_split,i,sizeof(char*),compare);

    for(int j=0;j<i;j++){
        printf("%s\n",str_split[j]);
    }

    return 0;
}
