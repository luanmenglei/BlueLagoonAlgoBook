/**
 * @title 最小生成森林（Kruskal）
 * @brief 返回森林的总权（i128）和选中边的原始下标。
 * @note 无向边 (权值,u,v)，顶点和边均从 0 开始。允许重边、自环、负权及孤立点。
 * @usage auto [w, ids] = kruskal(n, ed); 分量数为 n-ids.size()。
 * @time O(n+m log(m+1)) 时间，O(n+m) 空间。
 * @depends contest/Base.h, data-structures/DSU.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"
#include "../data-structures/DSU.h"

pair<i128, vector<int>> kruskal(int n,
        const vector<tuple<i64, int, int>> &ed) {
	vector<int> order(ed.size()), ids;
	iota(order.begin(), order.end(), 0);
	sort(order.begin(), order.end(), [&](int a, int b) {
		return get<0>(ed[a]) < get<0>(ed[b]);
	});
	DSU d(n);
	i128 sum = 0;
	for (int id : order) {
		auto [w, u, v] = ed[id];
		if (d.find(u) == d.find(v)) continue;
		d.join(u, v);
		sum += w;
		ids.push_back(id);
	}
	return { sum, ids };
}
