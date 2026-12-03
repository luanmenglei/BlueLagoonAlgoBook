#include "Test.h"
#include "../content/supplement/Mo.h"
#include "../content/supplement/MoRollback.h"
#include "../content/supplement/MoWithUpdates.h"
#include "../content/supplement/MoSecondary.h"

int main() {
	for (int it = 0; it < 400; it ++) {
		int n = ri(0, 70), q = ri(0, 100);
		vector<int> a(n);
		for (int &x : a) x = ri(-8, 8);
		if (it % 4 == 0) sort(a.begin(), a.end());
		if (it % 4 == 1) sort(a.rbegin(), a.rend());
		if (it % 4 == 2) fill(a.begin(), a.end(), 0);
		if (n && it % 7 == 0) a[0] = INT_MIN, a[n - 1] = INT_MAX;
		vector<MoQuery> qs;
		vector<i64> expected(q), sum(q);
		for (int id = 0; id < q; id ++) {
			int l = ri(0, n), r = ri(l, n);
			qs.push_back({ l, r, id });
			for (int i = l; i < r; i ++) {
				sum[id] += a[i];
				for (int j = i + 1; j < r; j ++)
					expected[id] += a[i] > a[j];
			}
		}
		shuffle(qs.begin(), qs.end(), gen);
		CHECK(mo_inversions(a, qs) == expected);
		i64 cur = 0;
		int seen = 0;
		mo(n, qs, [&](int i) { cur += a[i]; },
		   [&](int i) { cur -= a[i]; },
		   [&](int id) { CHECK(cur == sum[id]); seen ++; });
		CHECK(seen == q);

		// Ordered deque catches swapped left/right callbacks and incomplete rollback.
		deque<int> state;
		vector<bool> history;
		auto save = [&]() { return history.size(); };
		auto undo = [&](size_t s) {
			while (history.size() > s) {
				if (history.back()) state.pop_front();
				else state.pop_back();
				history.pop_back();
			}
		};
		vector<pair<int, int>> range(q);
		for (auto x : qs) range[x.id] = { x.l, x.r };
		for (int repeat = 0; repeat < 2; repeat ++) {
			seen = 0;
			mo_rollback(n, qs,
			    [&](int i) { state.push_front(i); history.push_back(true); },
			    [&](int i) { state.push_back(i); history.push_back(false); },
			    save, undo, [&](int id) {
				    auto [l, r] = range[id];
				    vector<int> want(r - l);
				    iota(want.begin(), want.end(), l);
				    CHECK(vector<int>(state.begin(), state.end()) == want);
				    seen ++;
			    });
			CHECK(state.empty() && history.empty() && seen == q);
		}
	}
	int backward = 0, inside = 0, outside = 0;
	for (int it = 0; it < 300; it ++) {
		int n = ri(1, 60);
		vector<int> a(n), initial;
		for (int &x : a) x = ri(0, 9);
		initial = a;
		struct Change { int pos, before, after; };
		vector<Change> changes;
		vector<MoTimeQuery> qs;
		vector<int> expected;
		for (int j = 0; j < 150; j ++) {
			if (ri(0, 2) == 0) {
				int p = ri(0, n - 1), x = ri(0, 9);
				changes.push_back({ p, a[p], x });
				a[p] = x;
			} else {
				int l = ri(0, n), r = ri(l, n);
				qs.push_back({ l, r, (int)changes.size(), (int)qs.size() });
				expected.push_back(set<int>(a.begin() + l, a.begin() + r).size());
			}
		}
		shuffle(qs.begin(), qs.end(), gen);
		a = initial;
		vector<int> freq(10), active(n);
		int distinct = 0, seen = 0;
		auto add = [&](int i) {
			CHECK(active[i] == 0);
			active[i] = 1;
			distinct += !freq[a[i]] ++;
		};
		auto del = [&](int i) {
			CHECK(active[i] == 1);
			active[i] = 0;
			distinct -= !--freq[a[i]];
		};
		mo_with_updates(n, qs, add, del,
		    [&](int k, bool forward, int l, int r) {
			    auto c = changes[k];
			    CHECK(a[c.pos] == (forward ? c.before : c.after));
			    bool in = l <= c.pos && c.pos < r;
			    CHECK(active[c.pos] == in);
			    if (in) del(c.pos), inside ++;
			    else outside ++;
			    a[c.pos] = forward ? c.after : c.before;
			    if (in) add(c.pos);
			    backward += !forward;
		    }, [&](int id) { CHECK(distinct == expected[id]); seen ++; });
		CHECK(seen == (int)qs.size());
	}
	CHECK(backward && inside && outside);
	int read = 0;
	mo_with_updates(0, { { 0, 0, 0, 0 } },
	    [&](int) { CHECK(false); }, [&](int) { CHECK(false); },
	    [&](int, bool, int, int) { CHECK(false); },
	    [&](int id) { CHECK(id == 0); read ++; });
	CHECK(read == 1);
	mo_with_updates(0, {}, [&](int) { CHECK(false); },
	    [&](int) { CHECK(false); },
	    [&](int, bool, int, int) { CHECK(false); },
	    [&](int) { CHECK(false); });
	// Large known answer checks 64-bit accumulation without relying on a second implementation.
	int n = 100000;
	vector<int> a(n);
	iota(a.rbegin(), a.rend(), 0);
	auto ans = mo_inversions(a, { { 0, n, 0 }, { 123, n - 321, 1 }, { n, n, 2 } });
	CHECK(ans[0] == (i64)n * (n - 1) / 2);
	i64 len = n - 444;
	CHECK(ans[1] == len * (len - 1) / 2 && ans[2] == 0);
	done("mo variants");
}
