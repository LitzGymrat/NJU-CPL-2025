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