# reverse.c

**文件路径**: `C:\C_language\nju_oj\23年机试\reverse.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int main(){
    int len;
    scanf("%d",&len);
    char* str = (char*)calloc(len+2,sizeof(char));
    for(int i=len - 1;i>=0;i--){
        scanf(" %c",&str[i]);
        if(isupper(str[i])){
            str[i] += 32;

        }
        //分支中if跟else if的选取！两个if会覆盖！
        else if(islower(str[i])){
            str[i] -= 32;

        }



    }
    // printf("%d\n",'A' - 'a');打印探测相对关系！
    printf("%s",str);
    return 0;




}
```
