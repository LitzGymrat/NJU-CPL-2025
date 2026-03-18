# Bye-JonaBell.c

**文件路径**: `C:\C_language\nju_oj\23年机试\Bye-JonaBell.c`

**文件类型**: C 文件

## 代码内容

```c
#include <stdio.h>
#include <stdlib.h>


int Jonabell(int n,int k){
    int result = 0;
    for(int i = 2;i<=n;i++){
        result = (result + k) % i;

    }
    return result + 1;

}



int Jonabell_complex(int n,int k,int b,int l){
    //构建一个储存生命量的数组
    int* life = (int*)calloc(n,sizeof(int));
    for(int i=0;i<n;i++){
        life[i] = l;

    }
    //索引遍历
    //构建一个记录水枪设计次数的变量，到了就退出循环
    int count = 0;
    int index = 0;
    //维护水枪最大子弹数目
    int max = b;
    //自己记不计数？？？？
    //第一次自己算数，后面跳一个才算，情况不一样！！！
    int first = 1;
    while(1){
        //标示变量的位置！！！！！只使用一次，放在循环外部
        //先采用0索引约定

        //数组逐步递进的算法！
        //生命变量维护思路！
        //
        for(int i = 1;i<=k;i++){
            index = (index + 1) % n;
            printf("%d\n",index);
            if(first){
                index -= 1;
                first = 0;
            }
            //模运算处理边界！
            //若为0则继续环形前进！！
            if(life[index] == 0){
                while(life[index % n] == 0){
                     index = (index + 1) % n;
                     printf("留神！%d\n",index);
                }
            }
        }
        //中途输出索引进行调试
        
        
        if(b > 0 && life[index] > 0){
            life[index]--;
            b--;
            count++;
            

        }else if(b == 0){
            b = max;
            
        }

        //调试
        for(int i = 0;i<n;i++){
            printf("%d ",life[i]);

        }
        printf("\n");
        //水枪射够了，跳出
        if(count == l*n- 1) break;
    }
    //遍历找到幸存者
    int survivor;
    for(int i=0;i<n;i++){
        if(life[i] != 0){
            survivor = i;
        }
    }

    //调整回1索引，返回
    return survivor + 1;


}

int main(){
    int n,k,b,l;
    scanf("%d %d %d %d",&n,&k,&b,&l);
    printf("%d\n",Jonabell_complex(n,k,b,l));
    return 0;

}
```
