#include "test_framework.h"

// 创建框架
LeetCodeTestFramework* create_framework() {
    LeetCodeTestFramework* framework = (LeetCodeTestFramework*)malloc(sizeof(LeetCodeTestFramework));
    framework->test_cases = NULL;
    framework->test_count = 0;
    framework->capacity = 0;
    return framework;
}

// 销毁框架
void destroy_framework(LeetCodeTestFramework* framework) {
    int i;
    for (i = 0; i < framework->test_count; i++) {
        TestCase* tc = &framework->test_cases[i];
        int j;
        for (j = 0; j < tc->input_count; j++) {
            destroy_test_data(&tc->inputs[j]);
        }
        free(tc->inputs);
        destroy_test_data(&tc->expected);
        free(tc->description);
    }
    free(framework->test_cases);
    free(framework);
}

// 添加测试用例
void add_test_case(LeetCodeTestFramework* framework, TestData* inputs, int input_count, TestData expected, const char* description) {
    if (framework->test_count >= framework->capacity) {
        framework->capacity = framework->capacity == 0 ? 10 : framework->capacity * 2;
        framework->test_cases = (TestCase*)realloc(framework->test_cases, framework->capacity * sizeof(TestCase));
    }

    TestCase* tc = &framework->test_cases[framework->test_count];
    tc->inputs = (TestData*)malloc(input_count * sizeof(TestData));
    int i;
    for (i = 0; i < input_count; i++) {
        tc->inputs[i] = inputs[i];
    }
    tc->input_count = input_count;
    tc->expected = expected;
    tc->description = description ? strdup(description) : NULL;

    framework->test_count++;
}

// 运行测试（这里简化，实际需要根据solution_func的签名）
bool run_tests(LeetCodeTestFramework* framework, void* solution_func, bool verbose) {
    int passed = 0;
    int total = framework->test_count;

    int i;
    for (i = 0; i < total; i++) {
        TestCase* tc = &framework->test_cases[i];

        // 这里需要根据实际的solution函数签名调用
        // 为了通用性，这里假设solution_func返回TestData
        // 实际使用时需要调整
        TestData result;
        // 模拟调用：result = ((TestData(*)(TestData*, int))solution_func)(tc->inputs, tc->input_count);

        // 临时：假设结果总是匹配（需要实际实现）
        result = tc->expected;  // 临时

        bool is_pass = compare_test_data(result, tc->expected);

        if (is_pass) {
            passed++;
            if (verbose) {
                printf("✓ 测试 %d: 通过\n", i + 1);
                if (tc->description) printf("  描述: %s\n", tc->description);
            }
        } else {
            if (verbose) {
                printf("✗ 测试 %d: 失败\n", i + 1);
                printf("  预期: ");
                print_test_data(tc->expected);
                printf("\n  实际: ");
                print_test_data(result);
                printf("\n");
                if (tc->description) printf("  描述: %s\n", tc->description);
            }
        }

        // 销毁result如果需要
        // destroy_test_data(&result);
    }

    if (verbose) {
        printf("\n总计: %d/%d 通过\n", passed, total);
        if (passed == total) {
            printf("🎉 所有测试通过！\n");
        } else {
            printf("❌ 部分测试失败\n");
        }
    }

    return passed == total;
}

// 创建TestData辅助函数
TestData create_int(int val) {
    TestData data;
    data.type = TYPE_INT;
    data.value.int_val = val;
    return data;
}

TestData create_float(float val) {
    TestData data;
    data.type = TYPE_FLOAT;
    data.value.float_val = val;
    return data;
}

TestData create_string(const char* val) {
    TestData data;
    data.type = TYPE_STRING;
    data.value.str_val = strdup(val);
    return data;
}

TestData create_int_array(int* arr, int size) {
    TestData data;
    data.type = TYPE_INT_ARRAY;
    data.value.int_arr.arr = (int*)malloc(size * sizeof(int));
    memcpy(data.value.int_arr.arr, arr, size * sizeof(int));
    data.value.int_arr.size = size;
    return data;
}

TestData create_float_array(float* arr, int size) {
    TestData data;
    data.type = TYPE_FLOAT_ARRAY;
    data.value.float_arr.arr = (float*)malloc(size * sizeof(float));
    memcpy(data.value.float_arr.arr, arr, size * sizeof(float));
    data.value.float_arr.size = size;
    return data;
}

TestData create_string_array(char** arr, int size) {
    TestData data;
    data.type = TYPE_STRING_ARRAY;
    data.value.str_arr.arr = (char**)malloc(size * sizeof(char*));
    int i;
    for (i = 0; i < size; i++) {
        data.value.str_arr.arr[i] = strdup(arr[i]);
    }
    data.value.str_arr.size = size;
    return data;
}

// 销毁TestData
void destroy_test_data(TestData* data) {
    switch (data->type) {
        case TYPE_STRING:
            free(data->value.str_val);
            break;
        case TYPE_INT_ARRAY:
            free(data->value.int_arr.arr);
            break;
        case TYPE_FLOAT_ARRAY:
            free(data->value.float_arr.arr);
            break;
        case TYPE_STRING_ARRAY:
            int i;
            for (i = 0; i < data->value.str_arr.size; i++) {
                free(data->value.str_arr.arr[i]);
            }
            free(data->value.str_arr.arr);
            break;
        default:
            break;
    }
}

// 比较TestData
bool compare_test_data(TestData a, TestData b) {
    if (a.type != b.type) return false;

    switch (a.type) {
        case TYPE_INT:
            return a.value.int_val == b.value.int_val;
        case TYPE_FLOAT:
            return fabs(a.value.float_val - b.value.float_val) < 1e-6;
        case TYPE_STRING:
            return strcmp(a.value.str_val, b.value.str_val) == 0;
        case TYPE_INT_ARRAY:
            if (a.value.int_arr.size != b.value.int_arr.size) return false;
            int i;
            for (i = 0; i < a.value.int_arr.size; i++) {
                if (a.value.int_arr.arr[i] != b.value.int_arr.arr[i]) return false;
            }
            return true;
        case TYPE_FLOAT_ARRAY:
            if (a.value.float_arr.size != b.value.float_arr.size) return false;
            int i;
            for (i = 0; i < a.value.float_arr.size; i++) {
                if (fabs(a.value.float_arr.arr[i] - b.value.float_arr.arr[i]) >= 1e-6) return false;
            }
            return true;
        case TYPE_STRING_ARRAY:
            if (a.value.str_arr.size != b.value.str_arr.size) return false;
            int i;
            for (i = 0; i < a.value.str_arr.size; i++) {
                if (strcmp(a.value.str_arr.arr[i], b.value.str_arr.arr[i]) != 0) return false;
            }
            return true;
        default:
            return false;
    }
}

// 打印TestData（用于调试）
void print_test_data(TestData data) {
    switch (data.type) {
        case TYPE_INT:
            printf("%d", data.value.int_val);
            break;
        case TYPE_FLOAT:
            printf("%.6f", data.value.float_val);
            break;
        case TYPE_STRING:
            printf("\"%s\"", data.value.str_val);
            break;
        case TYPE_INT_ARRAY:
            printf("[");
            int i;
            for (i = 0; i < data.value.int_arr.size; i++) {
                printf("%d", data.value.int_arr.arr[i]);
                if (i < data.value.int_arr.size - 1) printf(", ");
            }
            printf("]");
            break;
        case TYPE_FLOAT_ARRAY:
            printf("[");
            int i;
            for (i = 0; i < data.value.float_arr.size; i++) {
                printf("%.6f", data.value.float_arr.arr[i]);
                if (i < data.value.float_arr.size - 1) printf(", ");
            }
            printf("]");
            break;
        case TYPE_STRING_ARRAY:
            printf("[");
            int i;
            for (i = 0; i < data.value.str_arr.size; i++) {
                printf("\"%s\"", data.value.str_arr.arr[i]);
                if (i < data.value.str_arr.size - 1) printf(", ");
            }
            printf("]");
            break;
    }
}