#pragma once

#include <functional>
#include <vector>

size_t lowbit(const size_t x) {
    return x & (-x);
}

/// @brief Fenwick Tree.
/// @tparam T Element type.
/// @tparam Combination Combining function (e.g. `(+)`, `(*)`, `(^)`).
/// @tparam InvCombination Combing function with the second parameter inversed (e.g. `(-)`, `(/)`, `(^)`).
/// @warning You need to change the initial value of `ans` in `FenwickTree::queryPre` if you want to use `(*)` and `(/)` as combiners.
template<typename T, typename Combination = std::plus<T>, typename InvCombination = std::function<T(T, T)> >
class FenwickTree {
private:
    std::vector<T> arr_;
    size_t n_;
    Combination combiner_;
    Combination combiner_inv_;
public:
    FenwickTree() = default;
    explicit FenwickTree(const size_t size, const Combination combiner = std::plus<T>{}, const InvCombination combiner_inv = std::minus<T>{}) 
        : n_(size), combiner_(combiner), combiner_inv_(combiner_inv) {
            arr_.resize(size + 1);
        }
    void modify(size_t pos, const T delta) {
        for (; pos <= n_; pos += lowbit(pos))
            arr_[pos] = combiner_(arr_[pos], delta);
    }
    void modifyInv(size_t pos, const T delta) {
        for (; pos <= n_; pos += lowbit(pos))
            arr_[pos] = combiner_inv_(arr_[pos], delta);
    }
    T queryPre(size_t pos) {
        T ans{};
        for (; pos; pos ^= lowbit(pos))
            ans = combiner_(ans, arr_[pos]);
        return ans;
    }
    T queryRange(size_t begin, size_t end) {
        return InvCombination(queryPre(end), queryPre(begin - 1));
    }
    T querySingle(size_t pos) {
        return InvCombination(queryPre(pos), queryPre(pos - 1));
    }
};