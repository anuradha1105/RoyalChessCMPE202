#include "BoardWidget.h"
#include <QTimer>
#include <algorithm>

BoardWidget::BoardWidget(QWidget* p) : QWidget(p){
    setMinimumSize(480,480);
    setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
}

void BoardWidget::startGame(Color pc, int depth){
    playerColor=pc; aiDepth=depth;
    board.reset(); gameActive=true;
    selected={}; hints.clear();
    update();
    if(playerColor==Color::Black) QTimer::singleShot(1000,this,&BoardWidget::doAI);
}

void BoardWidget::stopGame(){
    gameActive=false; selected={}; hints.clear(); update();
}

// ─── paintEvent — Decorator layers ───────────────────────────────────────────
void BoardWidget::paintEvent(QPaintEvent*){
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    int sz=squareSize();

    // Layer 1: base board squares
    for(int r=0;r<8;r++) for(int c=0;c<8;c++){
        bool light=(r+c)%2==0;
        p.fillRect(c*sz,(7-r)*sz,sz,sz, light?QColor("#D4A96A"):QColor("#8B5E1A"));
    }

    if(!gameActive){ drawCoords(p,sz); return; }

    // Layer 2-7: decorators applied sequentially
    drawLastMoveHighlight(p,sz);
    drawSelectionAndHints(p,sz);
    drawCheckOverlay     (p,sz);
    drawPieces           (p,sz);
    drawCoords           (p,sz);
}

// ─── Decorator layer implementations ─────────────────────────────────────────
void BoardWidget::drawLastMoveHighlight(QPainter& p, int sz){
    if(board.history.empty()) return;
    auto& lm=board.history.back();
    auto hl=[&](Pos pos){
        QPoint tl=toScreen(pos,sz);
        p.fillRect(tl.x(),tl.y(),sz,sz,QColor(255,255,0,80));
    };
    hl(lm.from); hl(lm.to);
}

void BoardWidget::drawSelectionAndHints(QPainter& p, int sz){
    if(selected.ok()){
        QPoint tl=toScreen(selected,sz);
        p.fillRect(tl.x(),tl.y(),sz,sz,QColor(255,255,0,140));
    }
    p.setPen(Qt::NoPen);
    for(auto& h:hints){
        QPoint tl=toScreen(h,sz);
        bool cap=(board.g[h.r][h.c].type!=PType::None);
        p.setBrush(QColor(0,0,0,cap?0:65));
        if(cap){
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(QColor(0,0,0,100),sz*0.08));
            p.drawEllipse(tl.x()+2,tl.y()+2,sz-4,sz-4);
            p.setPen(Qt::NoPen);
        } else {
            p.drawEllipse(tl.x()+sz/2-sz/6,tl.y()+sz/2-sz/6,sz/3,sz/3);
        }
    }
}

void BoardWidget::drawCheckOverlay(QPainter& p, int sz){
    if(board.inCheck(board.turn)){
        Pos kp=board.findKing(board.turn);
        QPoint tl=toScreen(kp,sz);
        p.fillRect(tl.x(),tl.y(),sz,sz,QColor(200,30,30,160));
    }
}

void BoardWidget::drawPieces(QPainter& p, int sz){
    static const QString wp[]={"♔","♕","♖","♗","♘","♙"};
    static const QString bp[]={"♚","♛","♜","♝","♞","♟"};
    static const PType order[]={
        PType::King,PType::Queen,PType::Rook,
        PType::Bishop,PType::Knight,PType::Pawn
    };
    QFont font=p.font(); font.setPixelSize(sz*0.72); p.setFont(font);
    for(int r=0;r<8;r++) for(int c=0;c<8;c++){
        auto& sq=board.g[r][c];
        if(sq.type==PType::None) continue;
        QString sym="?";
        for(int i=0;i<6;i++) if(order[i]==sq.type){ sym=(sq.col==Color::White?wp[i]:bp[i]); break; }
        QPoint tl=toScreen({r,c},sz);
        p.setPen(QColor(0,0,0,100));
        p.drawText(QRect(tl.x()+2,tl.y()+2,sz,sz),Qt::AlignCenter,sym);
        p.setPen(sq.col==Color::White?QColor(255,250,230):QColor(10,5,0));
        p.drawText(QRect(tl.x(),tl.y(),sz,sz),Qt::AlignCenter,sym);
    }
}

void BoardWidget::drawCoords(QPainter& p, int sz){
    QFont f("Georgia",sz/7); p.setFont(f);
    for(int i=0;i<8;i++){
        int rank=8-i;
        p.setPen((i%2==0)?QColor("#8B5E1A"):QColor("#D4A96A"));
        p.drawText(3,i*sz+14,QString::number(rank));
        QFontMetrics fm(f); QString letter=QString(QChar('a'+i));
        p.setPen((i%2==0)?QColor("#8B5E1A"):QColor("#D4A96A"));
        p.drawText(i*sz+sz-fm.horizontalAdvance(letter)-3,8*sz-3,letter);
    }
}

// ─── Mouse input ─────────────────────────────────────────────────────────────
void BoardWidget::mousePressEvent(QMouseEvent* e){
    if(!gameActive || e->button()!=Qt::LeftButton) return;
    if(board.turn!=playerColor) return;
    Pos pos=toBoard(e->pos());
    if(!pos.ok()) return;
    auto& sq=board.g[pos.r][pos.c];

    if(selected.ok()){
        for(auto& h:hints){
            if(h==pos){
                for(auto& m:cachedLegalMoves){
                    if(m.from==selected && m.to==pos){
                        board.make(m);
                        if(onNetworkMove) onNetworkMove(selected.r,selected.c,pos.r,pos.c);
                        selected={}; hints.clear(); cachedLegalMoves.clear();
                        update();

                        // Insufficient material check
                        int pieces=0;
                        for(int r=0;r<8;r++) for(int c=0;c<8;c++)
                            if(board.g[r][c].type!=PType::None) pieces++;
                        if(pieces<=2){ gameActive=false; if(onEvent) onEvent("stalemate"); return; }

                        bool oppInCheck=board.inCheck(board.turn);
                        auto oppMoves=board.legalMoves(board.turn);
                        if(oppMoves.empty()){
                            gameActive=false;
                            QString winner=(board.turn==Color::White)?"Black":"White";
                            if(onEvent) onEvent(oppInCheck?"checkmate:"+winner:"stalemate");
                        } else if(oppInCheck){
                            if(onEvent) onEvent("check");
                            QTimer::singleShot(400,this,&BoardWidget::doAI);
                        } else {
                            QTimer::singleShot(400,this,&BoardWidget::doAI);
                        }
                        return;
                    }
                }
            }
        }
    }

    if(sq.type!=PType::None && sq.col==playerColor){
        selected=pos; hints.clear();
        cachedLegalMoves=board.legalMoves(playerColor);
        for(auto& m:cachedLegalMoves) if(m.from==pos) hints.push_back(m.to);
        update();
    } else {
        selected={}; hints.clear(); cachedLegalMoves.clear(); update();
    }
}

// ─── AI slot ─────────────────────────────────────────────────────────────────
void BoardWidget::doAI(){
    if(!gameActive) return;
    if(board.turn==playerColor) return;
    Move m=bestMove(board, opp(playerColor), aiDepth);
    if(!m.from.ok()) return;
    board.make(m);
    selected={}; hints.clear(); cachedLegalMoves.clear();
    update();
    if(onEvent) onEvent("ai_moved");

    bool playerInCheck=board.inCheck(playerColor);
    auto playerMoves=board.legalMoves(playerColor);
    if(playerMoves.empty()){
        gameActive=false;
        QString winner=(playerColor==Color::White)?"Black":"White";
        if(onEvent) onEvent(playerInCheck?"checkmate:"+winner:"stalemate");
        return;
    }
    // Insufficient material
    int pieces=0;
    for(int r=0;r<8;r++) for(int c=0;c<8;c++)
        if(board.g[r][c].type!=PType::None) pieces++;
    if(pieces<=2){ gameActive=false; if(onEvent) onEvent("stalemate"); return; }
    if(playerInCheck) if(onEvent) onEvent("check");
}

void BoardWidget::checkGameState(){
    auto moves=board.legalMoves(board.turn);
    if(moves.empty()){
        gameActive=false;
        if(board.inCheck(board.turn)){
            QString winner=(board.turn==Color::White)?"Black":"White";
            if(onEvent) onEvent("checkmate:"+winner);
        } else {
            if(onEvent) onEvent("stalemate");
        }
    } else if(board.inCheck(board.turn)){
        if(onEvent) onEvent("check");
    }
}

Pos BoardWidget::toBoard(QPoint pt) const {
    int sz=squareSize();
    int col=pt.x()/sz, row=pt.y()/sz;
    if(row<0||row>7||col<0||col>7) return {};
    row=7-row;
    return {row,col};
}
