#include "Test.h"
#include "../content/data-structures/DynamicBitset.h"
#include "../content/graph/Kruskal.h"
#include "../content/graph/SignedShortestPaths.h"
#include "../content/graph/TopoSort.h"

void check_bits(const DynamicBitset &b, const vector<int> &a) {
	int n = a.size(), last = -1;
	for (int i = 0; i < n; i ++) {
		CHECK(b.test(i) == bool(a[i]));
		if (a[i]) {
			CHECK(b.next(last) == i);
			last = i;
		}
	}
	CHECK(b.next(last) == n && b.next(n) == n);
	CHECK(b.count() == accumulate(a.begin(), a.end(), 0));
}

void test_bits() {
	for (int n : { 0, 1, 63, 64, 65, 127, 128, 129, 200 }) {
		for (int it = 0; it < 25; it ++) {
			DynamicBitset a(n), b(n);
			vector<int> x(n), y(n), want(n);
			for (int i = 0; i < n; i ++) {
				a.set(i);
				a.set(i, x[i] = ri(0, 1));
				b.set(i, y[i] = ri(0, 1));
			}
			for (int k : { 0, 1, 63, 64, 65, n, n + 1, INT_MAX }) {
				auto l = a, r = a;
				l <<= k;
				r >>= k;
				for (int i = 0; i < n; i ++)
					want[i] = i >= k ? x[i - k] : 0;
				check_bits(l, want);
				for (int i = 0; i < n; i ++)
					want[i] = k < n - i ? x[i + k] : 0;
				check_bits(r, want);
			}
			auto both = a, either = a, diff = a;
			both &= b;
			either |= b;
			diff ^= b;
			for (int i = 0; i < n; i ++) want[i] = x[i] & y[i];
			check_bits(both, want);
			for (int i = 0; i < n; i ++) want[i] = x[i] | y[i];
			check_bits(either, want);
			for (int i = 0; i < n; i ++) want[i] = x[i] ^ y[i];
			check_bits(diff, want);
		}
	}
}

void test_graph() {
	using namespace signed_paths;
	CHECK(topo_sort({})->empty());
	CHECK(floyd_warshall(0, {}).empty());
	for (int it = 0; it < 500; it ++) {
		int n = ri(1, 7), m = ri(0, n * n);
		vector<vector<int>> g(n);
		vector<Edge> ed;
		for (int i = 0; i < m; i ++) {
			int u = ri(0, n - 1), v = ri(0, n - 1);
			g[u].push_back(v);
			ed.emplace_back(u, v, ri(-7, 10));
		}
		// 枚举走 1..n 条边的最优值，独立判断可达环和负环。
		vector best(n, vector<i128>(n, INF));
		bool cyclic = false;
		for (int s = 0; s < n; s ++) {
			vector<i128> d(n, INF);
			best[s][s] = d[s] = 0;
			for (int k = 1; k <= n; k ++) {
				vector<i128> nxt(n, INF);
				for (auto [u, v, w] : ed)
					if (d[u] != INF) nxt[v] = min(nxt[v], d[u] + w);
				d.swap(nxt);
				cyclic |= d[s] != INF;
				for (int v = 0; v < n; v ++)
					best[s][v] = min(best[s][v], d[v]);
			}
		}
		auto order = topo_sort(g);
		CHECK(order.has_value() == !cyclic);
		if (order) {
			CHECK((int)order->size() == n);
			vector<int> pos(n, -1);
			for (int i = 0; i < n; i ++) pos[(*order)[i]] = i;
			CHECK(*min_element(pos.begin(), pos.end()) >= 0);
			for (auto [u, v, w] : ed) CHECK(pos[u] < pos[v]);
		}
		auto all = floyd_warshall(n, ed);
		for (int s = 0; s < n; s ++) {
			auto one = bellman_ford(n, ed, s);
			for (int v = 0; v < n; v ++) {
				i128 want = best[s][v];
				for (int k = 0; k < n; k ++)
					if (best[s][k] != INF && best[k][k] < 0 &&
					    best[k][v] != INF) want = -INF;
				CHECK(one[v] == want && all[s][v] == want);
			}
		}
	}
	vector<Edge> ed = { { 0, 1, LLONG_MIN }, { 1, 2, LLONG_MIN },
	                    { 3, 3, -1 }, { 3, 2, 0 } };
	auto d = bellman_ford(4, ed, 0);
	CHECK(d[2] == i128(2) * LLONG_MIN && d[3] == INF);
	CHECK(floyd_warshall(4, ed)[0] == d);
}

void test_forest() {
	CHECK(kruskal(0, {}).second.empty());
	vector<tuple<i64, int, int>> wide = {
		{ LLONG_MAX, 0, 1 }, { LLONG_MAX, 0, 2 }
	};
	CHECK(kruskal(3, wide).first == i128(2) * LLONG_MAX);
	for (int it = 0; it < 500; it ++) {
		int n = ri(1, 6), m = ri(0, 9);
		vector<tuple<i64, int, int>> ed;
		for (int i = 0; i < m; i ++)
			ed.emplace_back(ri(-5, 8), ri(0, n - 1), ri(0, n - 1));
		auto [weight, ids] = kruskal(n, ed);
		int selected = 0;
		for (int id : ids) {
			CHECK(0 <= id && id < m && !(selected >> id & 1));
			selected |= 1 << id;
		}
		pair<int, i64> best = { 0, 0 };
		for (int mask = 0; mask < (1 << m); mask ++) {
			vector<int> color(n);
			iota(color.begin(), color.end(), 0);
			bool forest = true;
			i64 sum = 0;
			for (int i = 0; i < m; i ++) if (mask >> i & 1) {
				auto [w, u, v] = ed[i];
				int a = color[u], b = color[v];
				if (a == b) forest = false;
				replace(color.begin(), color.end(), a, b);
				sum += w;
			}
			if (mask == selected) CHECK(forest && sum == weight);
			if (forest) best = min(best, { -popcount(unsigned(mask)), sum });
		}
		CHECK(-best.first == (int)ids.size() && best.second == weight);
	}
}

int main() {
	test_bits();
	test_graph();
	test_forest();
	done("graph and bitset");
}
