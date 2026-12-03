/**
 * @title 莫队二次离线／区间逆序对
 * @brief 返回每个静态区间中 i<j 且 a[i]>a[j] 的数对数。
 * @note 半开区间 [l,r)，id 为 0..q-1 的排列。支持空区间、重复值和负数。
 * 将莫队转移拆成前缀排名事件，再扫描前缀；值域分块实现 O(1) 排名、O(sqrt(n)) 插入。
 * 返回 vector<i64>，按 id 排列；这是逆序对实例，其他统计需重新推导贡献差分。
 * @time O(n log n + q log q + (n+q) sqrt(n)) 时间，O(n+q) 空间。
 * @depends contest/Base.h, supplement/Mo.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"
#include "Mo.h"

vector<i64> mo_inversions(vector<int> a,
                          vector<MoQuery> qs) {
	int n = a.size(), qn = qs.size();
	vector<int> xs = a;
	sort(xs.begin(), xs.end());
	xs.erase(unique(xs.begin(), xs.end()), xs.end());
	for (int &x : a)
		x = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
	int m = xs.size(), b = max(1, (int)sqrt(max(n, 1)));
	vector<int> bit(m + 1);
	auto sum = [&](int x) {
		int s = 0;
		for (; x; x -= x & -x) s += bit[x];
		return s;
	};
	vector<i64> low(n + 1), high(n + 1);
	for (int i = 0; i < n; i ++) {
		low[i + 1] = low[i] + sum(a[i]);
		high[i + 1] = high[i] + i - sum(a[i] + 1);
		for (int x = a[i] + 1; x <= m; x += x & -x)
			bit[x] ++;
	}
	sort(qs.begin(), qs.end(), [&](auto x, auto y) {
		if (x.l / b != y.l / b)
			return x.l / b < y.l / b;
		return x.l / b & 1 ? x.r > y.r : x.r < y.r;
	});
	struct Event { int l, r, id, sign; bool greater; };
	vector<vector<Event>> ev(n + 1);
	vector<i64> delta(qn), ans(qn);
	int l = 0, r = 0;
	for (int k = 0; k < qn; k ++) {
		auto q = qs[k];
		assert(0 <= q.l && q.l <= q.r && q.r <= n);
		auto right = [&](int x, int y, int sign) {
			delta[k] += sign * (high[y] - high[x]);
			ev[l].push_back({ x, y, k, -sign, true });
		};
		auto left = [&](int x, int y, int sign) {
			delta[k] -= sign * (low[y] - low[x]);
			ev[r].push_back({ x, y, k, sign, false });
		};
		if (r < q.r) right(r, q.r, 1), r = q.r;
		if (l > q.l) left(q.l, l, 1), l = q.l;
		if (r > q.r) right(q.r, r, -1), r = q.r;
		if (l < q.l) left(l, q.l, -1), l = q.l;
	}
	vector<int> small(m), lazy(m / b + 1), freq(m);
	for (int t = 0; t <= n; t ++) {
		if (t) {
			int x = a[t - 1];
			freq[x] ++;
			for (int j = x + 1; j < min(m, (x / b + 1) * b); j ++)
				small[j] ++;
			for (int j = x / b + 1; j < (int)lazy.size(); j ++)
				lazy[j] ++;
		}
		for (auto e : ev[t])
			for (int i = e.l; i < e.r; i ++) {
				int x = a[i], v = small[x] + lazy[x / b];
				if (e.greater) v = t - v - freq[x];
				delta[e.id] += (i64)e.sign * v;
			}
	}
	i64 cur = 0;
	for (int k = 0; k < qn; k ++) {
		cur += delta[k];
		ans[qs[k].id] = cur;
	}
	return ans;
}
