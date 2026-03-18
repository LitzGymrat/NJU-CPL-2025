#include <stdio.h>
#include <math.h>
int main(){
    double P_1,P_2;
    double n = pow(5280,3);
    double m = pow((236674 + 30303*sqrt(61)),3);
    P_1 = log(n * m +744) / sqrt(427);
    P_2 = 4*(6*atan(1.0 / 8.0) + 2*atan(1.0 / 57.0) + atan(1.0 /239.0));
    printf("%.15f\n%.15f\n",P_1,P_2);
    return 0;
}
//最后乘4 ：运算优先级问题 加上大括号