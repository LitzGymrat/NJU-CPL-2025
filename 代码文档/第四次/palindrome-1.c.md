# palindrome-1.c

**文件路径**: `C:\C_language\nju_oj\第四次\palindrome-1.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>

void palindrome_adjust(char* str,int len){
    for(int i = 0;i< len;i++){
        if(str[i] == '?') str[i] = str[len-1-i];
    }
    

}

int main(){
    int len;
    scanf("%d",&len);
    char* str = (char*)malloc((len+1) * sizeof(char));
    if(!str) exit(1);
    scanf("%s",str);
    palindrome_adjust(str,len);
    printf("%s\n",str);
    
    
    
    free(str);
    return 0;
}
```
