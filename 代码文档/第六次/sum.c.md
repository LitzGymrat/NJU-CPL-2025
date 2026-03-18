# sum.c

**文件路径**: `C:\C_language\nju_oj\第六次\sum.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <math.h>
int sum(int n,int t){
    int result = 0;
    int num = 0;
    for(int i=0;i<n;i++){
        num += t * pow(10,i);
        result += num;
    }
    return result;

}
int main(){
    int n,t;
    
    scanf("%d %d",&n,&t);
    printf("%d\n",sum(n,t));
    return 0;
}
```
