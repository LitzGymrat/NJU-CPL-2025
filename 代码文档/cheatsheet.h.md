# cheatsheet.h

**文件路径**: `C:\C_language\nju_oj\cheatsheet.h`

**文件类型**: H 文件

## 代码内容

```c
// 工具库头文件：机试常用算法与小工具（纯函数风格）
// 约定：
// - 所有函数不修改输入参数；
// - 需要返回序列/矩阵时，返回新分配的数据，调用方负责 free；
// - 所有注释为中文简体；
// - 仅使用标准 C 库；

#ifndef CHEATSHEET_H
#define CHEATSHEET_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

// ===== 强类型返回结构 =====
typedef struct {
    int *data;           // 动态分配的数组
    size_t length;       // 元素个数
} IntArray;

typedef struct {
    char *data;          // 动态分配的 C 字符串（以'\0'结尾）
    size_t length;       // 不含终止符的长度
} Str;

typedef struct {
    int64_t *data;       // 行主序，元素类型使用 64 位整型，降低溢出风险
    size_t rows;
    size_t cols;
} Matrix;

typedef struct {
    IntArray arr;        // 若不存在下一排列则 length 为 0，data 为 NULL
    bool exists;         // 是否存在下一排列
} PermutationResult;

// ===== 内存/资源辅助 =====
// 释放 IntArray 持有的内存
void free_int_array(IntArray a);
// 释放 Str 持有的内存
void free_str(Str s);
// 释放 Matrix 持有的内存
void free_matrix(Matrix m);

// ===== 字符串/字符处理 =====
// 倒序并大小写互转，返回新字符串（仅处理英文字母大小写，其余原样保留）
Str reverse_and_toggle_case(const char *s);
// 判断是否为回文（严格相等）
bool is_palindrome(const char *s);
// 回文镜像补全：输入包含'?'的字符串，返回将'?'替换为对称位后的新字符串
Str palindrome_mirror_fill(const char *s);

// ===== 排序（返回新数组，不修改输入） =====
IntArray bubble_sort_copy(const int *a, size_t n);
IntArray insertion_sort_copy(const int *a, size_t n);
// 计数排序：需提供最大值 max_value（假设元素均为 [0, max_value]），否则返回空数组
IntArray counting_sort_copy(const int *a, size_t n, int max_value);

// ===== 搜索/查找 =====
// 二分查找（有序升序数组），返回下标，未找到返回 -1
int binary_search_first(const int *a, size_t n, int target);

// ===== 序列变换 =====
// 下一排列：若存在，返回新的排列；若不存在则 exists=false
PermutationResult next_permutation_copy(const int *a, size_t n);

// ===== 二维矩阵运算（均返回新矩阵） =====
// 创建零矩阵（rows x cols）
Matrix matrix_zeros(size_t rows, size_t cols);
// 加/减/乘/转置
Matrix matrix_add(const Matrix *A, const Matrix *B);
Matrix matrix_sub(const Matrix *A, const Matrix *B);
Matrix matrix_mul(const Matrix *A, const Matrix *B);
Matrix matrix_transpose(const Matrix *A);

// ===== 棋盘/网格小工具 =====
// 判断 n x n 棋盘上是否存在某个值 val 的连续 k 个（横/竖/主对角/副对角）
bool has_k_in_a_row_square(const int *board, size_t n, int val, size_t k);

// ===== 进制与数学 =====
// 十进制转“平衡五进制”字符串：-2 用 'Y'，-1 用 'Z'，其余 0/1/2 字符表示
Str to_balanced_base5_str(int64_t x);
// 朴素判素数（x>=2）
bool is_prime_int64(int64_t x);
// 绝对素数：x 为素数且其十进制反转值也为素数
bool is_absolute_prime(int64_t x);

// ===== 经典问题 =====
// 约瑟夫问题（从 0 到 n-1，步长 k），返回最后存活者编号
int josephus_last(int n, int k);

#endif // CHEATSHEET_H





```
