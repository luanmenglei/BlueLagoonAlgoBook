#include "Test.h"
#include "../content/data-structures/KTT.h"

// 对每个左端点逐步扩展右端点，枚举所有非空后缀。
void check_all(KTT &t, const vector<i64> &a) {
	int n = a.size();
	for (int l = 0; l < n; l ++) {
		i128 best = LLONG_MIN;
		for (int r = l + 1; r <= n; r ++) {
			i128 s = 0;
			for (int i = r - 1; i >= l; i --) {
				s += a[i];
				best = max(best, s);
			}
			CHECK(t.query(l, r) == best);
		}
	}
}

void change(KTT &t, vector<i64> &a, int l, int r, i64 d) {
	t.add(l, r, d);
	for (int i = l; i < r; i ++) a[i] += d;
}

int main() {
	KTT empty({});
	empty.add(0, 0, LLONG_MAX);
	for (int n = 1; n <= 4; n ++) {
		int states = 1;
		for (int i = 0; i < n; i ++) states *= 3;
		for (int mask = 0; mask < states; mask ++) {
			vector<i64> base(n);
			int x = mask;
			for (auto &v : base) v = x % 3 - 1, x /= 3;
			for (int l = 0; l <= n; l ++)
				for (int r = l; r <= n; r ++)
					for (int d = -2; d <= 2; d ++) {
						auto a = base;
						KTT t(a);
						change(t, a, l, r, d);
						check_all(t, a);
					}
		}
	}
	for (int it = 0; it < 120; it ++) {
		int n = ri(1, 24);
		vector<i64> a(n);
		for (auto &x : a) x = ri(-30, 30);
		KTT t(a);
		for (int j = 0; j < 100; j ++) {
			int l = ri(0, n), r = ri(l, n);
			if (j % 4 < 2) l = 0, r = n;
			change(t, a, l, r, ri(-20, 20));
			if (j % 10 == 9) check_all(t, a);
		}
	}
	// 胜负差可超过 i64；两项之和仍在 i64 范围内。
	vector<i64> a{ LLONG_MAX, LLONG_MIN };
	KTT t(a);
	check_all(t, a);
	change(t, a, 1, 2, LLONG_MAX);
	change(t, a, 0, 1, LLONG_MIN);
	change(t, a, 1, 2, LLONG_MAX);
	check_all(t, a);

	// len * d 超出 i64，但加到旧区间和后的结果合法。
	i64 h = 1LL << 62;
	a = { -h, -h };
	KTT wide(a);
	change(wide, a, 0, 2, LLONG_MAX);
	check_all(wide, a);
	done("KTT");
}
