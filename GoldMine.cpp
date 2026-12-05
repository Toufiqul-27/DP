#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <vector>

long long maximumGold(const std::vector<std::vector<int>>& mine) {
    if (mine.empty()) return 0;
    const auto columns = mine.front().size();
    for (const auto& row : mine)
        if (row.size() != columns) throw std::invalid_argument("Expected a rectangular grid");
    if (columns == 0) return 0;

    std::vector<long long> best, next(mine.size());
    for (const auto& row : mine) best.push_back(row.front());
    for (std::size_t col = 1; col < columns; ++col) {
        for (std::size_t row = 0; row < mine.size(); ++row) {
            auto prior = best[row];
            if (row > 0) prior = std::max(prior, best[row - 1]);
            if (row + 1 < mine.size()) prior = std::max(prior, best[row + 1]);
            next[row] = prior + mine[row][col];
        }
        best.swap(next);
    }
    return *std::max_element(best.begin(), best.end());
}

int main() {
    assert(maximumGold({{1, 3, 3}, {2, 1, 4}, {0, 6, 4}}) == 12);
    assert(maximumGold({{-5, -2}, {-3, -8}}) == -5);
    assert(maximumGold({}) == 0);
}
