/**
 * @title 带修莫队
 * @brief 在离线单点修改与区间查询之间移动左右端点和时间。
 * @note 查询 {l,r,t,id}：半开区间 [l,r)，t 为此前修改数，id 为 0..q-1 的排列。
 * 初始统计为空、数组为修改前版本；add/del 接收下标，要求与加入方向无关。
 * change(k,forward,l,r) 应用／撤销第 k 次修改：位置在 [l,r) 内时先删旧值、改数组、再加新值。
 * 必须记录每次修改前后的值。结束保留最后处理的区间与版本；read 只保存答案。
 * @time 块长 B 约 n^(2/3)；O(q log q + qB + n²/B + u(n/B+1)²) 次常数时间操作。
 * @depends contest/Base.h, supplement/Mo.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"
#include "Mo.h"

struct MoTimeQuery {
	int l, r, t, id;
};
template <class Add, class Del, class Change,
          class Read>
void mo_with_updates(int n, vector<MoTimeQuery> qs,
                     Add add, Del del,
                     Change change, Read read) {
	int b = max(1, (int)pow(max(n, 1), 2.0 / 3));
	sort(qs.begin(), qs.end(), [&](auto a, auto c) {
		int x = a.l / b, y = c.l / b;
		if (x != y) return x < y;
		int u = a.r / b, v = c.r / b;
		if (u != v) return x & 1 ? u > v : u < v;
		return (x + u) & 1 ? a.t > c.t : a.t < c.t;
	});
	int l = 0, r = 0, t = 0;
	for (auto q : qs) {
		assert(0 <= q.l && q.l <= q.r && q.r <= n);
		assert(q.t >= 0);
		while (t < q.t) change(t ++, true, l, r);
		while (t > q.t) change(--t, false, l, r);
		while (l > q.l) add(--l);
		while (r < q.r) add(r ++);
		while (l < q.l) del(l ++);
		while (r > q.r) del(--r);
		read(q.id);
	}
}
