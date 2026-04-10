import sys
from typing import Any, List, Callable
import time

class TestCase:
    def __init__(self, inputs: List[Any], expected: Any, description: str = ""):
        self.inputs = inputs
        self.expected = expected
        self.description = description

class LeetCodeTestFramework:
    def __init__(self):
        self.test_cases = []

    def add_test_case(self, inputs: List[Any], expected: Any, description: str = ""):
        self.test_cases.append(TestCase(inputs, expected, description))

    def run_tests(self, solution_func: Callable, verbose: bool = True) -> bool:
        """
        运行所有测试用例
        :param solution_func: 待测试的函数
        :param verbose: 是否打印详细信息
        :return: 所有测试是否通过
        """
        passed = 0
        total = len(self.test_cases)

        for i, test_case in enumerate(self.test_cases, 1):
            start_time = time.time()
            try:
                result = solution_func(*test_case.inputs)
                end_time = time.time()
                execution_time = (end_time - start_time) * 1000  # 毫秒

                if self._compare_results(result, test_case.expected):
                    passed += 1
                    if verbose:
                        print(f"✓ 测试 {i}: 通过 ({execution_time:.2f}ms)")
                        if test_case.description:
                            print(f"  描述: {test_case.description}")
                else:
                    if verbose:
                        print(f"✗ 测试 {i}: 失败 ({execution_time:.2f}ms)")
                        print(f"  输入: {test_case.inputs}")
                        print(f"  预期: {test_case.expected}")
                        print(f"  实际: {result}")
                        if test_case.description:
                            print(f"  描述: {test_case.description}")
            except Exception as e:
                if verbose:
                    print(f"✗ 测试 {i}: 异常")
                    print(f"  输入: {test_case.inputs}")
                    print(f"  异常: {str(e)}")
                    if test_case.description:
                        print(f"  描述: {test_case.description}")

        if verbose:
            print(f"\n总计: {passed}/{total} 通过")
            if passed == total:
                print("🎉 所有测试通过！")
            else:
                print("❌ 部分测试失败")

        return passed == total

    def _compare_results(self, result: Any, expected: Any) -> bool:
        """
        比较结果，支持嵌套列表和浮点数比较
        """
        if isinstance(result, float) and isinstance(expected, float):
            return abs(result - expected) < 1e-6  # 浮点数精度比较
        elif isinstance(result, list) and isinstance(expected, list):
            if len(result) != len(expected):
                return False
            for r, e in zip(result, expected):
                if not self._compare_results(r, e):
                    return False
            return True
        else:
            return result == expected

# 便捷函数
def run_leetcode_tests(solution_func: Callable, test_cases: List[tuple], verbose: bool = True) -> bool:
    """
    便捷函数：直接传入测试用例列表运行测试
    test_cases: [(inputs, expected, description), ...]
    """
    framework = LeetCodeTestFramework()
    for inputs, expected, description in test_cases:
        framework.add_test_case(inputs, expected, description)
    return framework.run_tests(solution_func, verbose)