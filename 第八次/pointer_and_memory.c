#include <stdio.h>

int main(){
    int hex;
    //读入十六进制数，也是Int类型，就是换一下占位符
    scanf("%x",&hex);
    //内存储存的只是字节，数据类型取决于人为定义的指针读取方式
    //强制转换！用不同的方式解释内存！取决于指针：解释器
    //先取地址符，然后转换，然后再解引用
    printf("%d\n",hex);
    printf("%u\n",*(unsigned int*)&hex);
    printf("%.6f\n",*(float*)&hex);
    printf("%.3e\n",*(float*)&hex);
    return 0;
}