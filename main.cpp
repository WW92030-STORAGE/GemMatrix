#include <vector>
#include <iostream>

#include "gemstones.h"
#include "gemmatrixai.h"

using namespace std;

int main() {
	srand(time(0));	// seed 2 and depth 6 survives 1024 turns (game hard cuts off there) with score 5508
	GemMatrix mat(8, 8);
	mat.init();
	mat.disp();
	cout << mat.isProductive({{2, 0}, {2, 1}}) << "\n";
	int val = mat.move({{2, 0}, {2, 1}});
	cout << val << "\n";
	mat.disp();

	int N = 32;

	int64_t average = 0;
	for (int i = 0; i < N; i++) {
		auto sc = evaluate(false);
		cout << (i + 1) << "/" << N << ": " << sc << "\n";
		average += sc;
	}
	cout << (double)(average) / N << endl;
	/*
	On an 8 by 8 grid:
	Depth 4 scores average around 1000-1100
	Depth 3 averages around 600-700
	Depth 2 averages around 400-500

	all scores are extremely volatile with rather high variance (e.g. depth 4 can have as low as just over 100 to well over 2000)

	all games cut off at 1024 moves regardless of losing
	*/ 
	return 0;
}