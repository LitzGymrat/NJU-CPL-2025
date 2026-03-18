# 1_3variables_oj.c

**文件路径**: `C:\C_language\nju_oj\第一次\1_3variables_oj.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <math.h>
#include <float.h>
double cube_root(double x){
    return (x >=0) ? cbrt(x) : -cbrt(-x);
}
int main() {
    int p,q;
    if (scanf("%d %d",&p,&q) != 2) return 0;
    double q_half = q/2.0;
    double p_third = p/3.0;
    double term_1 = q_half*q_half;
    double term_2 = p_third*p_third*p_third;
    double delta = term_1 + term_2;
    double scale = fmax(fabs(term_1),fabs(term_2));
    double epsilon = fmax(64.0*DBL_EPSILON*scale,1e-30);
    if (fabs(delta) < epsilon){
        delta = 0;
    }
    double u = cube_root(-(q_half) + sqrt(fabs(delta)));  
    double v = cube_root(-(q_half) - sqrt(fabs(delta)));  
    double t = u + v;  
    printf("%.3f\n",t);



    
    return 0;
}
```
