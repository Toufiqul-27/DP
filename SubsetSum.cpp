#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <vector>

bool subsetSum(const std::vector<int>& numbers, int target) {
    if (target < 0 || std::any_of(numbers.begin(), numbers.end(), [](int n) { return n < 0; }))
        throw std::invalid_argument("Expected nonnegative numbers and target");

    std::size_t width = static_cast<std::size_t>(target) + 1;
    std::vector<std::vector<bool>> reachable(numbers.size() + 1, std::vector<bool>(width));
    reachable[0][0] = true;
    for (std::size_t i = 0; i < numbers.size(); ++i) {
        std::size_t value = numbers[i];
        for (std::size_t sum = 0; sum < width; ++sum) {
            reachable[i + 1][sum] = reachable[i][sum] ||
                (sum >= value && reachable[i][sum - value]);
        }
    }
    return reachable.back()[target];
}

int main() {
    assert(subsetSum({3, 34, 4, 12, 5, 2}, 9));
    assert(!subsetSum({3}, 6));
    assert(subsetSum({}, 0));
}
