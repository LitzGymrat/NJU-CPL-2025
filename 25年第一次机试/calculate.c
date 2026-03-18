#include <stdio.h>
#include <stdlib.h>
#include <math.h>
// 1.读取班级人数
// 创建分数数组
// 2.读取全部成绩
// 处理缺考者：删去；score处理为-1；后期判断处理
// 判断是否全员缺考
// 3.计算平均值
// 4.计算标准差
// 5.创建偏差值数组进行运算&储存

float std_cal(float *valid_score, int count, float average)
{
    float sum = 0;
    for (int i = 0; i < count; i++)
    {
        sum += (valid_score[i] - average) * (valid_score[i] - average);
    }
    return sqrt(sum / count);
}

// 格式化输出
int main()
{
    int n;
    scanf("%d", &n);
    float *score = (float *)calloc(n + 1, sizeof(float));
    float *valid_score = (float *)calloc(n + 1, sizeof(float));
    float sum = 0;
    int count = 0;
    int j = 0;
    int valid = 0;
    for (int i = 0; i < n; i++)
    {
        scanf("%f", &score[i]);
        if (score[i] != -1)
        {
            valid = 1;
            valid_score[j] = score[i];
            j++;
            sum += score[i];
            count++;
        }
    }
    float average;
    if (valid == 0)
    {
        average = 0;
    }
    else if (valid != 0)
        average = sum / count;

    float std;
    if (valid == 0)
    {
        std = 0;
    }
    else if (valid)
    {
        std = std_cal(valid_score, count, average);
    }
    // 创建偏差值
    float *de = (float *)calloc(n + 1, sizeof(float));
    for (int i = 0; i < n; i++)
    {
        if (score[i] == -1)
        {
            i++;
        }
        if (score[i] != -1)
        {
            if (std == 0)
            {
                de[i] = 50;
            }
            else if (std != 0)
                de[i] = 50 + 10 * (score[i] - average) / std;
        }
    }

    // 打印
    printf("Average:%8.2f\n", average);
    printf("StdDev:%8.2f\n", std);

    printf("No.%8s%12s\n", "Score", "Deviation");
    for (int i = 0; i < n; i++)
    {
        if (score[i] != -1)
        {
            printf("%d    %.1f    %.2f\n", i + 1, score[i], de[i]);
        }
        else if (score[i] == -1)
        {
            printf("%d    Absent    N/A\n", i + 1);
        }
    }
    return 0;
}
