# balance.c

**文件路径**: `C:\C_language\nju_oj\24年第一次机试\balance.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>

int trans_to_balance_5(int n){
    int count = 0;
    while(n > 0){
        int i = 0;
        int remainder = n % 5;
        n /= 5;
        switch(remainder){
            case 0:
                // result[i] = 0;
                
                break;
            case 1:
                // result[i] = 1;
                count += 1;
                break;
            case 2:
                // result[i] = 2;
                count += 2;
                break;
            case 3:
                // result[i] = 'Y';
                count += 2;
                n++;
                break;
            case 4:
                // result[i] = 'Z';
                count += 1;
                n++;
                break;
        }
    }
    return count;
}

int main(){
    int n;
    scanf("%d",&n);
    printf("%d\n",trans_to_balance_5(n));
    return 0;

}
```
