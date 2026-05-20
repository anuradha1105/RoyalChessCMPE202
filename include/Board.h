#pragma once
#include "Types.h"
#include <array>
#include <vector>

// ─── Board ────────────────────────────────────────────────────────────────────
// Owns the game state: 8×8 grid, turn, en-passant target, move history.
// Pure chess logic — no Qt, no UI.  BoardWidget reads this to render.
class Board {
public:
    std::array<std::array<Square,8>,8> g;
    Color turn = Color::White;
    Pos   ep;
    std::vector<Move> history;

    void reset();

    Square&       at(Pos p)       { return g[p.r][p.c]; }
    const Square& at(Pos p) const { return g[p.r][p.c]; }

    Pos  findKing(Color col) const;
    bool attacked(Pos pos, Color by) const;
    bool inCheck (Color col) const { return attacked(findKing(col), opp(col)); }

    // Template Method Pattern:
    // legalMoves() defines the skeleton: generate pseudo-moves → make →
    // test legality → undo → collect.  The per-piece generation step is
    // the "variant" part; the filter-by-check step is fixed here.
    std::vector<Move> pseudoMoves(Color col) const;
    std::vector<Move> legalMoves (Color col);

    // Command Pattern execution / reversal
    void make(const Move& m);
    void undo(const Move& m);

    // Material-balance evaluation used by AI
    int evaluate() const;
};

// ─── Piece value table ────────────────────────────────────────────────────────
int pieceVal(PType t);
