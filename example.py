from test_framework import LeetCodeTestFramework, run_leetcode_tests

# 示例：LeetCode 1. Two Sum
def two_sum(nums: list[int], target: int) -> list[int]:
    """
    给定一个整数数组 nums 和一个整数目标值 target，
    请你在该数组中找出 和为目标值 target 的那两个整数，并返回它们的数组下标。
    """
    num_map = {}
    for i, num in enumerate(nums):
        complement = target - num
        if complement in num_map:
            return [num_map[complement], i]
        num_map[num] = i
    return []  # 如果没有找到，返回空列表

# 使用框架测试
if __name__ == "__main__":
    # 方法1：使用类
    framework = LeetCodeTestFramework()
    framework.add_test_case([2, 7, 11, 15], 9, [0, 1], "基本测试")
    framework.add_test_case([3, 2, 4], 6, [1, 2], "另一个测试")
    framework.add_test_case([3, 3], 6, [0, 1], "重复元素")

    print("=== 使用 LeetCodeTestFramework 类 ===")
    framework.run_tests(two_sum)

    print("\n=== 使用便捷函数 ===")
    # 方法2：使用便捷函数
    test_cases = [
        (([2, 7, 11, 15], 9), [0, 1], "基本测试"),
        (([3, 2, 4], 6), [1, 2], "另一个测试"),
        (([3, 3], 6), [0, 1], "重复元素"),
    ]
    run_leetcode_tests(two_sum, test_cases)