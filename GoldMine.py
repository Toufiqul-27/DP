def maximum_gold(mine):
    """Best left-to-right sum, moving right, diagonally up-right or down-right."""
    if not mine:
        return 0
    width = len(mine[0])
    if any(len(row) != width for row in mine):
        raise ValueError("Expected a rectangular grid")
    if width == 0:
        return 0
    best = [row[0] for row in mine]
    for column in range(1, width):
        best = [
            row[column] + max(best[max(0, index - 1):index + 2])
            for index, row in enumerate(mine)
        ]
    return max(best)


if __name__ == "__main__":
    assert maximum_gold([[1, 3, 3], [2, 1, 4], [0, 6, 4]]) == 12
    assert maximum_gold([[-5, -2], [-3, -8]]) == -5
    assert maximum_gold([]) == 0
