/**
 * @title 带负权最短路（Bellman–Ford／Floyd–Warshall）
 * @brief 求单源或全点对最短路，标记可达负环影响的终点。
 * @note 有向边 (u,v,w)，0-based，w 为 i64。结果为 i128；
 * INF 表示不可达，-INF 表示距离无下界，其余为精确距离。
 * @usage using namespace signed_paths; auto d = bellman_ford(n, ed, s);
 * @time 单源 O(nm+n) 时间、O(n+m) 空间；全点对 O(n³+m) 时间、O(n²) 空间。
 * @depends contest/Base.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"

namespace signed_paths {
using Edge = tuple<int, int, i64>;
constexpr i128 INF = i128(1) << 100;

vector<i128> bellman_ford(int n, const vector<Edge> &ed, int s) {
	vector<i128> d(n, INF);
	d[s] = 0;
	for (int i = 1; i < n; i ++) {
		bool changed = false;
		for (auto [u, v, w] : ed)
			if (d[u] != INF && d[v] > d[u] + w) {
				d[v] = d[u] + w;
				changed = true;
			}
		if (!changed) return d;
	}
	vector<vector<int>> g(n);
	queue<int> q;
	vector<bool> bad(n);
	for (auto [u, v, w] : ed) {
		g[u].push_back(v);
		if (!bad[v] && d[u] != INF && d[v] > d[u] + w)
			bad[v] = true, q.push(v);
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		d[u] = -INF;
		for (int v : g[u])
			if (!bad[v]) bad[v] = true, q.push(v);
	}
	return d;
}

vector<vector<i128>> floyd_warshall(int n, const vector<Edge> &ed) {
	vector d(n, vector<i128>(n, INF));
	for (int i = 0; i < n; i ++) d[i][i] = 0;
	for (auto [u, v, w] : ed) d[u][v] = min(d[u][v], i128(w));
	for (int k = 0; k < n; k ++)
		for (int i = 0; i < n; i ++) if (d[i][k] != INF)
			for (int j = 0; j < n; j ++) if (d[k][j] != INF)
				d[i][j] = min(d[i][j],
				    max(-INF, d[i][k] + d[k][j]));
	// 能从 i 经过负环到 j，恰好对应距离无下界。
	for (int k = 0; k < n; k ++) if (d[k][k] < 0)
		for (int i = 0; i < n; i ++) if (d[i][k] != INF)
			for (int j = 0; j < n; j ++)
				if (d[k][j] != INF) d[i][j] = -INF;
	return d;
}
} // namespace signed_paths
