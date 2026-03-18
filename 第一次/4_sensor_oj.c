#include <stdio.h>
#include <string.h>
int main(){
    char name[21];
    double frac,factor;
    int pre;
    char unit;
    scanf("%s %d %lf %lf %c",name,&pre,&frac,&factor,&unit);
    double conv = (pre + frac) * factor;                    
    char new_unit = unit - 32;
    double sciEexp = pre + frac;
    if (strlen(name) < 2){
        printf("%s: %d (%.5f) | %.5e %.5f %c\n",name,pre,frac,sciEexp,conv,new_unit);
    }
    else {
        printf("%c%c: %d (%.5f) | %.5e %.5f %c\n",name[0],name[1],pre,frac,sciEexp,conv,new_unit);
    }
    return 0;
}