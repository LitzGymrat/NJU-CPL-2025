# exclusive_or.c

**文件路径**: `C:\C_language\nju_oj\第三次\exclusive_or.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
//异或的本质：求异:计数问题。
int main(){
    int n,a;
    scanf("%d",&n);
    int result = 0;
    //a^0 = a,a^a = 0,
    for(int i = 0;i < 2*n-1;i++){
        scanf("%d",&a);
        result ^= a;
    }
    printf("%d\n",result);
    return 0;
}
```
