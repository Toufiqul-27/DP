def subset_sum(numbers, target):
    """Can any subset sum to target? Each input position may be used once."""
    if target < 0 or any(number < 0 for number in numbers):
        raise ValueError("Expected nonnegative integers")
    reachable = [[False] * (target + 1) for _ in range(len(numbers) + 1)]
    reachable[0][0] = True
    for row, number in enumerate(numbers, start=1):
        previous = reachable[row - 1]
        for total in range(target + 1):
            reachable[row][total] = previous[total] or (
                total >= number and previous[total - number]
            )
    return reachable[-1][target]


if __name__ == "__main__":
    assert subset_sum([3, 34, 4, 12, 5, 2], 9)
    assert not subset_sum([3], 6)
    assert subset_sum([], 0)
