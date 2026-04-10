#include "test_framework.h"
#include <stdio.h>

// 示例：LeetCode 1. Two Sum
// 注意：这里简化，返回int数组，但框架需要调整以匹配
int* two_sum(int* nums, int numsSize, int target, int* returnSize) {
    static int result[2];  // 简化，实际应该动态分配
    for (int i = 0; i < numsSize; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            if (nums[i] + nums[j] == target) {
                result[0] = i;
                result[1] = j;
                *returnSize = 2;
                return result;
            }
        }
    }
    *returnSize = 0;
    return NULL;
}

// 包装函数，返回TestData
TestData two_sum_wrapper(TestData* inputs, int input_count) {
    if (input_count != 2) {
        // 错误处理
        return create_int_array(NULL, 0);
    }

    int* nums = inputs[0].value.int_arr.arr;
    int numsSize = inputs[0].value.int_arr.size;
    int target = inputs[1].value.int_val;

    int returnSize;
    int* result = two_sum(nums, numsSize, target, &returnSize);

    if (returnSize == 2) {
        return create_int_array(result, 2);
    } else {
        return create_int_array(NULL, 0);
    }
}

int main() {
    LeetCodeTestFramework* framework = create_framework();

    // 测试用例1
    int nums1[] = {2, 7, 11, 15};
    TestData inputs1[2] = {
        create_int_array(nums1, 4),
        create_int(9)
    };
    int expected1[] = {0, 1};
    add_test_case(framework, inputs1, 2, create_int_array(expected1, 2), "基本测试");

    // 测试用例2
    int nums2[] = {3, 2, 4};
    TestData inputs2[2] = {
        create_int_array(nums2, 3),
        create_int(6)
    };
    int expected2[] = {1, 2};
    add_test_case(framework, inputs2, 2, create_int_array(expected2, 2), "另一个测试");

    // 运行测试
    printf("=== LeetCode 测试框架演示 ===\n");
    run_tests(framework, (void*)two_sum_wrapper, true);

    // 清理
    destroy_framework(framework);

    return 0;
}