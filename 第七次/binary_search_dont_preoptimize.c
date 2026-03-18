#include <stdio.h>
#include <stdlib.h>

//外层一个循环，两个条件判断：哈基米数量和天数和。
//相信CPU！先简单！条件预判的快速！N到N-R意义不大。预处理的工程反而麻烦
int check(long long *cats,long long L,long long R,long long N,long long M,long long D){
    long long num_of_ha = 0;
    long long sum_of_d = 0;
    //先想简单的算法simple！
    for(int i=0;i<N;i++){
        //筛选ha
        if(cats[i] > L && cats[i] < R){
            num_of_ha++;
            sum_of_d += (cats[i] - L);
        }

    }


    //看这里的L是否符合条件，检查函数
    return (num_of_ha >= M && sum_of_d >= D) ? 1 : 0; 


}

//内层一个二分：试探左边界，贪心条件二分
int main(){

    long long N,R,M,D;
    // scanf("%lld,%lld,%lld,%lld",&N,&R,&M,&D);
    //格式字符串不是说加逗号，根据题目输入要求用空格隔开
    scanf("%lld %lld %lld %lld",&N,&R,&M,&D);
    long long* cats = (long long*)calloc(N,sizeof(long long));
    for(int i=0;i<N;i++){
        scanf("%lld",&cats[i]);

    }
    //就连着全部猫一起去做，你这里再预处理徒增复杂度，计算机是很强大的。

    //二分查找符合条件的临界值
    long long left = 0;
    //二分查找：边界的留神！右边界是数目？还是天数最大？这里是找一个天数临界点！
    long long right = R;
    long long mid;
    long long L = -1;
    while(left <= right){
        mid = left + (right - left) / 2;

        //看是否符合
        if(check(cats,mid,R,N,M,D)){
            //符合，先存下来，再增大一点，看看如何:向右查找
            L = mid;
            left = mid+1;

            
        }
        else{
            //不符合，向左去找
            right = mid-1;
        }


    }
    printf("%lld\n",L);
    //释放内存
    free(cats);
    return 0;

}