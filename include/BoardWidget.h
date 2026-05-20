#pragma once
#include "Board.h"
#include "AI.h"
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QTimer>
#include <functional>
#include <vector>

// ─── BoardWidget — View + Observer Pattern ────────────────────────────────────
// View in MVC: reads Board (Model) to render, never touches DataMgr or network.
//
// Observer Pattern:
//   onEvent  — fires game-state events ("checkmate:White", "stalemate",
//               "check", "ai_moved") to any subscriber (MainWindow).
//   onNetworkMove — fires when the local player moves in a network game,
//               so MainWindow can relay the move to NetworkManager.
//
// Decorator Pattern:
//   paintEvent() layers visuals on top of the base board squares:
//     1. Base squares (light/dark)
//     2. Last-move highlight  (yellow tint)
//     3. Selected-square highlight
//     4. Legal-move hint dots  ← visual behaviour added without subclassing
//     5. Check overlay (red king square)
//     6. Piece glyphs
//     7. Coordinate labels
//   Each layer "decorates" the canvas with additional visual information.
class BoardWidget : public QWidget {
    Q_OBJECT
public:
    Board board;
    Color playerColor = Color::White;
    int   aiDepth     = 3;
    bool  gameActive  = false;
    Pos   selected;
    std::vector<Pos>  hints;
    std::vector<Move> cachedLegalMoves;

    // Observer callbacks
    std::function<void(const QString&)>     onEvent;        // game events → MainWindow
    std::function<void(int,int,int,int)>    onNetworkMove;  // local move  → NetworkManager

    explicit BoardWidget(QWidget* p=nullptr);

    void startGame(Color pc, int depth);
    void stopGame();

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* e) override;

private slots:
    void doAI();

private:
    // Decorator layers — each method adds one visual layer to the painter
    void drawLastMoveHighlight(QPainter& p, int sz);
    void drawSelectionAndHints(QPainter& p, int sz);
    void drawCheckOverlay     (QPainter& p, int sz);
    void drawPieces           (QPainter& p, int sz);
    void drawCoords           (QPainter& p, int sz);

    void checkGameState();
    int  squareSize() const { return std::min(width(),height())/8; }
    QPoint toScreen(Pos p, int sz) const { return {p.c*sz,(7-p.r)*sz}; }
    Pos    toBoard (QPoint pt)     const;
};
