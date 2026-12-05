def minimum_coins(coins, amount):
    """Fewest coins to make amount with unlimited copies, or -1 if impossible."""
    if amount < 0 or any(coin <= 0 for coin in coins):
        raise ValueError("Expected positive denominations and a nonnegative amount")
    unreachable = amount + 1
    best = [0] + [unreachable] * amount
    for coin in coins:
        for total in range(coin, amount + 1):
            best[total] = min(best[total], best[total - coin] + 1)
    return -1 if best[amount] == unreachable else best[amount]


if __name__ == "__main__":
    assert minimum_coins([1, 3, 4], 6) == 2
    assert minimum_coins([2], 3) == -1
    assert minimum_coins([], 0) == 0
