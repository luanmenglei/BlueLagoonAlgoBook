/**
 * @title 区间加、区间最大子段和（KTT）
 * @brief add(l,r,d) 将区间每项加 d，query(l,r)
 * 返回区间内非空连续子段的最大和。
 * @note 下标从 0 开始，区间左闭右开。修改可为空，
 * 查询须非空。元素、增量和任意子段和均须能装入 i64。
 * @usage KTT t({-3,2,-1}); t.add(0,3,2);
 * t.query(0,3); // 5
 * @time 建树和空间 O(n)，查询 O(log n)。
 * 全部增量非负时，m 次修改总计 O((n+m) log^3 n)；
 * 正负交替时，单次修改最坏 O(n)。
 * @depends contest/Base.h
 * @author BlueLagoon
 * @source 李白天《浅谈函数最值的动态维护》4.2.1；自行实现
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"

struct KTT {
private:
	struct Line {
		i64 val;
		int len;
		Line operator+(Line b) const {
			return { val + b.val, len + b.len };
		}
	};
	static constexpr i128 INF = i128(1) << 100;
	struct Node {
		Line sum{}, pre{}, suf{}, best{};
		i128 lo = -INF, hi = INF, tag = 0;
	};
	int n;
	vector<Node> tr;

	// 整段加 x 后，每个候选的和为 val + len * x。
	// 收紧 [lo,hi]，使当前胜者在两端取等时也有效。
	static Line choose(Node &c, initializer_list<Line> v) {
		Line win = *v.begin();
		for (Line b : v)
			if (b.val > win.val) win = b;
		for (Line b : v) {
			i128 gap = i128(win.val) - b.val;
			int k = b.len - win.len;
			if (k > 0) c.hi = min(c.hi, gap / k);
			if (k < 0) c.lo = max(c.lo, -(gap / -k));
		}
		return win;
	}
	static Node merge(const Node &a, const Node &b) {
		Node c;
		c.lo = max(a.lo, b.lo), c.hi = min(a.hi, b.hi);
		c.sum = a.sum + b.sum;
		c.pre = choose(c, { a.pre, a.sum + b.pre });
		c.suf = choose(c, { b.suf, a.suf + b.sum });
		c.best = choose(c, { a.best, b.best, a.suf + b.pre });
		return c;
	}
	void pull(int p) {
		tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
	}
	void build(int p, int l, int r, const vector<i64> &a) {
		if (r - l == 1) {
			auto &c = tr[p];
			c.sum = c.pre = c.suf = c.best = { a[l], 1 };
			return;
		}
		int m = (l + r) / 2;
		build(p * 2, l, m, a);
		build(p * 2 + 1, m, r, a);
		pull(p);
	}
	void apply(int p, i128 d) {
		auto &c = tr[p];
		for (Line *s : { &c.sum, &c.pre, &c.suf, &c.best })
			s->val += s->len * d;
		c.lo -= d, c.hi -= d, c.tag += d;
	}
	void push(int p) {
		i128 d = tr[p].tag;
		if (!d) return;
		apply(p * 2, d), apply(p * 2 + 1, d);
		tr[p].tag = 0;
	}
	void add(int p, int l, int r, int ql, int qr, i64 d) {
		auto &c = tr[p];
		if (ql <= l && r <= qr && c.lo <= d && d <= c.hi)
			return apply(p, d);
		push(p);
		int m = (l + r) / 2;
		if (ql < m) add(p * 2, l, m, ql, qr, d);
		if (m < qr) add(p * 2 + 1, m, r, ql, qr, d);
		pull(p);
	}
	Node get(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) return tr[p];
		push(p);
		int m = (l + r) / 2;
		if (qr <= m) return get(p * 2, l, m, ql, qr);
		if (m <= ql) return get(p * 2 + 1, m, r, ql, qr);
		return merge(get(p * 2, l, m, ql, qr),
		             get(p * 2 + 1, m, r, ql, qr));
	}

public:
	explicit KTT(const vector<i64> &a)
	    : n(a.size()), tr(2 * bit_ceil(unsigned(n))) {
		if (n) build(1, 0, n, a);
	}
	void add(int l, int r, i64 d) {
		assert(0 <= l && l <= r && r <= n);
		if (l < r && d) add(1, 0, n, l, r, d);
	}
	i64 query(int l, int r) {
		assert(0 <= l && l < r && r <= n);
		return get(1, 0, n, l, r).best.val;
	}
};
