#include <algorithm>
#include <cassert>
#include <optional>
#include <stdexcept>
#include <vector>

std::optional<int> minimumCoins(const std::vector<int>& coins, int amount) {
    if (amount < 0 || std::any_of(coins.begin(), coins.end(), [](int c) { return c <= 0; }))
        throw std::invalid_argument("Expected positive coins and a nonnegative amount");

    std::vector<int> best(static_cast<std::size_t>(amount) + 1, -1);
    best[0] = 0;
    for (int coin : coins) {
        for (std::size_t total = coin; total < best.size(); ++total) {
            int prior = best[total - coin];
            if (prior >= 0 && (best[total] < 0 || prior + 1 < best[total]))
                best[total] = prior + 1;
        }
    }
    if (best.back() < 0) return std::nullopt;
    return best.back();
}

int main() {
    assert(minimumCoins({1, 3, 4}, 6) == 2);
    assert(!minimumCoins({2}, 3));
    assert(minimumCoins({}, 0) == 0);
}
