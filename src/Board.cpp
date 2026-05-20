#include "Board.h"
#include <algorithm>
#include <climits>

// ─── Piece values ─────────────────────────────────────────────────────────────
int pieceVal(PType t){
    switch(t){
        case PType::Pawn:   return 100;
        case PType::Knight: return 320;
        case PType::Bishop: return 330;
        case PType::Rook:   return 500;
        case PType::Queen:  return 900;
        case PType::King:   return 20000;
        default:            return 0;
    }
}

// ─── Reset ────────────────────────────────────────────────────────────────────
void Board::reset(){
    for(auto& row:g) for(auto& s:row) s={PType::None,Color::None,false};
    turn=Color::White; ep={}; history.clear();

    auto place=[&](int r,int c,PType t,Color col){ g[r][c]={t,col,false}; };
    // White back rank
    place(0,0,PType::Rook,  Color::White); place(0,1,PType::Knight,Color::White);
    place(0,2,PType::Bishop,Color::White); place(0,3,PType::Queen, Color::White);
    place(0,4,PType::King,  Color::White); place(0,5,PType::Bishop,Color::White);
    place(0,6,PType::Knight,Color::White); place(0,7,PType::Rook,  Color::White);
    for(int c=0;c<8;c++) place(1,c,PType::Pawn,Color::White);
    // Black back rank
    place(7,0,PType::Rook,  Color::Black); place(7,1,PType::Knight,Color::Black);
    place(7,2,PType::Bishop,Color::Black); place(7,3,PType::Queen, Color::Black);
    place(7,4,PType::King,  Color::Black); place(7,5,PType::Bishop,Color::Black);
    place(7,6,PType::Knight,Color::Black); place(7,7,PType::Rook,  Color::Black);
    for(int c=0;c<8;c++) place(6,c,PType::Pawn,Color::Black);
}

// ─── findKing ─────────────────────────────────────────────────────────────────
Pos Board::findKing(Color col) const {
    for(int r=0;r<8;r++) for(int c=0;c<8;c++)
        if(g[r][c].type==PType::King && g[r][c].col==col) return {r,c};
    return {};
}

// ─── Attack detection ─────────────────────────────────────────────────────────
bool Board::attacked(Pos pos, Color by) const {
    // Knights
    int kj[][2]={{2,1},{2,-1},{-2,1},{-2,-1},{1,2},{1,-2},{-1,2},{-1,-2}};
    for(auto& j:kj){
        Pos p{pos.r+j[0],pos.c+j[1]};
        if(p.ok()&&g[p.r][p.c].type==PType::Knight&&g[p.r][p.c].col==by) return true;
    }
    // Rook / Queen (straight)
    int sd[][2]={{1,0},{-1,0},{0,1},{0,-1}};
    for(auto& d:sd){
        Pos p=pos;
        while(true){
            p={p.r+d[0],p.c+d[1]};
            if(!p.ok()) break;
            auto& s=g[p.r][p.c];
            if(s.type!=PType::None){
                if(s.col==by&&(s.type==PType::Rook||s.type==PType::Queen)) return true;
                break;
            }
        }
    }
    // Bishop / Queen (diagonal)
    int bd[][2]={{1,1},{1,-1},{-1,1},{-1,-1}};
    for(auto& d:bd){
        Pos p=pos;
        while(true){
            p={p.r+d[0],p.c+d[1]};
            if(!p.ok()) break;
            auto& s=g[p.r][p.c];
            if(s.type!=PType::None){
                if(s.col==by&&(s.type==PType::Bishop||s.type==PType::Queen)) return true;
                break;
            }
        }
    }
    // King
    int kd[][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
    for(auto& d:kd){
        Pos p{pos.r+d[0],pos.c+d[1]};
        if(p.ok()&&g[p.r][p.c].type==PType::King&&g[p.r][p.c].col==by) return true;
    }
    // Pawns
    int pDir=(by==Color::White)?1:-1;
    for(int dc:{-1,1}){
        Pos p{pos.r-pDir,pos.c+dc};
        if(p.ok()&&g[p.r][p.c].type==PType::Pawn&&g[p.r][p.c].col==by) return true;
    }
    return false;
}

// ─── Pseudo-legal move generation ─────────────────────────────────────────────
std::vector<Move> Board::pseudoMoves(Color col) const {
    std::vector<Move> moves;

    for(int r=0;r<8;r++) for(int c=0;c<8;c++){
        auto& s=g[r][c];
        if(s.type==PType::None||s.col!=col) continue;
        Pos from{r,c};

        auto addMove=[&](Pos to){
            Move m; m.from=from; m.to=to; m.piece=s.type; m.pCol=col;
            auto& t=g[to.r][to.c];
            if(t.type!=PType::None){ m.cap=t.type; m.cCol=t.col; m.capPos=to; }
            if(s.type==PType::Pawn){
                int promRow=(col==Color::White)?7:0;
                if(to.r==promRow) m.promotion=true;
            }
            moves.push_back(m);
        };

        auto slide=[&](int dr,int dc){
            Pos p{r+dr,c+dc};
            while(p.ok()){
                auto& t=g[p.r][p.c];
                if(t.type!=PType::None){
                    if(t.col!=col){
                        Move m; m.from=from; m.to=p; m.piece=s.type; m.pCol=col;
                        m.cap=t.type; m.cCol=t.col; m.capPos=p;
                        moves.push_back(m);
                    }
                    break;
                }
                addMove(p);
                p={p.r+dr,p.c+dc};
            }
        };

        switch(s.type){
        case PType::Knight:{
            int j[][2]={{2,1},{2,-1},{-2,1},{-2,-1},{1,2},{1,-2},{-1,2},{-1,-2}};
            for(auto& jj:j){ Pos p{r+jj[0],c+jj[1]}; if(p.ok()&&g[p.r][p.c].col!=col) addMove(p); }
        } break;
        case PType::Bishop: slide(1,1);slide(1,-1);slide(-1,1);slide(-1,-1); break;
        case PType::Rook:   slide(1,0);slide(-1,0);slide(0,1);slide(0,-1);  break;
        case PType::Queen:
            slide(1,0);slide(-1,0);slide(0,1);slide(0,-1);
            slide(1,1);slide(1,-1);slide(-1,1);slide(-1,-1); break;
        case PType::King:{
            int d[][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
            for(auto& dd:d){ Pos p{r+dd[0],c+dd[1]}; if(p.ok()&&g[p.r][p.c].col!=col) addMove(p); }
            // Castling
            if(!s.moved && !inCheck(col)){
                auto trycastle=[&](bool ks){
                    int rc=ks?7:0; int steps=ks?2:-2;
                    if(g[r][rc].type==PType::Rook && !g[r][rc].moved){
                        bool clear=true;
                        for(int cc=std::min(c+steps,c);cc<=std::max(c+steps,c);cc++)
                            if(cc!=c && g[r][cc].type!=PType::None) clear=false;
                        if(clear){
                            bool safe=true;
                            for(int cc=c;cc!=(c+steps+(steps>0?1:-1));cc+=(steps>0?1:-1))
                                if(attacked({r,cc},opp(col))) safe=false;
                            if(safe){
                                Move m; m.from=from; m.to={r,c+(ks?2:-2)};
                                m.piece=PType::King; m.pCol=col;
                                m.castle=true; m.kSide=ks;
                                moves.push_back(m);
                            }
                        }
                    }
                };
                trycastle(true); trycastle(false);
            }
        } break;
        case PType::Pawn:{
            int dir=(col==Color::White)?1:-1;
            Pos fwd{r+dir,c};
            if(fwd.ok() && g[fwd.r][fwd.c].type==PType::None){
                addMove(fwd);
                int startR=(col==Color::White)?1:6;
                Pos fwd2{r+2*dir,c};
                if(r==startR && g[fwd2.r][fwd2.c].type==PType::None) addMove(fwd2);
            }
            for(int dc:{-1,1}){
                Pos diag{r+dir,c+dc};
                if(!diag.ok()) continue;
                if(g[diag.r][diag.c].type!=PType::None && g[diag.r][diag.c].col!=col) addMove(diag);
                if(diag==ep){
                    Move m; m.from=from; m.to=diag; m.piece=PType::Pawn; m.pCol=col;
                    m.enPassant=true; m.cap=PType::Pawn; m.cCol=opp(col); m.capPos={r,c+dc};
                    moves.push_back(m);
                }
            }
        } break;
        default: break;
        }
    }
    return moves;
}

// ─── Make (Command execute) ───────────────────────────────────────────────────
void Board::make(const Move& m){
    auto& from=g[m.from.r][m.from.c];
    auto& to  =g[m.to.r  ][m.to.c  ];
    if(m.enPassant) g[m.capPos.r][m.capPos.c]={PType::None,Color::None,false};
    if(m.castle){
        int rFrom=m.kSide?7:0, rTo=m.kSide?5:3;
        g[m.from.r][rTo]=g[m.from.r][rFrom]; g[m.from.r][rTo].moved=true;
        g[m.from.r][rFrom]={PType::None,Color::None,false};
    }
    to=from; to.moved=true;
    if(m.promotion) to.type=PType::Queen;
    from={PType::None,Color::None,false};
    ep={};
    if(m.piece==PType::Pawn && std::abs(m.to.r-m.from.r)==2)
        ep={(m.from.r+m.to.r)/2, m.from.c};
    turn=opp(turn);
    history.push_back(m);
}

// ─── Undo (Command reverse) ───────────────────────────────────────────────────
void Board::undo(const Move& m){
    history.pop_back();
    auto& from=g[m.from.r][m.from.c];
    auto& to  =g[m.to.r  ][m.to.c  ];
    from=to; from.type=m.piece; from.moved=!history.empty();
    to={PType::None,Color::None,false};
    if(m.cap!=PType::None && !m.enPassant) g[m.capPos.r][m.capPos.c]={m.cap,m.cCol,true};
    if(m.enPassant) g[m.capPos.r][m.capPos.c]={PType::Pawn,m.cCol,true};
    if(m.castle){
        int rTo=m.kSide?7:0, rFrom=m.kSide?5:3;
        g[m.from.r][rTo]=g[m.from.r][rFrom]; g[m.from.r][rTo].moved=false;
        g[m.from.r][rFrom]={PType::None,Color::None,false};
    }
    if(!history.empty()){
        auto& last=history.back();
        if(last.piece==PType::Pawn && std::abs(last.to.r-last.from.r)==2)
            ep={(last.from.r+last.to.r)/2, last.from.c};
        else ep={};
    } else ep={};
    turn=opp(turn);
}

// ─── Legal move filter (Template Method skeleton) ─────────────────────────────
// Fixed algorithm: pseudoMoves → make → check-test → undo → collect legal only
std::vector<Move> Board::legalMoves(Color col){
    std::vector<Move> legal;
    for(auto& m:pseudoMoves(col)){
        make(m);
        if(!inCheck(col)) legal.push_back(m);
        undo(m);
    }
    return legal;
}

// ─── Material evaluation ──────────────────────────────────────────────────────
int Board::evaluate() const {
    int score=0;
    for(int r=0;r<8;r++) for(int c=0;c<8;c++){
        auto& s=g[r][c];
        if(s.type==PType::None) continue;
        int v=pieceVal(s.type);
        score += (s.col==Color::White) ? v : -v;
    }
    return score;
}
