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