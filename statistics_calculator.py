from collections import Counter
from typing import List


class StatisticsCalculator:
    def __init__(self, numbers: List[int]) -> None:
        self.numbers = numbers

    def mean(self) -> float:
        if not self.numbers:
            return float("nan")
        return sum(self.numbers) / len(self.numbers)

    def median(self) -> float:
        if not self.numbers:
            return float("nan")
        sorted_nums = sorted(self.numbers)
        n = len(sorted_nums)
        mid = n // 2
        if n % 2 == 1:
            return float(sorted_nums[mid])
        else:
            return (sorted_nums[mid - 1] + sorted_nums[mid]) / 2.0

    def mode(self) -> List[int]:
        if not self.numbers:
            return []
        counts = Counter(self.numbers)
        max_count = max(counts.values())
        return [value for value, count in counts.items() if count == max_count]

    def describe(self) -> None:
        print(f"Input list: {self.numbers}")
        print(f"Mean: {self.mean():.2f}")
        print(f"Median: {self.median():.2f}")
        modes = self.mode()
        print("Mode(s):", " ".join(str(m) for m in modes))


def main() -> None:
    # Default list for the assignment
    default_numbers = [10, 2, 38, 23, 38, 23, 21]

    print("Using default list:", default_numbers)
    calculator = StatisticsCalculator(default_numbers)
    calculator.describe()


if __name__ == "__main__":
    main()
