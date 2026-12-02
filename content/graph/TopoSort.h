/**
 * @title 拓扑排序与有向环判定（Kahn）
 * @brief 返回 DAG 的一个拓扑序，有环返回 nullopt。
 * @note 顶点从 0 开始；支持重边、自环以及空图。
 * @usage auto order = topo_sort(g);
 * @time O(n+m) 时间，O(n) 额外空间。
 * @depends contest/Base.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"

optional<vector<int>> topo_sort(const vector<vector<int>> &g) {
	vector<int> deg(g.size()), order;
	for (const auto &adj : g)
		for (int v : adj) deg[v] ++;
	for (int u = 0; u < (int)g.size(); u ++)
		if (!deg[u]) order.push_back(u);
	for (int i = 0; i < (int)order.size(); i ++)
		for (int v : g[order[i]])
			if (!--deg[v]) order.push_back(v);
	if (order.size() != g.size()) return nullopt;
	return order;
}
