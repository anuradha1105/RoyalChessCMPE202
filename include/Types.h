#pragma once

// ─── Color ────────────────────────────────────────────────────────────────────
enum class Color { White, Black, None };
inline Color opp(Color c){ return c==Color::White ? Color::Black : Color::White; }

// ─── Piece Type ───────────────────────────────────────────────────────────────
enum class PType { King, Queen, Rook, Bishop, Knight, Pawn, None };

// ─── Position ─────────────────────────────────────────────────────────────────
struct Pos {
    int r=-1, c=-1;
    bool ok() const { return r>=0 && r<8 && c>=0 && c<8; }
    bool operator==(const Pos& o) const { return r==o.r && c==o.c; }
    bool operator!=(const Pos& o) const { return !(*this==o); }
};

// ─── Move (Command Pattern data carrier) ──────────────────────────────────────
// Encapsulates all data needed by Board::make() and Board::undo()
// This is the Command Pattern: each Move object captures the intent
// and all state needed to execute OR reverse a chess move.
struct Move {
    Pos from, to;
    PType piece=PType::None, cap=PType::None;
    Color pCol=Color::None,  cCol=Color::None;
    Pos capPos;
    bool castle=false, enPassant=false, promotion=false;
    bool kSide=false;
};

// ─── Square ───────────────────────────────────────────────────────────────────
struct Square {
    PType type=PType::None;
    Color col=Color::None;
    bool moved=false;
};
