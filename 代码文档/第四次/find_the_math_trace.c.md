# find_the_math_trace.c

**文件路径**: `C:\C_language\nju_oj\第四次\find_the_math_trace.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//复杂？数学建模启动！
int main(){
    int n;
    scanf("%d",&n);
    for(int i = 1;i*i <= n;i++){
        printf("%d ",i*i);
    }
    printf("\n");
    return 0;
}
```
