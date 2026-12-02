/**
 * @title 动态长度位集（DynamicBitset）
 * @brief 按机器字做交、并、异或、左右移、计数与置位枚举。
 * @note 构造时给定位数 n，可为 0；下标 0..n-1。二元操作要求等长。
 * 移位补零，越界位丢弃。next(i) 查 i 后首个 1，找不到返回 n；next(-1) 起扫。
 * @usage auto t = b; t <<= k; b |= t; // 0/1 背包
 * @time 单点 O(1)，整组运算与计数 O(ceil(n/64))；完整枚举 O(ceil(n/64)+置位数)。
 * @depends contest/Base.h
 * @author BlueLagoon
 * @source BlueLagoon implementation; standard algorithm
 * @license CC0-1.0
 */
#pragma once
#include "../contest/Base.h"

class DynamicBitset {
	int n;
	vector<u64> a;
	void trim() {
		if (n % 64) a.back() &= (1ULL << (n % 64)) - 1;
	}

public:
	explicit DynamicBitset(int n) : n(n), a((n + 63LL) / 64) {}
	bool test(int i) const {
		assert(0 <= i && i < n);
		return a[i / 64] >> (i % 64) & 1;
	}
	void set(int i, bool on = true) {
		assert(0 <= i && i < n);
		u64 bit = 1ULL << (i % 64);
		if (on) a[i / 64] |= bit;
		else a[i / 64] &= ~bit;
	}
	int count() const {
		int ans = 0;
		for (u64 x : a) ans += popcount(x);
		return ans;
	}
	int next(int i) const {
		assert(-1 <= i && i <= n);
		if (i >= n - 1) return n;
		int j = (i + 1) / 64;
		u64 x = a[j] & (~0ULL << ((i + 1) % 64));
		while (!x && ++j < (int)a.size()) x = a[j];
		return x ? 64 * j + countr_zero(x) : n;
	}
	DynamicBitset &operator&=(const DynamicBitset &b) {
		assert(n == b.n);
		for (int j = 0; j < (int)a.size(); j ++) a[j] &= b.a[j];
		return *this;
	}
	DynamicBitset &operator|=(const DynamicBitset &b) {
		assert(n == b.n);
		for (int j = 0; j < (int)a.size(); j ++) a[j] |= b.a[j];
		return *this;
	}
	DynamicBitset &operator^=(const DynamicBitset &b) {
		assert(n == b.n);
		for (int j = 0; j < (int)a.size(); j ++) a[j] ^= b.a[j];
		return *this;
	}
	DynamicBitset &operator<<=(int k) {
		assert(k >= 0);
		int w = k / 64, r = k % 64;
		for (int j = (int)a.size() - 1; j >= 0; j --) {
			int i = j - w;
			u64 x = i >= 0 ? a[i] << r : 0;
			if (r && i > 0) x |= a[i - 1] >> (64 - r);
			a[j] = x;
		}
		trim();
		return *this;
	}
	DynamicBitset &operator>>=(int k) {
		assert(k >= 0);
		int w = k / 64, r = k % 64, m = a.size();
		for (int j = 0; j < m; j ++) {
			int i = j + w;
			u64 x = i < m ? a[i] >> r : 0;
			if (r && i + 1 < m) x |= a[i + 1] << (64 - r);
			a[j] = x;
		}
		return *this;
	}
};
