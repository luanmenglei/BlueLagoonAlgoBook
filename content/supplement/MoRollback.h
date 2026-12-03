/**
 * @title 回滚莫队
 * @brief 仅用两端加入、快照和回滚处理静态区间查询。
 * @note 半开区间 [l,r)，id 为 0..q-1 的排列；初始状态为空。
 * left/right 接收加入的下标；save() 返回快照，undo(s) 恢复全部统计及日志。
 * read(id) 保存答案且不得改变状态。结束恢复初始快照。
 * @time O(q log q + (n+q) sqrt(n)) 次常数时间状态操作；回滚按撤销量计。
 * @depends contest/Base.h, supplement/Mo.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"
#include "Mo.h"

template <class Left, class Right, class Save,
          class Undo, class Read>
void mo_rollback(int n, vector<MoQuery> qs,
                 Left left, Right right, Save save,
                 Undo undo, Read read) {
	int b = max(1, (int)sqrt(max(n, 1)));
	sort(qs.begin(), qs.end(), [&](auto a, auto c) {
		if (a.l / b != c.l / b)
			return a.l / b < c.l / b;
		return a.r < c.r;
	});
	auto empty = save();
	int block = -1, end = 0, r = 0;
	for (auto q : qs) {
		assert(0 <= q.l && q.l <= q.r && q.r <= n);
		if (q.l / b != block) {
			undo(empty);
			block = q.l / b;
			r = end = min(n, (block + 1) * b);
		}
		if (q.r <= end) {
			auto s = save();
			for (int i = q.l; i < q.r; i ++)
				right(i);
			read(q.id);
			undo(s);
		} else {
			while (r < q.r) right(r ++);
			auto s = save();
			for (int i = end; i > q.l;)
				left(--i);
			read(q.id);
			undo(s);
		}
	}
	undo(empty);
}
