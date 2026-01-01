// g++ ./my_network.cpp -o my_network.exe -std=c++23 -O2

#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <set>

#include "fenwick_tree.hpp"
#include "dsu.hpp"

constexpr int RandSeed = 998244353;
constexpr int N = 100;
constexpr int M = 20000005;
constexpr int Repeat = 1000;

class GraphBase {
protected:
    int n;  // number of nodes
    int m;  // number of edges
    std::vector<std::set<int> > g; // adjacent list
    std::mt19937 &rng;
    DSU dsu;
    int components; // number of connected blocks
    
public:
    GraphBase(const int _n, std::mt19937 &_rng) : n(_n), rng(_rng), dsu(_n), components(_n) {
        g.resize(_n + 1);
        m = 0;
    }
    virtual int getRandomNode() = 0;
    virtual std::pair<int, int> addEdge() {
        int u, v;
        while (true) {
            u = getRandomNode();
            do v = getRandomNode(); while (u == v);
            if (!g[u].contains(v))
                break;
        }
        g[u].insert(v);
        g[v].insert(u);
        const int p = dsu.ancestor(u), q = dsu.ancestor(v);
        if (p != q) {
            components--;
            dsu.fa[p] = q;  // merge
        }
        m++;
        return { u, v };
    }
    int numComponents() const {
        return components;
    }
    void print() {
        std::cout << "-------- GRAPH BEGIN --------\n";
        for (int i = 1; i <= n; i++) {
            std::cout << "Node " << i << "\n\tEdges ";
            for (auto j : g[i]) {
                std::cout << j << ' ';
            }
            std::cout << '\n';
        }
        std::cout << "-------- GRAPH END --------\n";
        std::cout.flush();
    }
    void addEdge(const int n) {
        for (int i = 0; i < n; i++) {
            addEdge();
        }
    }
    int numEdges() const {
        return m;
    }
};

class MyGraph : public GraphBase {
    FenwickTree<int> deg;   // (node degree) + 1

public:
    using GraphBase::addEdge;
    MyGraph(const int _n, std::mt19937 &_rng) : GraphBase(_n, _rng), deg(_n) {
        for (int i = 1; i <= _n; i++)
            deg.modify(i, 1);
    }
    int getRandomNode() override {
        const int x = rng() % ((m << 1) + n);
        int l = 1, r = n;
        while (l < r) {
            const int mid = (l + r) >> 1;
            if (deg.queryPre(mid) <= x) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }
    std::pair<int, int> addEdge() override {
        const auto [u, v] = GraphBase::addEdge();
        deg.modify(u, 1);
        deg.modify(v, 1);
        return { u, v };
    }
};

class ERGraph : public GraphBase {
public:
    ERGraph(const int _n, std::mt19937 &_rng) : GraphBase(_n, _rng) {}
    int getRandomNode() {
        return rng() % n + 1;
    }
};

void countComponents(std::mt19937 &rng) {
    std::vector<int> res(M);
    std::ofstream data("../data/data1my100_ex.txt");
    int mx_edges = 0;
    for (int i = 0; i < Repeat; i++) {
        MyGraph g(N, rng);
        while (g.numComponents() != 1 && g.numEdges() < M) {
            res[g.numEdges()] += g.numComponents();
            g.addEdge();
        }
        std::cout << i << ' ' << g.numEdges() << '\n';
        mx_edges = std::max(mx_edges, g.numEdges());
        for (int i = g.numEdges(); i < M; i++)
            res[i]++;
    }
    data << N << ' ' << mx_edges << '\n';
    for (int i = 0; i <= mx_edges; i++) {
        data << res[i] / (double)Repeat << '\n';
    }
}

void connectedPoint(std::mt19937 &rng) {
    std::vector<int> res;
    std::ofstream data("../data/data2my100_ex.txt");
    for (int i = 0; i < Repeat; i++) {
        MyGraph g(N, rng);
        while (g.numComponents() != 1 && g.numEdges() < M) {
            g.addEdge();
        }
        std::cout << i << ' ' << g.numEdges() << '\n';
        res.push_back(g.numEdges());
    }
    data << N << ' ' << res.size() << '\n';
    for (auto i : res) {
        data << i << '\n';
    }
}

int main() {
    std::mt19937 rng(RandSeed);
    countComponents(rng);
    connectedPoint(rng);
    return 0;
}