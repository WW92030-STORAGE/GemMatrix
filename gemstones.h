#ifndef GEMSTONES_H_GEMMATRIX_EXT
#define GEMSTONES_H_GEMMATRIX_EXT

#include <vector>
#include <cstdint>
#include <climits>
#include <iostream>
#include <algorithm>
#include <cfloat>
#include <string>
#include <ctime>

// LOWER 8 BITS = Color. 0 denotes an empty space. 255 denotes a rock that must be destroyed using an explosion.
// 1 - 7 denote the standard colors. There are more bits in case we want more colors.
// BIT 9 = Power/Flame gem (created on a 4-line. destroys neighbboring tiles)
// BIT 10 = Hypercube (created on a 5-line. destroys all gems identical to the one it is matched with. If it is exploded it assumes the form of the responsible tile.)
// Bit 11 - Star/Lightning gem (created on two 3-lines. destroys gems in its row and column.)

#define LOWER_BITS 8
#define POWER_FLAG (1<<9)
#define HYPERCUBE_FLAG (1<<10)
#define STAR_FLAG (1<<11)

#define GEM_TYPE uint16_t
#define score_t int64_t

#define move_t std::pair<std::pair<int, int>, std::pair<int, int>>

const move_t MOVE_NIL = {{-1, -1}, {-1, -1}};

#define N_TYPES 7

std::string to_string(move_t move) {
	return "[(" + std::to_string(move.first.first) + ", " + std::to_string(move.first.second) + "), (" + std::to_string(move.second.first) + ", " + std::to_string(move.second.second) + ")]";
}

class GemMatrix {
	public:
	std::vector<std::vector<GEM_TYPE>> mat;
	int N, M;
	score_t score = 0;

	// The grid is denoted (x, y). The x-axis increases rightwards and the y-axis increases upwards.
	// This means (0, 0) is the bottom left, and gravity moves down the y-axis.

	GemMatrix(int n = 8, int m = 8) {
		score = 0;
		N = n;
		M = m;
		mat = std::vector<std::vector<GEM_TYPE>>(N, std::vector<GEM_TYPE>(M, 0));
	}

	GemMatrix(const GemMatrix& other) {
		score = other.score;
		N = other.N;
		M = other.M;
		mat = std::vector<std::vector<GEM_TYPE>>(N, std::vector<GEM_TYPE>(M, 0));
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < M; j++) mat[i][j] = other.mat[i][j];
		}
	}

	// reset
	void reset() {
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < M; j++) mat[i][j] = 0;
		}
	}

	// apply gravity
	void grav() {
		for (int x = 0; x < N; x++) {
			int Y = 0; // index of the swap location
			for (int y = 0; y < M; y++) {
				if (mat[x][y] == 0) continue;
				std::swap(mat[x][Y], mat[x][y]);
				Y++;
			}
			for (; Y < M; Y++) mat[x][Y] = 0;
		}
	}

	// generate a random gem that can appear naturally
	inline GEM_TYPE randomGem() {
		return 1 + (rand() % N_TYPES);
	}

	// place a random, non conflicting, gem
	void placeRandomNoMatchGem(int x, int y) {
		std::vector<bool> ALLOWED((1<<LOWER_BITS), 1);
		const int MAGICNUM = (1<<LOWER_BITS) - 1;

		if (x < N - 2) {
			if (mat[x + 1][y] == mat[x + 2][y]) ALLOWED[mat[x + 1][y] & MAGICNUM] = 0;
		}
		if (x < N - 1 && x > 0) {
			if (mat[x - 1][y] == mat[x + 1][y]) ALLOWED[mat[x - 1][y] & MAGICNUM] = 0;
		}
		if (x > 1) {
			if (mat[x - 2][y] == mat[x - 1][y]) ALLOWED[mat[x - 1][y] & MAGICNUM] = 0;
		}

		if (y < M - 2) {
			if (mat[x][y + 1] == mat[x][y + 2]) ALLOWED[mat[x][y + 1] & MAGICNUM] = 0;
		}
		if (y < M - 1 && y > 0) {
			if (mat[x][y - 1] == mat[x][y + 1]) ALLOWED[mat[x][y - 1] & MAGICNUM] = 0;
		}
		if (y > 1) {
			if (mat[x][y - 2] == mat[x][y - 1]) ALLOWED[mat[x][y - 1] & MAGICNUM] = 0;
		}
		std::vector<int> rem;
		for (int i = 1; i <= N_TYPES; i++) {
			if (ALLOWED[i]) rem.push_back(i);
		}
		if (rem.size() <= 0) return;
		mat[x][y] = rem[rand() % rem.size()];
	}

	// fill with random gems. 
	void fillrand() {
		for (int x = 0; x < N; x++) {
			for (int y = 0; y < M; y++) {
				if (mat[x][y] != 0) continue;
				placeRandomNoMatchGem(x, y);
			}
		}
	}

	// clear existing matches once, with no regard to special effects
	score_t clearmatchnospecial() {
		std::vector<std::vector<bool>> clear(N, std::vector<bool>(M, 0));

		for (int x = 0; x < N; x++) {
			for (int y = 0; y < M - 2; y++) {
				if (mat[x][y] == mat[x][y + 1] && mat[x][y + 1] == mat[x][y + 2] && mat[x][y]) {
					clear[x][y] = 1;
					clear[x][y + 1] = 1;
					clear[x][y + 2] = 1;
				}
			}
		}
		for (int x = 0; x < N - 2; x++) {
			for (int y = 0; y < M; y++) {
				if (mat[x][y] == mat[x + 1][y] && mat[x + 1][y] == mat[x + 2][y] && mat[x][y]) {
					clear[x][y] = 1;
					clear[x + 1][y] = 1;
					clear[x + 2][y] = 1;
				}
			}
		}

		score_t res = 0;
		for (int x = 0; x < N; x++) {
			for (int y = 0; y < M; y++) {
				if (clear[x][y]) {
					mat[x][y] = 0;
					res++;
				}
			}
		}
		return res;
	}

	// Simply swap two positions
	void swap(move_t pos) {
		std::swap(mat[pos.first.first][pos.first.second], mat[pos.second.first][pos.second.second]);
	}
	
	// Does it do anything?
	bool isProductive(move_t pos) {
		swap(pos);

		int x0 = pos.first.first;
		int y0 = pos.first.second;
		int x1 = pos.second.first;
		int y1 = pos.second.second;

		// for each piece, in each direction: check {d, d-1, d-2} position (i.e. all possible lines of 3)
		bool good = false;
		for (int d = 0; d < 3; d++) {
			if (x0 + d - 2 >= 0 && x0 + d < N) {
				if (mat[x0 + d - 2][y0] == mat[x0 + d - 1][y0] && mat[x0 + d - 1][y0] == mat[x0 + d][y0] && mat[x0 + d][y0]) {
					good = true;
					break;
				}
			}
			if (x1 + d - 2 >= 0 && x1 + d < N) {
				if (mat[x1 + d - 2][y1] == mat[x1 + d - 1][y1] && mat[x1 + d - 1][y1] == mat[x1 + d][y1] && mat[x1 + d][y1]) {
					good = true;
					break;
				}
			}

			if (y0 + d - 2 >= 0 && y0 + d < M) {
				if (mat[x0][y0 + d - 2] == mat[x0][y0 + d - 1] && mat[x0][y0 + d - 1] == mat[x0][y0 + d] && mat[x0][y0 + d]) {
					good = true;
					break;
				}
			}
			if (y1 + d - 2 >= 0 && y1 + d < M) {
				if (mat[x1][y1 + d - 2] == mat[x1][y1 + d - 1] && mat[x1][y1 + d - 1] == mat[x1][y1 + d] && mat[x1][y1 + d]) {
					good = true;
					break;
				}
			}
		}


		swap(pos);
		return good;
	}

	bool hasLegalMoves() {
		for (int x = 0; x < N; x++) {
			for (int y = 0; y < M - 1; y++) {
				move_t move = {{x, y}, {x, y + 1}};
				if (isProductive(move)) return true;
			}
		}
		for (int x = 0; x < N - 1; x++) {
			for (int y = 0; y < M; y++) {
				move_t move = {{x, y}, {x + 1, y}};
				if (isProductive(move)) return true;
			}
		}
		return false;
	}

	move_t hint() {
		std::vector<move_t> moves;
		for (int x = 0; x < N; x++) {
			for (int y = 0; y < M - 1; y++) {
				move_t move = {{x, y}, {x, y + 1}};
				if (isProductive(move)) moves.push_back(move);
			}
		}
		for (int x = 0; x < N - 1; x++) {
			for (int y = 0; y < M; y++) {
				move_t move = {{x, y}, {x + 1, y}};
				if (isProductive(move)) moves.push_back(move);
			}
		}
		if (moves.size()) return moves[rand() % moves.size()];
		return MOVE_NIL;
	}

	// clear matches with regards to specials
	// essentially:
	// ZEROTH any occurrences of teh next three events are recorded. Then the next three events occur in the following order:

	// FIRST any matches are cleared
	// SECOND if a special gem is activated then its effects are done.
	// LASTLY if it's a special configuration then a special gem is generated at the middle or intersection of the responsible lines
	// (if the location is ambiguous then one is chosen randomly)

	// Step ZERO occurs in the order: HYPERCUBE, STAR, POWER


	// For the base version we have no special gems so only simple clears.

	score_t move(move_t pos, bool fill_missing = true) {
		if (!isProductive(pos)) return 0;
		swap(pos);

		// Each one is a list of positions.
		std::vector<std::pair<int, int>> toclear;

		// These next ones are lists of entries which have 3 components: a position (2 comps) and a create or destroy marker (3rd comp).
		std::vector<std::vector<int>> POWER;
		std::vector<std::vector<int>> HYPERCUBE;
		std::vector<std::vector<int>> STAR;

		// Base game: Clear all matches
		score_t res = 0;
		while (true) {
			score_t delta = clearmatchnospecial();
			if (!delta) break;
			res += delta;
			grav();
			if (fill_missing) fillrand();
		}
		score += res;
		return res;
	}

	// Full initialization.
	void init() {
		reset();
		fillrand();
		int CNT = 64;
		while (CNT--) {
			bool x = clearmatchnospecial();
			grav();
			fillrand();
			if (!x) return;
		}
	}
	// display the matrix
	void disp() {
		int LEN = 1;
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < M; j++) {
				int len = std::to_string(mat[i][j]).length();
				LEN = std::max(LEN, len);
			}
		}
		for (int y = M - 1; y >= 0; y--) {
			for (int x = 0; x < N; x++) {
				std::string s = std::to_string(mat[x][y]);
				while (s.length() < LEN) s = "0" + s;
				s = s.substr(0, LEN);
				std::cout << s << " ";
			}
			std::cout << std::endl;
		}
	}
};

#endif