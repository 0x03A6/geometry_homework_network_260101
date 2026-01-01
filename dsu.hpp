#pragma once

#include <vector>
#include <functional>

struct DSU {
	std::vector<size_t> fa;

	DSU(const int size) {
		fa.resize(size + 1);
		for (int i = 1; i <= size; i++)
			fa[i] = i;
	}
	size_t ancestor(const size_t x) {
		if (fa[x] == x)
			return x;
		return fa[x] = ancestor(fa[x]);
	}
	void merge(const size_t x, const size_t y) {
		fa[ancestor(x)] = fa[ancestor(y)];
	}
};