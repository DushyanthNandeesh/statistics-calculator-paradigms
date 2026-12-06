import sys


class StatisticsCalculator:
    def __init__(self, numbers):
        self._numbers = list(numbers)
        if not self._numbers:
            raise ValueError("Enter at least one integer.")

    def mean(self):
        return sum(self._numbers) / len(self._numbers)

    def median(self):
        ordered = sorted(self._numbers)
        n = len(ordered)
        if n % 2:
            return ordered[n // 2]
        return (ordered[n // 2 - 1] + ordered[n // 2]) / 2

    def mode(self):
        counts = {}
        for number in self._numbers:
            counts[number] = counts.get(number, 0) + 1
        best = max(counts.values())
        return sorted(x for x, count in counts.items() if count == best)


def main():
    try:
        calculator = StatisticsCalculator(map(int, sys.argv[1:]))
        print(f"Mean: {calculator.mean():.2f}")
        print(f"Median: {calculator.median():.2f}")
        print("Mode:", *calculator.mode())
    except ValueError as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
