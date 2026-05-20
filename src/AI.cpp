#include "AI.h"
#include <climits>
#include <algorithm>

// ─── Alpha-Beta Minimax ───────────────────────────────────────────────────────
// Recursively explores the game tree to `depth` plies.
// Alpha-Beta pruning cuts branches that cannot influence the root decision,
// reducing worst-case nodes from O(b^d) to O(b^(d/2)).
int alphaBeta(Board& b, int depth, int alpha, int beta, bool maxing){
    if(depth==0) return b.evaluate();

    Color col = maxing ? Color::White : Color::Black;
    auto moves = b.legalMoves(col);

    // No moves: checkmate or stalemate
    if(moves.empty()) return b.inCheck(col) ? (maxing ? -15000 : 15000) : 0;

    if(maxing){
        int best=INT_MIN;
        for(auto& m:moves){
            b.make(m);
            best=std::max(best, alphaBeta(b,depth-1,alpha,beta,false));
            b.undo(m);
            alpha=std::max(alpha,best);
            if(beta<=alpha) break;   // β cut-off
        }
        return best;
    } else {
        int best=INT_MAX;
        for(auto& m:moves){
            b.make(m);
            best=std::min(best, alphaBeta(b,depth-1,alpha,beta,true));
            b.undo(m);
            beta=std::min(beta,best);
            if(beta<=alpha) break;   // α cut-off
        }
        return best;
    }
}

// ─── Best Move Selection ──────────────────────────────────────────────────────
Move bestMove(Board& b, Color col, int depth){
    auto moves=b.legalMoves(col);
    if(moves.empty()) return {};

    Move best=moves[0];
    bool maxing=(col==Color::White);
    int  bestVal=maxing ? INT_MIN : INT_MAX;

    for(auto& m:moves){
        b.make(m);
        int val=alphaBeta(b, depth-1, INT_MIN, INT_MAX, !maxing);
        b.undo(m);
        if(maxing ? val>bestVal : val<bestVal){ bestVal=val; best=m; }
    }
    return best;
}
