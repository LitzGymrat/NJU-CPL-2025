# 8_map.c

**文件路径**: `C:\C_language\nju_oj\第一次\8_map.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <math.h>
int main(){
    int xA,xB,yA,yB;
    scanf("%d %d",&xA,&yA);
    scanf("%d %d",&xB,&yB);//最后还放\n会导致它需要读取到非空白字符才结束语句
    double d = 0;
    //pow运用对数和指数 没必要在平方时整复杂
    int dx = xB-xA;//引入中间变元 计算更清晰 atan2为向量计算 注意方向xB -xA：A指向B计算夹角
    int dy = yB-yA;
    //d = sqrt((double)dx*dx+dy*dy);//虽然sqrt会转换double,加一个可读性更好
    d = hypot(dx,dy);//使用hypot专门工具 避免溢出
    double arc;

          //输入整数时谨慎！整数除法！
    double rad  = atan2(dy,dx);//有乘除时留意运算优先级 先纵坐标后横坐标：与正半轴夹角
    //变化的几何关系考察：相加等于90度
    arc = fmod(90 - (rad/acos(-1)) * 180 + 360,360); //ccos -1 得到pai 运用Fmod浮点数求余，进行2pai的矫正
        //考虑输出范围均为正：加一个2pai后取余保证正数    
    //atan得到弧度 且只考虑-pai/2 到pai / 2
        //atan2强大，对所有输入有效!,给出厚度
        //atan2可以处理负pai到pai，输入坐标给出夹角考虑两者正负，返回和x轴夹角弧度值 对所有输入有效！
        //除零错误！
    
    printf("%.4f %.4f\n",d,arc);
    return 0;
}
```
