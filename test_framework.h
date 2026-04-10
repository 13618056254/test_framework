#ifndef LEETCODE_TEST_FRAMEWORK_H
#define LEETCODE_TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// 定义数据类型枚举
typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING,
    TYPE_INT_ARRAY,
    TYPE_FLOAT_ARRAY,
    TYPE_STRING_ARRAY
} DataType;

// 通用数据结构体
typedef struct {
    DataType type;
    union {
        int int_val;
        float float_val;
        char* str_val;
        struct {
            int* arr;
            int size;
        } int_arr;
        struct {
            float* arr;
            int size;
        } float_arr;
        struct {
            char** arr;
            int size;
        } str_arr;
    } value;
} TestData;

// 测试用例结构体
typedef struct {
    TestData* inputs;
    int input_count;
    TestData expected;
    char* description;
} TestCase;

// 测试框架结构体
typedef struct {
    TestCase* test_cases;
    int test_count;
    int capacity;
} LeetCodeTestFramework;

// 函数声明
LeetCodeTestFramework* create_framework();
void destroy_framework(LeetCodeTestFramework* framework);
void add_test_case(LeetCodeTestFramework* framework, TestData* inputs, int input_count, TestData expected, const char* description);
bool run_tests(LeetCodeTestFramework* framework, void* solution_func, bool verbose);

// 辅助函数：创建TestData
TestData create_int(int val);
TestData create_float(float val);
TestData create_string(const char* val);
TestData create_int_array(int* arr, int size);
TestData create_float_array(float* arr, int size);
TestData create_string_array(char** arr, int size);

// 辅助函数：销毁TestData
void destroy_test_data(TestData* data);

// 比较函数
bool compare_test_data(TestData a, TestData b);

#endif // LEETCODE_TEST_FRAMEWORK_H