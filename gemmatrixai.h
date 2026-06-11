#ifndef GEMMATRIXAI_GEMMATRIX_EXT
#define GEMMATRIXAI_GEMMATRIX_EXT

#include <cstdint>
#include <algorithm>
#include <climits>

#include "gemstones.h"

/*

Expectimax evaluation. Max layer maximizes nuber of popped gems, chance layer does random fills of the emptied cells (but ends up doing a min over all these fills)

*/

class GemMatrixAI {
    public:

    // Evaluates a single max --> chance layer
    std::pair<move_t, score_t> minimax(GemMatrix matrix, int depth = 4, bool isMaximizing = true, int num_rolls = 8) {
        if (depth <= 0) return {MOVE_NIL, matrix.score};
        if (!matrix.hasLegalMoves()) return {MOVE_NIL, 0};

        move_t chosen = MOVE_NIL;
        score_t diff = INT_MIN;

        if (isMaximizing) {

            for (int x = 0; x < matrix.N; x++) {
                for (int y = 0; y < matrix.M - 1; y++) {
                    move_t move = {{x, y}, {x, y + 1}};
                    if (!matrix.isProductive(move)) continue;
                    GemMatrix next(matrix);

                    next.move(move, false);
                    score_t score = minimax(next, depth - 1, false).second;
                    if (score > diff) {
                        diff = score;
                        chosen = move;
                    }
                }
            }

            for (int x = 0; x < matrix.N - 1; x++) {
                for (int y = 0; y < matrix.M; y++) {
                    move_t move = {{x, y}, {x + 1, y}};
                    if (!matrix.isProductive(move)) continue;
                    GemMatrix next(matrix);

                    next.move(move, false);
                    score_t score = minimax(next, depth - 1, false).second;
                    if (score > diff) {
                        diff = score;
                        chosen = move;
                    }
                }
            }
        } else {
            diff = INT_MAX;
            for (int i = 0; i < num_rolls; i++) {
                GemMatrix next(matrix);
                next.fillrand();
                diff = std::min(diff, minimax(next, depth - 1, true).second);
            }
        }

        return {chosen, diff};
    }
};

score_t evaluate(bool verbose = false, int MAX_MOVES = 1024) {
    GemMatrixAI bot;
    GemMatrix matrix;
    matrix.init();

    int count = 0;
    while (matrix.hasLegalMoves()) {
        count++;
        // std::cout << "LEGAL MOVES? " << matrix.hasLegalMoves() << " " << to_string(matrix.hint()) << "\n";
        move_t move = bot.minimax(matrix, 4).first;
        if (verbose) std::cout << (count) << ": " <<  to_string(move) << "\n";
        matrix.move(move);
        if (verbose) matrix.disp();
        

        if (count >= MAX_MOVES) break;
    }

    return matrix.score;
}

#endif