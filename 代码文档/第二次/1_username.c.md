# 1_username.c

**文件路径**: `C:\C_language\nju_oj\第二次\1_username.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <string.h>
int main(){
    char str[102];
    fgets(str,sizeof(str),stdin);//fget；专业读取文件中一行完整文字。stdin表示键盘输入
    //但是会读换行符！（容量足够的情况下，不过这里就一定会。）需要在末尾去除。
//scanf设计初衷：读取多个数据项：1.遇到第一个非空开始读取，直到再遇到空格。2.John smith 如果一个%s读完，不符和要求。
    //fgets:读到size-1停止，增加停止符在最后
    //先检查换行符有就删，再查字符串长度
    str[strcspn(str,"\n")] = '\0';
    int length = strlen(str);
    //把最后的换行符改为终止符
    printf("%d\n",length);
    printf("\"%.20s\"\n",str);//%.20s 输出换行符
    return 0;//安全结束！
}
```
