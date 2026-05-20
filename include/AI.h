#pragma once
#include "Board.h"

// ─── AI Engine — Strategy Pattern ─────────────────────────────────────────────
// The Strategy Pattern is expressed through the `depth` parameter:
// the algorithm (alphaBeta minimax) stays the same, but its behaviour —
// how many plies it looks ahead — is swapped at runtime by passing a
// different depth value.  Callers never need to change the algorithm itself.
//
//   Squire (Easy)  → depth 1   (~30 nodes evaluated)
//   Knight (Medium)→ depth 3   (~27 000 nodes, pruned to ~300)
//   King   (Hard)  → depth 4   (~810 000 nodes, pruned to ~900)

int  alphaBeta(Board& b, int depth, int alpha, int beta, bool maxing);
Move bestMove (Board& b, Color col, int depth);
