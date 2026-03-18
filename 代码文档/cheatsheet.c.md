# cheatsheet.c

**文件路径**: `C:\C_language\nju_oj\cheatsheet.c`

**文件类型**: C 文件

## 代码内容

```c
#include "cheatsheet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// ===== 内存/资源辅助 =====
void free_int_array(IntArray a){
    if(a.data){
        free(a.data);
    }
}

void free_str(Str s){
    if(s.data){
        free(s.data);
    }
}

void free_matrix(Matrix m){
    if(m.data){
        free(m.data);
    }
}

// ===== 字符串/字符处理 =====
Str reverse_and_toggle_case(const char *s){
    if(!s){
        Str r = {NULL, 0};
        return r;
    }
    size_t n = strlen(s);
    char *buf = (char*)malloc(n + 1);
    if(!buf){
        Str r = {NULL, 0};
        return r;
    }
    for(size_t i=0;i<n;i++){
        unsigned char ch = (unsigned char)s[n-1-i];
        if(isalpha(ch)){
            if(isupper(ch)) buf[i] = (char)tolower(ch);
            else buf[i] = (char)toupper(ch);
        }else{
            buf[i] = (char)ch;
        }
    }
    buf[n] = '\0';
    Str r = {buf, n};
    return r;
}

bool is_palindrome(const char *s){
    if(!s) return false;
    size_t n = strlen(s);
    for(size_t i=0;i<n/2;i++){
        if(s[i] != s[n-1-i]) return false;
    }
    return true;
}

Str palindrome_mirror_fill(const char *s){
    if(!s){
        Str r = {NULL, 0};
        return r;
    }
    size_t n = strlen(s);
    char *buf = (char*)malloc(n + 1);
    if(!buf){
        Str r = {NULL, 0};
        return r;
    }
    memcpy(buf, s, n+1);
    for(size_t i=0;i<n;i++){
        char a = buf[i];
        char b = buf[n-1-i];
        if(a == '?' && b == '?'){
            buf[i] = 'a';
            buf[n-1-i] = 'a';
        }else if(a == '?'){
            buf[i] = b;
        }else if(b == '?'){
            buf[n-1-i] = a;
        }
    }
    Str r = {buf, n};
    return r;
}

// ===== 排序（拷贝版） =====
IntArray bubble_sort_copy(const int *a, size_t n){
    IntArray r = {NULL, 0};
    if(!a || n==0) return r;
    int *b = (int*)malloc(sizeof(int)*n);
    if(!b) return r;
    memcpy(b, a, sizeof(int)*n);
    for(size_t i=0;i<n;i++){
        bool swapped = false;
        for(size_t j=1;j<n-i;j++){
            if(b[j-1] > b[j]){
                int t = b[j-1]; b[j-1] = b[j]; b[j] = t;
                swapped = true;
            }
        }
        if(!swapped) break;
    }
    r.data = b; r.length = n;
    return r;
}

IntArray insertion_sort_copy(const int *a, size_t n){
    IntArray r = {NULL, 0};
    if(!a || n==0) return r;
    int *b = (int*)malloc(sizeof(int)*n);
    if(!b) return r;
    memcpy(b, a, sizeof(int)*n);
    for(size_t i=1;i<n;i++){
        int key = b[i];
        size_t j = i;
        while(j>0 && b[j-1] > key){
            b[j] = b[j-1];
            j--;
        }
        b[j] = key;
    }
    r.data = b; r.length = n;
    return r;
}

IntArray counting_sort_copy(const int *a, size_t n, int max_value){
    IntArray r = {NULL, 0};
    if(!a || n==0 || max_value < 0) return r;
    size_t k = (size_t)max_value + 1;
    size_t *cnt = (size_t*)calloc(k, sizeof(size_t));
    if(!cnt) return r;
    for(size_t i=0;i<n;i++){
        int x = a[i];
        if(x < 0 || x > max_value){
            free(cnt);
            return r; // 输入超范围，返回空
        }
        cnt[(size_t)x]++;
    }
    int *b = (int*)malloc(sizeof(int)*n);
    if(!b){ free(cnt); return r; }
    size_t idx = 0;
    for(size_t v=0; v<k; v++){
        for(size_t c=0;c<cnt[v];c++){
            b[idx++] = (int)v;
        }
    }
    free(cnt);
    r.data = b; r.length = n;
    return r;
}

// ===== 搜索/查找 =====
int binary_search_first(const int *a, size_t n, int target){
    if(!a || n==0) return -1;
    size_t l = 0, r = n; // [l, r)
    while(l < r){
        size_t m = l + (r - l) / 2;
        if(a[m] >= target) r = m;
        else l = m + 1;
    }
    if(l < n && a[l] == target) return (int)l;
    return -1;
}

// ===== 序列变换 =====
PermutationResult next_permutation_copy(const int *a, size_t n){
    PermutationResult pr; pr.arr.data = NULL; pr.arr.length = 0; pr.exists = false;
    if(!a || n==0) return pr;
    int *b = (int*)malloc(sizeof(int)*n);
    if(!b) return pr;
    memcpy(b, a, sizeof(int)*n);
    // 1) 找到最后一个上升位置 i，满足 b[i] < b[i+1]
    ssize_t i = (ssize_t)n - 2;
    while(i >= 0 && b[i] >= b[i+1]) i--;
    if(i < 0){
        free(b);
        return pr; // 已经是最大排列
    }
    // 2) 在后缀中找最后一个 > b[i] 的位置 j
    ssize_t j = (ssize_t)n - 1;
    while(j > i && b[j] <= b[i]) j--;
    // 3) 交换 i, j
    int t = b[i]; b[i] = b[j]; b[j] = t;
    // 4) 反转后缀 [i+1, n)
    ssize_t L = i + 1, R = (ssize_t)n - 1;
    while(L < R){ int tmp = b[L]; b[L] = b[R]; b[R] = tmp; L++; R--; }
    pr.arr.data = b; pr.arr.length = n; pr.exists = true;
    return pr;
}

// ===== 二维矩阵运算 =====
static inline size_t idx2(size_t r, size_t c, size_t cols){ return r*cols + c; }

Matrix matrix_zeros(size_t rows, size_t cols){
    Matrix m; m.rows = rows; m.cols = cols; m.data = NULL;
    if(rows==0 || cols==0) return m;
    m.data = (int64_t*)calloc(rows*cols, sizeof(int64_t));
    return m;
}

Matrix matrix_add(const Matrix *A, const Matrix *B){
    Matrix r = {NULL, 0, 0};
    if(!A || !B || !A->data || !B->data) return r;
    if(A->rows != B->rows || A->cols != B->cols) return r;
    r = matrix_zeros(A->rows, A->cols);
    if(!r.data) return r;
    size_t tot = A->rows * A->cols;
    for(size_t i=0;i<tot;i++) r.data[i] = A->data[i] + B->data[i];
    return r;
}

Matrix matrix_sub(const Matrix *A, const Matrix *B){
    Matrix r = {NULL, 0, 0};
    if(!A || !B || !A->data || !B->data) return r;
    if(A->rows != B->rows || A->cols != B->cols) return r;
    r = matrix_zeros(A->rows, A->cols);
    if(!r.data) return r;
    size_t tot = A->rows * A->cols;
    for(size_t i=0;i<tot;i++) r.data[i] = A->data[i] - B->data[i];
    return r;
}

Matrix matrix_mul(const Matrix *A, const Matrix *B){
    Matrix r = {NULL, 0, 0};
    if(!A || !B || !A->data || !B->data) return r;
    if(A->cols != B->rows) return r;
    r = matrix_zeros(A->rows, B->cols);
    if(!r.data) return r;
    for(size_t i=0;i<A->rows;i++){
        for(size_t k=0;k<A->cols;k++){
            int64_t aik = A->data[idx2(i,k,A->cols)];
            for(size_t j=0;j<B->cols;j++){
                r.data[idx2(i,j,B->cols)] += aik * B->data[idx2(k,j,B->cols)];
            }
        }
    }
    return r;
}

Matrix matrix_transpose(const Matrix *A){
    Matrix r = {NULL, 0, 0};
    if(!A || !A->data) return r;
    r = matrix_zeros(A->cols, A->rows);
    if(!r.data) return r;
    for(size_t i=0;i<A->rows;i++){
        for(size_t j=0;j<A->cols;j++){
            r.data[idx2(j,i,r.cols)] = A->data[idx2(i,j,A->cols)];
        }
    }
    return r;
}

// ===== 棋盘/网格小工具 =====
bool has_k_in_a_row_square(const int *board, size_t n, int val, size_t k){
    if(!board || n==0 || k==0) return false;
    // 横纵
    for(size_t i=0;i<n;i++){
        size_t cnt = 0;
        for(size_t j=0;j<n;j++){
            cnt = (board[idx2(i,j,n)] == val) ? cnt+1 : 0;
            if(cnt >= k) return true;
        }
    }
    for(size_t j=0;j<n;j++){
        size_t cnt = 0;
        for(size_t i=0;i<n;i++){
            cnt = (board[idx2(i,j,n)] == val) ? cnt+1 : 0;
            if(cnt >= k) return true;
        }
    }
    // 主对角线族
    for(ssize_t s = (ssize_t)(-(n-1)); s <= (ssize_t)(n-1); s++){
        size_t cnt = 0;
        for(size_t i=0;i<n;i++){
            ssize_t j = (ssize_t)i - s;
            if(j>=0 && j<(ssize_t)n){
                cnt = (board[idx2(i,(size_t)j,n)] == val) ? cnt+1 : 0;
                if(cnt >= k) return true;
            }
        }
    }
    // 副对角线族
    for(ssize_t s = 0; s <= (ssize_t)(2*(n-1)); s++){
        size_t cnt = 0;
        for(size_t i=0;i<n;i++){
            ssize_t j = (ssize_t)s - (ssize_t)i;
            if(j>=0 && j<(ssize_t)n){
                cnt = (board[idx2(i,(size_t)j,n)] == val) ? cnt+1 : 0;
                if(cnt >= k) return true;
            }
        }
    }
    return false;
}

// ===== 进制与数学 =====
static Str make_empty_str(){ Str s; s.data=NULL; s.length=0; return s; }

Str to_balanced_base5_str(int64_t x){
    // 特判 0
    if(x == 0){
        char *buf = (char*)malloc(2);
        if(!buf) return make_empty_str();
        buf[0]='0'; buf[1]='\0';
        Str s = {buf, 1};
        return s;
    }
    // 先得到普通五进制的“数字”，用动态数组暂存
    int cap = 64;
    int *digits = (int*)malloc(sizeof(int)*cap);
    if(!digits) return make_empty_str();
    int len = 0;
    int64_t v = (x>0)? x : -x; // 先处理绝对值
    while(v > 0){
        if(len >= cap){
            cap *= 2;
            int *nd = (int*)realloc(digits, sizeof(int)*cap);
            if(!nd){ free(digits); return make_empty_str(); }
            digits = nd;
        }
        digits[len++] = (int)(v % 5);
        v /= 5;
    }
    // 转换为平衡五进制（低位到高位处理，允许进位）
    int carry = 0;
    for(int i=0;i<len;i++){
        int d = digits[i] + carry;
        carry = 0;
        if(d <= 2){
            digits[i] = d;
        }else if(d == 3){
            digits[i] = -2; // Y
            carry = 1;
        }else if(d == 4){
            digits[i] = -1; // Z
            carry = 1;
        }else if(d == 5){
            digits[i] = 0;
            carry = 1;
        }
    }
    if(carry){
        if(len >= cap){
            cap += 1;
            int *nd = (int*)realloc(digits, sizeof(int)*cap);
            if(!nd){ free(digits); return make_empty_str(); }
            digits = nd;
        }
        digits[len++] = 1;
    }
    // 若原数为负数，则对每一位取相反“权”，即 d -> -d
    if(x < 0){
        for(int i=0;i<len;i++) digits[i] = -digits[i];
        // 规范化：将可能出现的 -3/-4/-5 继续进位调整
        int i=0; int car=0;
        while(1){
            if(i >= len){
                if(car){
                    int *nd = (int*)realloc(digits, sizeof(int)*(len+1));
                    if(!nd){ free(digits); return make_empty_str(); }
                    digits = nd; digits[len++] = car; car = 0;
                }
                break;
            }
            int d = digits[i] + car; car = 0;
            while(d < -2){ d += 5; car -= 1; }
            while(d > 2){ d -= 5; car += 1; }
            digits[i] = d;
            i++;
        }
    }
    // 转成字符串（高位到低位输出）
    char map[5] = {'Y','Z','0','1','2'}; // 索引: -2->0, -1->1, 0->2, 1->3, 2->4
    char *out = (char*)malloc((size_t)len + 1);
    if(!out){ free(digits); return make_empty_str(); }
    for(int i=0;i<len;i++){
        int d = digits[len-1-i];
        char ch;
        if(d < -2 || d > 2){ ch = '?'; }
        else ch = map[d+2];
        out[i] = ch;
    }
    out[len] = '\0';
    free(digits);
    Str s = {out, (size_t)len};
    return s;
}

bool is_prime_int64(int64_t x){
    if(x < 2) return false;
    if(x % 2 == 0) return x == 2;
    for(int64_t d=3; d*d <= x; d+=2){
        if(x % d == 0) return false;
    }
    return true;
}

static int64_t reverse_decimal_abs(int64_t x){
    int64_t v = x;
    if(v < 0) v = -v;
    int64_t r = 0;
    while(v > 0){
        int digit = (int)(v % 10);
        r = r*10 + digit;
        v /= 10;
    }
    return r;
}

bool is_absolute_prime(int64_t x){
    if(!is_prime_int64(x)) return false;
    int64_t y = reverse_decimal_abs(x);
    return is_prime_int64(y);
}

// ===== 经典问题 =====
int josephus_last(int n, int k){
    if(n <= 0 || k <= 0) return -1;
    int ans = 0; // n=1 时为 0
    for(int i=2;i<=n;i++){
        ans = (ans + k) % i;
    }
    return ans;
}





```
