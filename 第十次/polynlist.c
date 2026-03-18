#include <stdio.h>
#include <stdlib.h>

//构建一个多项式相乘函数
//遍历相乘，利用索引对应阶数，存储到resukt中。

void poly_multiplier(int l1,int l2,int* p1,int* p2,int* result){

    
    //相乘相加
    //注意最高阶取等
    for(int i=0;i<=l1;i++){
        for(int j=0;j<=l2;j++){
            //i+j = 相乘的阶数
            //这里索引对应阶数
            result[i+j] += p1[i] * p2[j];
        
    }
    }



}

void poly_add(int l1,int l2,int* p1,int* p2,int* result){
    //取较大的阶数，作为结果的阶数
    int l = (l1 > l2) ? l1 : l2;
    for(int i=0;i<=l;i++){
        //初始化数组的时候，两个数组都按照大的阶数去分配内存，初始化为0，方便相加
        //所以这里两个数组都遍历到l，不越界
        result[i] = p1[i] + p2[i];

    }

}

void poly_minus(int l1,int l2,int* p1,int* p2,int* result){
    //取较大的阶数，作为结果的阶数
    int l = (l1 > l2) ? l1 : l2;
    for(int i=0;i<=l;i++){
        //初始化数组的时候，两个数组都按照大的阶数去分配内存，初始化为0，方便相加
        //所以这里两个数组都遍历到l，不越界
        result[i] = p1[i] - p2[i];
        
    }

}
//多项式打印函数
void poly_print(int* result,char* variable,int l_m){
    for(int i=l_m;i>=0;i--){
        //索引对应阶数
        //系数不为0
        //分类讨论，需要
        //负数直接输出，正数加正号(不是第一个)；1不输出；-1加负号
        if(result[i] != 0 && i != 0 && i != 1){
            if(result[i] > 0){
                //系数为一，不输出系数
                if(result[i] == 1){
                    //保证最高次项不为0
                    if(i!=l_m){
                        printf("+%s^%d",variable,i);
                    }
                    else{
                        printf("%s^%d",variable,i);
                    }
                }
                else if(result[i] != 1) {
                    if(i!=l_m){
                        printf("+%d%s^%d",result[i],variable,i);
                    }
                    else{
                        printf("%d%s^%d",result[i],variable,i);
                    }
                }
            }
            else if(result[i] < 0){
                if(result[i] == -1){
                    printf("-%s^%d",variable,i);
                }
                else if(result[i] != -1){
                    //直接打印负数
                    printf("%d%s^%d",result[i],variable,i);
                }
            }
        }
        else if(result[i] == 0){
            //系数为0，无事发生
        }

        //次幂为1的特判
        else if(result[i] != 0 && i == 1){
            //不需要加次幂
            //分为：是最高次项和非最高次项
            //系数是否为+-1...
            if(result[i] > 0){
                //系数为一，不输出系数
                if(result[i] == 1){
                    //保证最高次项不为0
                    if(i!=l_m){
                        printf("+%s",variable);
                    }
                    else{
                        printf("%s",variable);
                    }
                }
                else if(result[i] != 1) {
                    if(i!=l_m){
                        printf("+%d%s",result[i],variable);
                    }
                    else{
                        printf("%d%s",result[i],variable);
                    }
                }
            }
            else if(result[i] < 0){
                if(result[i] == -1){
                    printf("-%s",variable);
                }
                else if(result[i] != -1){
                    //直接打印负数
                    printf("%d%s",result[i],variable);
                }
            }

        }

        //常数项，而且系数不为0，直接输出常数 

        else if(result[i] != 0 && i == 0){
            //考虑正负
            if(result[i] > 0){
                printf("+%d",result[i]);
            }
            else if(result[i] < 0){
                printf("%d",result[i]);
            }
        }


    }
    //最后换行
    printf("\n");
}

void clean_result(int* result,int l_m){
    for(int i=0;i<=l_m;i++){
        result[i] = 0;
    }
}

int main(){
    int l1,l2;
    scanf("%d %d",&l1,&l2);
    char str[20];
    scanf("%s",str);
    int l_max = (l1 > l2) ? l1 : l2;

    //分配内存
    //原来分配l_max出现堆溢出？
    //问题:需要的总空间是l_max+1....注意索引最大和内存最大的差异
    //想清楚，开够内存：精准分配
    int* p1 = (int*)calloc(l_max+1,sizeof(int));
    int* p2 = (int*)calloc(l_max+1,sizeof(int));
    //稍微开大一点 l1 + l2 + 10
    int* result = (int*)calloc(l1 + l2 + 10,sizeof(int));
    //分别读取
    //总数量 ： 阶数+1；小于等于
    //从高位开始读取
    for(int i=l1;i>=0;i--){
        scanf("%d",&p1[i]);
    }
    for(int i=l2;i>=0;i--){
        scanf("%d",&p2[i]);
    }

    //加
    poly_add(l1,l2,p1,p2,result);
    
    poly_print(result,str,l_max);
    clean_result(result,l_max);
    //减
    poly_minus(l1,l2,p1,p2,result);
    poly_print(result,str,l_max);
    clean_result(result,l_max);

    //乘
    poly_multiplier(l1,l2,p1,p2,result);
    poly_print(result,str,l1 + l2);


    //释放内存
    free(p1);
    free(p2);
    free(result);
    return 0;
}