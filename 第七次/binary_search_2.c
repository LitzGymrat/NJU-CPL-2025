#include <stdio.h>
#include <stdlib.h>

//0.编写一个qsort升序排序
//1.对天数进行升序排序
//2.排序好，二分查找满足m
//3.二维前缀和计算超出天数
//先试试把。

int compare_longs(const void* a, const void* b)
{
    //留神数据范围
    long long arg1 = *(const long long*)a;
    long long arg2 = *(const long long*)b;
 
    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
 
    
}

//qsort(ints, size, sizeof(int), compare_ints);

//if count -m-1>0;
//Lmax_1 = ordered_hajimi_and_heart[count-m-1];

//前缀和计算
void perfix_calculate(long long *ordered_hajimi_and_heart,long long* sum,long long count){
    sum[0] = ordered_hajimi_and_heart[0];
    for(int i=1;i<count;i++){
        sum[i] = sum[i-1] + ordered_hajimi_and_heart[i];

    }

}
//内层二分:找到比选定值天数多的猫：哈基米
//对整个猫猫进行二分查找！
long long get_max_index(long long *ordered_hajimi_and_heart,long long target_val,long long right){
    //肯定能成功。
    long long left = 0;
    
    long long max_index = -1;
    while(left <= right){
        long long mid = left + ((right - left)>>1);
        //计算哈基米对应天数超出的量。通过前缀和查询比较
        //超出的量！不止前缀和！
        
        if(ordered_hajimi_and_heart[mid] <= target_val){
            left = mid + 1;
            
        }                           //哈基米是开区间！
        else if(ordered_hajimi_and_heart[mid] > target_val){
            //符合条件，找找能不能再小一点，找到天数最少的符合条件的索引
            //每次迭代
            max_index = mid;
            right = mid - 1;
        }
    }
    //返回：满足天数大于目标值的最小索引
    return max_index;
}



long long max_condition_m(long long *ordered_hajimi_and_heart,long long target,long long count,long long* sum,long long L_max_1,long long m){
    long long left = 0;
    
    long long max = -1;
    //以满足第一个条件的最大值为右边界开始二分
    long long right = L_max_1;
    long long out_sum = 0;
    long long num_hajimi = 0;
    long long sum_index_min = 0;
    //先把要用的变量初始化好！
    //外层二分，找到最少相应天数
    while(left <= right){
        long long mid = left + ((right - left)>>1);
        //让get_max_index遍历整个猫猫：不要在观测阶段强加结果约束
        //先看到它，然后根据返回值调整。
        //否则可能导致观测的信息不完全导致出问题。
        long long index_min = get_max_index(ordered_hajimi_and_heart,mid,count - 1);
        //前缀和对应留意：包含性，应用sum[index_min-1]求出所有哈基米 总数量为索引相减+1，但不是前缀和调整后的索引。，算清楚:count - 1 - index_min +1 = count -index_mind
        //出现"[index_min-1]"这种索引，越界留意！加个特判！考虑取值全部都是哈基米的情况

        //得到观测结果，分类处理
        //查找到了，检查一下
        if(index_min != -1){
            num_hajimi = count - index_min;//count - 1 - index_min + 1
            //算出超出和，做多条件的二分！
            sum_index_min = (index_min == 0) ? 0 : sum[index_min-1];
            out_sum = sum[count-1] - sum_index_min - (count - index_min ) * mid; 
            
            // if(num_hajimi >= m){
            //     //符合要求，尝试再增大L
            //     //这里找到了index_min:是保证大于m的天数最少的哈基米！
            //     if(out_sum >= target){
            //         //达到目标，符合要求，看看有没有更大的！求最大值！
            //         max = mid;
            //         left = mid + 1;
            //     }
            //     else if(out_sum < target){
            //         //虽然m满足，但是超出和不满足，试试小一点的
            //         right = mid - 1;
            //     }

            // }
            // else if(num_hajimi < m){
            //     //不符要求，减小L
            //     right = mid - 1;

            // }


        }
        else if(index_min == -1){
            //未查找到，参数就按哈基米为0去算，后续逻辑整合就行
            num_hajimi = 0;
            out_sum = 0;

        }
        //第一部分：配置好参数：两种情况
        //第二部分进行双条件二分
        if(num_hajimi >= m){
                //符合要求，尝试再增大L
                //这里找到了index_min:是保证大于m的天数最少的哈基米！
                if(out_sum >= target){
                    //达到目标，符合要求，看看有没有更大的！求最大值！
                    max = mid;
                    left = mid + 1;
                }
                else if(out_sum < target){
                    //虽然m满足，但是超出和不满足，试试小一点的
                    right = mid - 1;
                }

            }
            else if(num_hajimi < m){
                //不符要求，减小L
                right = mid - 1;

            }









        

    }
    
    
    //这里返回天数！
    return max;
}


long long get_max_L(long long * ordered_hajimi_and_heart,long long target,long long count,long long m,long long * sum){
    //0.判断第一个条件，给出一个最值1
    long long L_max_1;
    //不对啊不对啊！注意开区间！满足M-1的值再-1即可！！！
    if(count - m >= 0){
        //不是索引！是对应天数！数据 or 索引！
        L_max_1 = ordered_hajimi_and_heart[count - m] - 1;
    }
    else if(count - m  < 0){
        //失败返回-1，避开数组索引
        return -1;
    }
    //1.计算前缀和
    perfix_calculate(ordered_hajimi_and_heart,sum,count);

    //带入找第二个最大值
    long long L_max = max_condition_m(ordered_hajimi_and_heart,target,count,sum,L_max_1,m);
    

    //返回有效值或者-1
    return L_max;

}


int main(){
    long long n,r,m,target;
    scanf("%lld %lld %lld %lld",&n,&r,&m,&target);
    long long *hajimi_and_heart = (long long*)calloc(n,sizeof(long long));
    long long *sum = (long long*)calloc(n,sizeof(long long));
    //读取直接加个判断把钩子青梅猫ban了
    long long current_day;
    int i = 0;
    int j = 0;
    while(i<n){
        scanf("%lld",&current_day);
        if(current_day < r && current_day > 0){
            //只读取偷心和哈基米
            //0.先把青梅猫gank，删繁就简，抓主要矛盾
            hajimi_and_heart[j] = current_day;
            j++;
        }
        i++;
    }
    //while计数。。。。j多加了一个，已经是元素个数啦！，qsort第二个参数：元素个数！！！！
    qsort(hajimi_and_heart, j, sizeof(long long), compare_longs);
    //做了筛选读取：数量会有变化！传参调整！j
    //while计数。。。。j多加了一个，已经是元素个数啦！
    long long max = get_max_L(hajimi_and_heart,target,j,m,sum);
    printf("%lld\n",max);
    free(hajimi_and_heart);
    return 0;
    
}