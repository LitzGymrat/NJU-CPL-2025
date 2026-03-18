# 3_print_hex.c

**文件路径**: `C:\C_language\nju_oj\第二次\3_print_hex.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
void print_hex_with_space(unsigned int value){//留意题干数据类型：无符号整型
    for(int i = 3;i>=0;i--){
        int step = i*8;
        unsigned char byte = (value >> i*8) & 0xFF;//char一个字符--一个字节 8位
        //每次移动8位--两个十六进制数字
        printf("%02x",byte);//大小写留意！
        if(i != 0) printf(" ");
    }
    printf("\n");//最后的换行符
}
void print_hex(unsigned int value){
    printf("0x%08x:  ",value);
}
int main(){
    unsigned int a,b;
    scanf("%u %u",&a,&b);//使用%u读取无符号整型
    print_hex(a);
    print_hex_with_space(b);
    return 0;
}

```
