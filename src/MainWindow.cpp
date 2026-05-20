#include "MainWindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QInputDialog>
#include <QScrollArea>
#include <QScrollBar>
#include <QFrame>
#include <QDateTime>
#include <algorithm>

// ─── Constructor ──────────────────────────────────────────────────────────────
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent){
    setWindowTitle("Royal Chess");
    resize(900,650);
    setStyleSheet("QMainWindow,QWidget{background:#1a1208;color:#D4AF37;font-family:Georgia;}");

    stack=new QStackedWidget(this);
    setCentralWidget(stack);

    stack->addWidget(makeRegisterScreen());  // index 0
    stack->addWidget(makeHomeScreen());      // index 1
    stack->addWidget(makeGameScreen());      // index 2
    stack->setCurrentIndex(0);
}

// ─── Register Screen ──────────────────────────────────────────────────────────
QWidget* MainWindow::makeRegisterScreen(){
    auto* w=new QWidget();
    auto* vbox=new QVBoxLayout(w);
    vbox->setAlignment(Qt::AlignCenter);

    auto* sky=new QWidget(); sky->setFixedHeight(100);
    sky->setStyleSheet("background:#0e0b04;");
    vbox->addWidget(sky);

    auto* card=new QWidget(); card->setFixedWidth(400);
    card->setStyleSheet("background:#2a1c0a;border:1px solid #8B6914;border-radius:12px;");
    auto* cl=new QVBoxLayout(card);
    cl->setContentsMargins(32,28,32,28); cl->setSpacing(14);

    auto* crown=new QLabel("♛"); crown->setAlignment(Qt::AlignCenter);
    crown->setStyleSheet("font-size:44px;color:#D4AF37;border:none;");
    auto* title=new QLabel("ROYAL CHESS"); title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:26px;font-weight:bold;color:#D4AF37;letter-spacing:5px;border:none;");
    auto* sub=new QLabel("Enter your name to begin"); sub->setAlignment(Qt::AlignCenter);
    sub->setStyleSheet("font-size:12px;color:#8B6914;border:none;");

    auto* nameInput=new QLineEdit();
    nameInput->setPlaceholderText("Your name...");
    nameInput->setFixedHeight(42);
    nameInput->setStyleSheet(
        "QLineEdit{background:#160f05;color:#D4AF37;border:1px solid #8B6914;"
        "border-radius:6px;padding:0 12px;font-size:14px;font-family:Georgia;}"
        "QLineEdit:focus{border-color:#D4AF37;}");

    auto* enterBtn=new QPushButton("ENTER THE KINGDOM");
    enterBtn->setFixedHeight(46);
    enterBtn->setStyleSheet(
        "QPushButton{background:#8B6914;color:#F5E6C8;border:2px solid #D4AF37;"
        "border-radius:8px;font-size:13px;font-family:Georgia;font-weight:bold;"
        "letter-spacing:2px;} QPushButton:hover{background:#a07c1a;}");

    auto* msg=new QLabel(""); msg->setAlignment(Qt::AlignCenter);
    msg->setStyleSheet("font-size:12px;color:#c66;border:none;"); msg->setFixedHeight(18);

    connect(enterBtn,&QPushButton::clicked,[=](){
        QString name=nameInput->text().trimmed();
        if(name.isEmpty()){ msg->setText("Please enter your name"); return; }
        playerName=name; playerElo=1200;
        if(playerNameLbl) playerNameLbl->setText(name);
        stack->setCurrentIndex(1);
    });
    connect(nameInput,&QLineEdit::returnPressed,enterBtn,&QPushButton::click);

    cl->addWidget(crown); cl->addWidget(title); cl->addWidget(sub);
    cl->addSpacing(8); cl->addWidget(nameInput); cl->addWidget(enterBtn); cl->addWidget(msg);
    vbox->addWidget(card,0,Qt::AlignHCenter); vbox->addStretch();
    return w;
}

// ─── Home Screen ──────────────────────────────────────────────────────────────
QWidget* MainWindow::makeHomeScreen(){
    auto* w=new QWidget();
    auto* vbox=new QVBoxLayout(w);
    vbox->setContentsMargins(0,0,0,0); vbox->setSpacing(0);

    auto* sky=new QWidget(); sky->setFixedHeight(100);
    sky->setStyleSheet("background:#0e0b04;");
    vbox->addWidget(sky);

    auto* scroll=new QScrollArea(); scroll->setWidgetResizable(true);
    scroll->setStyleSheet("border:none;background:#1a1208;");
    auto* content=new QWidget(); content->setStyleSheet("background:#1a1208;");
    auto* cl=new QVBoxLayout(content);
    cl->setAlignment(Qt::AlignHCenter); cl->setSpacing(14); cl->setContentsMargins(24,16,24,24);

    // Header
    auto* crown2=new QLabel("\u265b"); crown2->setAlignment(Qt::AlignCenter);
    crown2->setStyleSheet("font-size:36px;color:#D4AF37;");
    auto* title2=new QLabel("ROYAL CHESS"); title2->setAlignment(Qt::AlignCenter);
    title2->setStyleSheet("font-size:30px;font-weight:bold;color:#D4AF37;letter-spacing:6px;");
    playerNameLbl=new QLabel(playerName); playerNameLbl->setAlignment(Qt::AlignCenter);
    playerNameLbl->setStyleSheet("font-size:14px;color:#D4A96A;");
    cl->addWidget(crown2); cl->addWidget(title2); cl->addWidget(playerNameLbl);

    // Tab bar
    auto* tabBar=new QWidget();
    tabBar->setStyleSheet("background:#1e1407;border:1px solid #8B6914;border-radius:8px;");
    tabBar->setFixedWidth(600);
    auto* tabRow=new QHBoxLayout(tabBar);
    tabRow->setContentsMargins(0,0,0,0); tabRow->setSpacing(0);

    auto* tabPlay   =new QPushButton("PLAY");
    auto* tabProfile=new QPushButton("PROFILE");
    auto* tabRanks  =new QPushButton("RANKS");
    auto* tabHistory=new QPushButton("HISTORY");

    QString tSel ="QPushButton{background:#2a1c0a;color:#D4AF37;border:none;padding:8px 0;"
                  "font-size:10px;font-family:Georgia;letter-spacing:2px;}";
    QString tNorm="QPushButton{background:transparent;color:#8B6914;border:none;padding:8px 0;"
                  "font-size:10px;font-family:Georgia;letter-spacing:2px;}"
                  "QPushButton:hover{color:#D4AF37;}";
    tabPlay->setStyleSheet(tSel); tabProfile->setStyleSheet(tNorm);
    tabRanks->setStyleSheet(tNorm); tabHistory->setStyleSheet(tNorm);
    tabRow->addWidget(tabPlay); tabRow->addWidget(tabProfile);
    tabRow->addWidget(tabRanks); tabRow->addWidget(tabHistory);
    cl->addWidget(tabBar,0,Qt::AlignHCenter);

    homePages=new QStackedWidget(); homePages->setFixedWidth(600);
    homePages->setStyleSheet("background:transparent;border:none;");

    // ── Page 0: Play ──────────────────────────────────────────────────────────
    auto* playPage=new QWidget(); playPage->setStyleSheet("background:transparent;");
    auto* playL=new QVBoxLayout(playPage); playL->setSpacing(12); playL->setContentsMargins(0,8,0,0);
    auto* playCard=new QWidget();
    playCard->setStyleSheet("background:#2a1c0a;border:1px solid #8B6914;border-radius:12px;");
    auto* pcl=new QVBoxLayout(playCard); pcl->setContentsMargins(24,20,24,20); pcl->setSpacing(14);

    auto* ct=new QLabel("CHALLENGE THE REALM"); ct->setAlignment(Qt::AlignCenter);
    ct->setStyleSheet("font-size:12px;color:#D4AF37;letter-spacing:2px;");

    // Color selection
    auto* colorRow=new QHBoxLayout();
    auto* colorLbl=new QLabel("YOUR ALLEGIANCE"); colorLbl->setStyleSheet("font-size:10px;color:#8B6914;");
    auto* whiteBtn=new QPushButton("WHITE"); whiteBtn->setCheckable(true); whiteBtn->setChecked(true);
    auto* blackBtn=new QPushButton("BLACK"); blackBtn->setCheckable(true);
    QString wb="QPushButton{background:#D4A96A;color:#1a1208;border:1px solid #5a3a10;border-radius:5px;"
               "padding:5px 14px;font-size:10px;font-family:Georgia;}QPushButton:checked{border-color:#D4AF37;}";
    QString bb="QPushButton{background:#1a1208;color:#D4A96A;border:1px solid #5a3a10;border-radius:5px;"
               "padding:5px 14px;font-size:10px;font-family:Georgia;}QPushButton:checked{border-color:#D4AF37;}";
    whiteBtn->setStyleSheet(wb); blackBtn->setStyleSheet(bb);
    connect(whiteBtn,&QPushButton::clicked,[=]{ whiteBtn->setChecked(true); blackBtn->setChecked(false); });
    connect(blackBtn,&QPushButton::clicked,[=]{ blackBtn->setChecked(true); whiteBtn->setChecked(false); });
    colorRow->addWidget(colorLbl); colorRow->addStretch();
    colorRow->addWidget(whiteBtn); colorRow->addWidget(blackBtn);

    // Difficulty
    auto* diffRow=new QHBoxLayout();
    auto* diffLbl=new QLabel("ADVERSARY STRENGTH"); diffLbl->setStyleSheet("font-size:10px;color:#8B6914;");
    auto* easyBtn=new QPushButton("SQUIRE"); easyBtn->setCheckable(true);
    auto* medBtn =new QPushButton("KNIGHT"); medBtn->setCheckable(true); medBtn->setChecked(true);
    auto* hardBtn=new QPushButton("KING");   hardBtn->setCheckable(true);
    QString db="QPushButton{background:#1e1407;color:#8B6914;border:1px solid #3a2510;border-radius:5px;"
               "padding:5px 12px;font-size:10px;font-family:Georgia;}"
               "QPushButton:checked{background:#2a1c0a;color:#D4AF37;border-color:#D4AF37;}"
               "QPushButton:hover{border-color:#D4AF37;color:#D4AF37;}";
    easyBtn->setStyleSheet(db); medBtn->setStyleSheet(db); hardBtn->setStyleSheet(db);
    auto chkD=[=](QPushButton* c){
        easyBtn->setChecked(false); medBtn->setChecked(false); hardBtn->setChecked(false);
        c->setChecked(true);
    };
    connect(easyBtn,&QPushButton::clicked,[=]{ chkD(easyBtn); });
    connect(medBtn, &QPushButton::clicked,[=]{ chkD(medBtn);  });
    connect(hardBtn,&QPushButton::clicked,[=]{ chkD(hardBtn); });
    diffRow->addWidget(diffLbl); diffRow->addStretch();
    diffRow->addWidget(easyBtn); diffRow->addWidget(medBtn); diffRow->addWidget(hardBtn);

    auto* playBtn=new QPushButton("ENTER BATTLE"); playBtn->setFixedHeight(50);
    playBtn->setStyleSheet(
        "QPushButton{background:#8B6914;color:#F5E6C8;border:2px solid #D4AF37;"
        "border-radius:8px;font-size:15px;font-family:Georgia;font-weight:bold;"
        "letter-spacing:3px;}QPushButton:hover{background:#a07c1a;}");
    connect(playBtn,&QPushButton::clicked,[=](){
        Color pc=whiteBtn->isChecked()?Color::White:Color::Black;
        int depth=easyBtn->isChecked()?1:hardBtn->isChecked()?4:3;
        currentDifficulty=depth; currentColorInt=(pc==Color::White)?0:1;
        m_networkGame=false;
        startGame(pc,depth);
    });

    // Network section
    auto* netDiv=new QFrame(); netDiv->setFrameShape(QFrame::HLine);
    netDiv->setStyleSheet("color:#3a2510;");
    auto* netTitle=new QLabel("OR PLAY WITH A FRIEND"); netTitle->setAlignment(Qt::AlignCenter);
    netTitle->setStyleSheet("font-size:10px;color:#8B6914;letter-spacing:2px;");

    auto* netRow=new QHBoxLayout(); netRow->setSpacing(10);
    auto* hostBtn=new QPushButton("HOST GAME");
    auto* joinBtn=new QPushButton("JOIN GAME");
    QString netBtnStyle=
        "QPushButton{background:#1e1407;color:#D4AF37;border:1px solid #8B6914;"
        "border-radius:6px;padding:10px;font-size:11px;font-family:Georgia;letter-spacing:1px;}"
        "QPushButton:hover{background:#2a1c0a;border-color:#D4AF37;}";
    hostBtn->setStyleSheet(netBtnStyle); joinBtn->setStyleSheet(netBtnStyle);

    connect(hostBtn,&QPushButton::clicked,[=](){
        if(NetworkManager::inst().startHost()){
            QString ip=NetworkManager::inst().localIP();
            QMessageBox::information(nullptr,"Hosting Game",
                QString("Waiting for opponent...\n\nShare your IP address:\n%1\n\nYou play WHITE").arg(ip));
            NetworkManager::inst().onConnected=[this](){
                m_networkGame=true; currentDifficulty=-1;
                startNetworkGame(Color::White);
            };
        } else {
            QMessageBox::warning(nullptr,"Error","Could not start server. Port 45678 may be in use.");
        }
    });
    connect(joinBtn,&QPushButton::clicked,[=](){
        bool ok;
        QString ip=QInputDialog::getText(nullptr,"Join Game",
            "Enter host's IP address:",QLineEdit::Normal,"",&ok);
        if(!ok||ip.isEmpty()) return;
        NetworkManager::inst().connectToHost(ip);
        NetworkManager::inst().onConnected=[this](){
            m_networkGame=true; currentDifficulty=-1;
            startNetworkGame(Color::Black);
        };
        NetworkManager::inst().onError=[](const QString& err){
            QMessageBox::warning(nullptr,"Connection Failed",err);
        };
    });
    netRow->addWidget(hostBtn); netRow->addWidget(joinBtn);

    pcl->addWidget(ct); pcl->addLayout(colorRow); pcl->addLayout(diffRow);
    pcl->addWidget(playBtn); pcl->addWidget(netDiv); pcl->addWidget(netTitle);
    pcl->addLayout(netRow);
    playL->addWidget(playCard);
    homePages->addWidget(playPage);

    // ── Pages 1-3: Profile / Ranks / History ──────────────────────────────────
    profilePage=new QWidget(); profilePage->setStyleSheet("background:transparent;");
    buildProfilePage();
    homePages->addWidget(profilePage);

    ranksPage=new QWidget(); ranksPage->setStyleSheet("background:transparent;");
    buildRanksPage();
    homePages->addWidget(ranksPage);

    historyPage=new QWidget(); historyPage->setStyleSheet("background:transparent;");
    buildHistoryPage();
    homePages->addWidget(historyPage);

    // Tab switching
    auto switchTab=[=](int idx, QPushButton* active){
        homePages->setCurrentIndex(idx);
        for(auto* b:{tabPlay,tabProfile,tabRanks,tabHistory}) b->setStyleSheet(tNorm);
        active->setStyleSheet(tSel);
        if(idx==1) buildProfilePage();
        if(idx==2) buildRanksPage();
        if(idx==3) buildHistoryPage();
    };
    connect(tabPlay,   &QPushButton::clicked,[=]{ switchTab(0,tabPlay);    });
    connect(tabProfile,&QPushButton::clicked,[=]{ switchTab(1,tabProfile); });
    connect(tabRanks,  &QPushButton::clicked,[=]{ switchTab(2,tabRanks);   });
    connect(tabHistory,&QPushButton::clicked,[=]{ switchTab(3,tabHistory); });

    cl->addWidget(homePages,0,Qt::AlignHCenter);
    cl->addStretch();
    scroll->setWidget(content);
    vbox->addWidget(scroll,1);
    return w;
}

// ─── Profile Page ─────────────────────────────────────────────────────────────
void MainWindow::buildProfilePage(){
    auto* l=profilePage->layout();
    if(l){ while(l->count()){ auto* i=l->takeAt(0); if(i->widget()) delete i->widget(); delete i; } delete l; }

    auto* vl=new QVBoxLayout(profilePage); vl->setSpacing(10); vl->setContentsMargins(0,8,0,0);
    auto& prof=DataMgr::inst().current;
    bool li=DataMgr::inst().loggedIn;
    QString name=li?prof.name:playerName;
    int elo=li?prof.elo:1200;
    int wins=li?prof.wins:0, losses=li?prof.losses:0, draws=li?prof.draws:0;

    // Avatar card
    auto* av=new QWidget();
    av->setStyleSheet("background:#2a1c0a;border:1px solid #8B6914;border-radius:12px;");
    auto* avl=new QVBoxLayout(av); avl->setContentsMargins(20,20,20,20);
    avl->setSpacing(6); avl->setAlignment(Qt::AlignHCenter);
    auto* circle=new QLabel(name.isEmpty()?"?":QString(name[0]).toUpper());
    circle->setFixedSize(68,68); circle->setAlignment(Qt::AlignCenter);
    circle->setStyleSheet(
        "background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #D4AF37,stop:1 #8B6914);"
        "color:#1a1208;border-radius:34px;font-size:28px;font-weight:bold;border:3px solid #D4AF37;");
    auto* nm=new QLabel(name); nm->setAlignment(Qt::AlignCenter);
    nm->setStyleSheet("font-size:18px;color:#D4AF37;font-weight:bold;border:none;");
    auto* jn=new QLabel(li?"JOINED: "+prof.joinDate:"");
    jn->setAlignment(Qt::AlignCenter);
    jn->setStyleSheet("font-size:9px;color:#8B6914;letter-spacing:2px;border:none;");
    avl->addWidget(circle,0,Qt::AlignHCenter); avl->addWidget(nm); avl->addWidget(jn);
    vl->addWidget(av);

    // Stats
    auto* grid=new QWidget(); auto* gl=new QHBoxLayout(grid); gl->setSpacing(10);
    auto mkStat=[](const QString& val,const QString& lbl,const QString& sub,const QString& sc)->QWidget*{
        auto* c=new QWidget();
        c->setStyleSheet("background:#2a1c0a;border:1px solid #3a2510;border-radius:10px;");
        auto* cl=new QVBoxLayout(c); cl->setContentsMargins(12,12,12,12);
        cl->setSpacing(3); cl->setAlignment(Qt::AlignHCenter);
        auto* v=new QLabel(val); v->setAlignment(Qt::AlignCenter);
        v->setStyleSheet("font-size:26px;font-weight:bold;color:#D4AF37;border:none;");
        auto* l=new QLabel(lbl); l->setAlignment(Qt::AlignCenter);
        l->setStyleSheet("font-size:9px;letter-spacing:1px;color:#8B6914;border:none;");
        auto* s=new QLabel(sub); s->setAlignment(Qt::AlignCenter);
        s->setStyleSheet("font-size:10px;color:"+sc+";border:none;");
        cl->addWidget(v); cl->addWidget(l); cl->addWidget(s); return c;
    };
    int total=wins+losses+draws;
    QString wr=total>0?QString::number(wins*100.0/total,'f',1)+"% win rate":"No games yet";
    QString dr=draws>0?QString::number(draws)+" draws":"No draws yet";
    gl->addWidget(mkStat(QString::number(elo),"ELO RATING","","#8B6914"));
    gl->addWidget(mkStat(QString::number(total),"BATTLES FOUGHT","","#8B6914"));
    gl->addWidget(mkStat(QString::number(wins),"VICTORIES",wr,"#4a9"));
    gl->addWidget(mkStat(QString::number(losses),"DEFEATS",dr,"#c66"));
    vl->addWidget(grid);
}

// ─── Ranks Page ───────────────────────────────────────────────────────────────
void MainWindow::buildRanksPage(){
    auto* l=ranksPage->layout();
    if(l){ while(l->count()){ auto* i=l->takeAt(0); if(i->widget()) delete i->widget(); delete i; } delete l; }

    auto* vl=new QVBoxLayout(ranksPage); vl->setSpacing(8); vl->setContentsMargins(0,8,0,0);
    auto players=DataMgr::inst().loadAll();
    std::sort(players.begin(),players.end(),[](const PlayerProfile& a,const PlayerProfile& b){ return a.elo>b.elo; });

    if(players.isEmpty()){
        auto* e=new QLabel("No players yet");
        e->setAlignment(Qt::AlignCenter);
        e->setStyleSheet("color:#8B6914;font-size:14px;");
        vl->addWidget(e);
    }
    int rank=1;
    QString myName=DataMgr::inst().loggedIn?DataMgr::inst().current.name:playerName;
    static const QString medals[]={"①","②","③"};
    static const QString mcolors[]={"#D4AF37","#C0C0C0","#CD7F32"};
    for(auto& p:players){
        bool isMe=p.name.toLower()==myName.toLower();
        auto* row=new QWidget();
        row->setStyleSheet(isMe
            ?"background:#2a1c0a;border:1px solid #D4AF37;border-radius:8px;"
            :"background:#2a1c0a;border:1px solid #3a2510;border-radius:8px;");
        auto* rl=new QHBoxLayout(row); rl->setContentsMargins(14,10,14,10); rl->setSpacing(12);
        auto* rankLbl=new QLabel(rank<=3?medals[rank-1]:QString::number(rank));
        rankLbl->setFixedWidth(28);
        rankLbl->setStyleSheet("font-size:18px;color:"+(rank<=3?mcolors[rank-1]:QString("#5a3a10"))+";border:none;");
        auto* av=new QLabel(QString(p.name[0]).toUpper()); av->setFixedSize(36,36); av->setAlignment(Qt::AlignCenter);
        av->setStyleSheet("background:#8B6914;color:#1a1208;border-radius:18px;font-size:14px;font-weight:bold;border:none;");
        auto* info=new QVBoxLayout(); info->setSpacing(1);
        auto* nm2=new QLabel(p.name+(isMe?" (YOU)":"")); nm2->setStyleSheet("font-size:13px;color:#D4AF37;border:none;");
        auto* tl=new QLabel(p.title()); tl->setStyleSheet("font-size:9px;color:#8B6914;letter-spacing:1px;border:none;");
        info->addWidget(nm2); info->addWidget(tl);
        auto* eloLbl=new QLabel(QString::number(p.elo));
        eloLbl->setStyleSheet("font-size:16px;color:#D4AF37;font-weight:bold;border:none;");
        rl->addWidget(rankLbl); rl->addWidget(av); rl->addLayout(info,1); rl->addWidget(eloLbl);
        vl->addWidget(row); ++rank;
    }
    vl->addStretch();
}

// ─── History Page ─────────────────────────────────────────────────────────────
void MainWindow::buildHistoryPage(){
    auto* l=historyPage->layout();
    if(l){ while(l->count()){ auto* i=l->takeAt(0); if(i->widget()) delete i->widget(); delete i; } delete l; }

    auto* vl=new QVBoxLayout(historyPage); vl->setSpacing(8); vl->setContentsMargins(0,8,0,0);
    auto& hist=DataMgr::inst().current.history;
    if(!DataMgr::inst().loggedIn || hist.isEmpty()){
        auto* e=new QLabel("No battles fought yet. Click PLAY to start your first game!");
        e->setAlignment(Qt::AlignCenter);
        e->setStyleSheet("color:#8B6914;font-size:13px;");
        vl->addWidget(e);
    } else {
        for(auto& m:hist){
            auto* row=new QWidget();
            row->setStyleSheet("background:#2a1c0a;border:1px solid #3a2510;border-radius:8px;");
            auto* rl=new QHBoxLayout(row); rl->setContentsMargins(14,10,14,10); rl->setSpacing(12);
            QString bc=m.result=="WIN"
                ?"background:#1a3a10;color:#5a9;border:1px solid #2a5a1a;"
                :m.result=="LOSS"
                ?"background:#3a1010;color:#c66;border:1px solid #5a1a1a;"
                :"background:#2a2510;color:#aa8;border:1px solid #4a4010;";
            auto* badge=new QLabel(m.result); badge->setFixedSize(52,28); badge->setAlignment(Qt::AlignCenter);
            badge->setStyleSheet("font-size:10px;font-weight:bold;border-radius:4px;"+bc);
            auto* info2=new QVBoxLayout(); info2->setSpacing(2);
            auto* opp=new QLabel(m.opponent); opp->setStyleSheet("font-size:12px;color:#D4AF37;border:none;");
            auto* meta=new QLabel(m.date+" · "+m.playerColor+" · "+m.timeControl);
            meta->setStyleSheet("font-size:9px;color:#8B6914;letter-spacing:1px;border:none;");
            info2->addWidget(opp); info2->addWidget(meta);
            QString ec=m.eloChange>0?"▲ +"+QString::number(m.eloChange)+" pts"
                      :m.eloChange<0?"▼ "+QString::number(m.eloChange)+" pts":"— 0 pts";
            QString ecol=m.eloChange>0?"#4a9":m.eloChange<0?"#c66":"#aa8";
            auto* eloChg=new QLabel(ec); eloChg->setStyleSheet("font-size:10px;color:"+ecol+";border:none;");
            rl->addWidget(badge); rl->addLayout(info2,1); rl->addWidget(eloChg);
            vl->addWidget(row);
        }
    }
    vl->addStretch();
}

void MainWindow::refreshHomeData(){
    buildProfilePage(); buildRanksPage(); buildHistoryPage();
    if(playerNameLbl)
        playerNameLbl->setText(DataMgr::inst().loggedIn
            ?DataMgr::inst().current.name:playerName);
}

// ─── Game Screen ──────────────────────────────────────────────────────────────
QWidget* MainWindow::makeGameScreen(){
    auto* w=new QWidget();
    auto* vbox=new QVBoxLayout(w);
    vbox->setContentsMargins(12,8,12,8); vbox->setSpacing(6);

    // Top bar
    auto* topBar=new QHBoxLayout();
    auto* backBtn=new QPushButton("<- Hall"); backBtn->setFixedSize(80,28);
    backBtn->setStyleSheet(
        "QPushButton{background:#2a1c0a;color:#D4AF37;border:1px solid #8B6914;"
        "border-radius:5px;font-size:11px;} QPushButton:hover{border-color:#D4AF37;}");
    connect(backBtn,&QPushButton::clicked,[this](){
        int moves=(int)board->board.history.size();
        if(board->gameActive && moves>=2){
            QString oppName=currentDifficulty<=1?"Squire Bot":currentDifficulty<=3?"Knight AI":"King AI";
            int oppElo=currentDifficulty<=1?1000:currentDifficulty<=3?1400:1800;
            if(!DataMgr::inst().loggedIn && !playerName.isEmpty()){
                DataMgr::inst().current.name=playerName;
                DataMgr::inst().current.elo=1000;
                DataMgr::inst().current.joinDate=QDateTime::currentDateTime().toString("MMM yyyy").toUpper();
                DataMgr::inst().loggedIn=true;
                auto players=DataMgr::inst().loadAll();
                bool found=false;
                for(auto& p:players) if(p.name.toLower()==playerName.toLower()){ found=true; break; }
                if(!found){ players.append(DataMgr::inst().current); DataMgr::inst().saveAll(players); }
            }
            DataMgr::inst().saveMatch("LOSS",oppName,oppElo,moves,
                board->playerColor==Color::White?"WHITE":"BLACK","10 min");
        }
        board->stopGame();
        stopAllClocks();
        refreshHomeData();
        stack->setCurrentIndex(1);
    });

    statusLbl=new QLabel("White's Turn");
    statusLbl->setAlignment(Qt::AlignCenter);
    statusLbl->setStyleSheet("font-size:13px;color:#D4AF37;letter-spacing:2px;");

    auto* undoBtn=new QPushButton("Undo"); undoBtn->setFixedSize(70,28);
    undoBtn->setStyleSheet(
        "QPushButton{background:#2a1c0a;color:#D4AF37;border:1px solid #8B6914;"
        "border-radius:5px;font-size:11px;} QPushButton:hover{border-color:#D4AF37;}");
    connect(undoBtn,&QPushButton::clicked,[this](){
        if(board->board.history.size()>=2){
            board->board.undo(board->board.history.back());
            board->board.undo(board->board.history.back());
            board->selected={}; board->hints.clear(); board->update();
        }
    });
    topBar->addWidget(backBtn); topBar->addStretch();
    topBar->addWidget(statusLbl); topBar->addStretch(); topBar->addWidget(undoBtn);

    // Clock bar
    auto* clockBar=new QHBoxLayout(); clockBar->setSpacing(12);

    auto* aiClockBox=new QWidget();
    aiClockBox->setStyleSheet("background:#2a1c0a;border:1px solid #3a2510;border-radius:8px;");
    auto* aiClockL=new QHBoxLayout(aiClockBox); aiClockL->setContentsMargins(12,6,12,6);
    auto* aiLbl=new QLabel("AI"); aiLbl->setStyleSheet("font-size:11px;color:#8B6914;letter-spacing:1px;");
    aiClockLbl=new QLabel("10:00");
    aiClockLbl->setStyleSheet(
        "font-size:20px;font-weight:bold;color:#D4AF37;font-family:'Courier New';"
        "background:#0e0b04;border:1px solid #5a3a10;border-radius:6px;padding:4px 10px;");
    aiClockL->addWidget(aiLbl); aiClockL->addStretch(); aiClockL->addWidget(aiClockLbl);

    moveLbl=new QLabel("Move time: 0s"); moveLbl->setAlignment(Qt::AlignCenter);
    moveLbl->setStyleSheet("font-size:11px;color:#8B6914;letter-spacing:1px;");

    auto* playerClockBox=new QWidget();
    playerClockBox->setStyleSheet("background:#2a1c0a;border:1px solid #D4AF37;border-radius:8px;");
    auto* playerClockL=new QHBoxLayout(playerClockBox); playerClockL->setContentsMargins(12,6,12,6);
    auto* playerLbl=new QLabel("YOU"); playerLbl->setStyleSheet("font-size:11px;color:#D4AF37;letter-spacing:1px;");
    playerClockLbl=new QLabel("10:00");
    playerClockLbl->setStyleSheet(
        "font-size:20px;font-weight:bold;color:#D4AF37;font-family:'Courier New';"
        "background:#0e0b04;border:1px solid #5a3a10;border-radius:6px;padding:4px 10px;");
    playerClockL->addWidget(playerLbl); playerClockL->addStretch(); playerClockL->addWidget(playerClockLbl);

    clockBar->addWidget(aiClockBox,1);
    clockBar->addWidget(moveLbl,0,Qt::AlignCenter);
    clockBar->addWidget(playerClockBox,1);

    // Board
    board=new BoardWidget();

    // Status update timer
    auto* timer=new QTimer(this);
    timer->setInterval(100);
    connect(timer,&QTimer::timeout,[this](){
        if(!board->gameActive) return;
        QString who=(board->board.turn==Color::White)?"White":"Black";
        bool myTurn=(board->board.turn==board->playerColor);
        if(myTurn) statusLbl->setText(who+"'s Turn (Your Move)");
        else       statusLbl->setText(who+"'s Turn (AI Thinking...)");
    });
    timer->start();

    // Name labels for multiplayer
    m_topName=new QLabel("AI");   m_topName->setAlignment(Qt::AlignCenter);
    m_topName->setStyleSheet("font-size:11px;color:#8B6914;");
    m_botName=new QLabel("YOU");  m_botName->setAlignment(Qt::AlignCenter);
    m_botName->setStyleSheet("font-size:11px;color:#D4AF37;");

    vbox->addLayout(topBar);
    vbox->addLayout(clockBar);
    vbox->addWidget(board,1);
    return w;
}

// ─── Game start (vs AI) ───────────────────────────────────────────────────────
void MainWindow::startGame(Color pc, int depth){
    stack->setCurrentIndex(2);
    movesPlayed=0;
    stopAllClocks();
    if(playerClockLbl){ playerClockLbl->setText(formatTime(gameTimeSecs)); }
    if(aiClockLbl)    { aiClockLbl->setText(formatTime(gameTimeSecs)); }
    if(moveLbl)       { moveLbl->setText("Move time: 0s"); }

    board->startGame(pc,depth);

    // Wire Observer: BoardWidget → MainWindow → DataMgr
    board->onEvent=[this](const QString& ev){
        movesPlayed=(int)board->board.history.size();
        auto ensureLogin=[this](){
            if(!DataMgr::inst().loggedIn && !playerName.isEmpty()){
                DataMgr::inst().current.name=playerName;
                DataMgr::inst().current.elo=DataMgr::inst().current.elo>0?DataMgr::inst().current.elo:1200;
                DataMgr::inst().current.joinDate=QDateTime::currentDateTime().toString("MMM yyyy").toUpper();
                DataMgr::inst().loggedIn=true;
                auto players=DataMgr::inst().loadAll();
                bool found=false;
                for(auto& p:players) if(p.name.toLower()==playerName.toLower()){ p=DataMgr::inst().current; found=true; break; }
                if(!found) players.append(DataMgr::inst().current);
                DataMgr::inst().saveAll(players);
            }
        };
        if(ev.startsWith("checkmate")){
            QString winner=ev.mid(10);
            bool playerWon=(winner=="White"&&board->playerColor==Color::White)
                          ||(winner=="Black"&&board->playerColor==Color::Black);
            QString result=playerWon?"WIN":"LOSS";
            QString oppName=currentDifficulty<=1?"Squire Bot":currentDifficulty<=3?"Knight AI":"King AI";
            int oppElo=currentDifficulty<=1?1000:currentDifficulty<=3?1400:1800;
            ensureLogin();
            DataMgr::inst().saveMatch(result,oppName,oppElo,movesPlayed,
                board->playerColor==Color::White?"WHITE":"BLACK","10 min");
            playerElo=DataMgr::inst().current.elo;
            refreshHomeData();
            statusLbl->setText("Checkmate! "+winner+" wins!");
            QTimer::singleShot(300,[this,winner]{
                QMessageBox::information(this,"Game Over","Checkmate! "+winner+" wins!");
            });
        } else if(ev=="stalemate"){
            QString oppName=currentDifficulty<=1?"Squire Bot":currentDifficulty<=3?"Knight AI":"King AI";
            int oppElo=currentDifficulty<=1?1000:currentDifficulty<=3?1400:1800;
            ensureLogin();
            DataMgr::inst().saveMatch("DRAW",oppName,oppElo,movesPlayed,
                board->playerColor==Color::White?"WHITE":"BLACK","10 min");
            refreshHomeData();
            statusLbl->setText("Stalemate - Draw!");
            QTimer::singleShot(300,[this]{ QMessageBox::information(this,"Draw","Stalemate!"); });
        } else if(ev=="check"){
            QString who=(board->board.turn==Color::White)?"White":"Black";
            statusLbl->setText(who+" is in check!");
        } else if(ev=="ai_moved"){
            QString who=(board->board.turn==Color::White)?"White":"Black";
            statusLbl->setText(who+"'s Turn (Your Move)");
        }
    };

    QString who=(pc==Color::White)?"White":"Black";
    statusLbl->setText("You play "+who+" - Good luck!");
    startClocks(gameTimeSecs);

    if(clockSwitcher){ clockSwitcher->stop(); clockSwitcher->deleteLater(); clockSwitcher=nullptr; }
    clockSwitcher=new QTimer(this);
    clockSwitcher->setInterval(200);
    int lastMoveCount=0;
    connect(clockSwitcher,&QTimer::timeout,[this,lastMoveCount]() mutable {
        if(!board||!board->gameActive){ clockSwitcher->stop(); return; }
        int cur=(int)board->board.history.size();
        if(cur!=lastMoveCount){ lastMoveCount=cur; switchClocks(); }
    });
    clockSwitcher->start();
}

// ─── Network Game Start ───────────────────────────────────────────────────────
void MainWindow::startNetworkGame(Color myColor){
    stack->setCurrentIndex(2);
    movesPlayed=0;
    stopAllClocks();
    if(playerClockLbl){ playerClockLbl->setText(formatTime(gameTimeSecs)); }
    if(aiClockLbl)    { aiClockLbl->setText(formatTime(gameTimeSecs)); }
    if(moveLbl)       { moveLbl->setText("Move time: 0s"); }

    board->startGame(myColor,-1);  // -1 = no AI

    if(m_topName) m_topName->setText("Opponent");
    if(m_botName && DataMgr::inst().loggedIn)
        m_botName->setText(DataMgr::inst().current.name);

    NetworkManager::inst().onMoveReceived=[this](int fr,int fc,int tr,int tc){
        Pos from{fr,fc}, to{tr,tc};
        auto moves=board->board.legalMoves(opp(board->playerColor));
        for(auto& m:moves){
            if(m.from==from && m.to==to){
                board->board.make(m);
                board->selected={}; board->hints.clear();
                board->cachedLegalMoves.clear();
                board->update();
                switchClocks();
                break;
            }
        }
    };
    board->onNetworkMove=[](int fr,int fc,int tr,int tc){
        NetworkManager::inst().sendMove(fr,fc,tr,tc);
    };
    board->onEvent=[this](const QString& ev){
        if(ev.startsWith("checkmate")){
            stopAllClocks();
            QString winner=ev.mid(10);
            QMessageBox::information(nullptr,"Game Over","Checkmate! "+winner+" wins!");
            NetworkManager::inst().disconnect();
        } else if(ev=="stalemate"){
            stopAllClocks();
            QMessageBox::information(nullptr,"Draw","Stalemate!");
            NetworkManager::inst().disconnect();
        } else if(ev=="check"){
            if(statusLbl) statusLbl->setText("Check!");
        }
    };

    statusLbl->setText(myColor==Color::White
        ?"You are WHITE - Your turn"
        :"You are BLACK - Wait for opponent");
    startClocks(gameTimeSecs);
}

// ─── Clock helpers ────────────────────────────────────────────────────────────
QString MainWindow::formatTime(int secs){
    int m=secs/60, s=secs%60;
    return QString("%1:%2").arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
}

void MainWindow::startClocks(int secs){
    playerSecs=secs; aiSecs=secs; moveTimings.clear(); moveStartSecs=0;

    if(!playerClockTimer){
        playerClockTimer=new QTimer(this);
        playerClockTimer->setInterval(1000);
        connect(playerClockTimer,&QTimer::timeout,[this](){
            if(playerSecs<=0){ playerClockTimer->stop(); return; }
            --playerSecs;
            if(playerClockLbl) playerClockLbl->setText(formatTime(playerSecs));
            if(playerClockLbl) playerClockLbl->setStyleSheet(playerSecs<=30
                ?"font-size:20px;font-weight:bold;color:#ff4444;font-family:'Courier New';"
                 "background:#2a0808;border:1px solid #8B2020;border-radius:6px;padding:4px 10px;"
                :"font-size:20px;font-weight:bold;color:#D4AF37;font-family:'Courier New';"
                 "background:#0e0b04;border:1px solid #5a3a10;border-radius:6px;padding:4px 10px;");
        });
    }
    if(!aiClockTimer){
        aiClockTimer=new QTimer(this);
        aiClockTimer->setInterval(1000);
        connect(aiClockTimer,&QTimer::timeout,[this](){
            if(aiSecs<=0){ aiClockTimer->stop(); return; }
            --aiSecs;
            if(aiClockLbl) aiClockLbl->setText(formatTime(aiSecs));
            if(aiClockLbl) aiClockLbl->setStyleSheet(aiSecs<=30
                ?"font-size:20px;font-weight:bold;color:#ff4444;font-family:'Courier New';"
                 "background:#2a0808;border:1px solid #8B2020;border-radius:6px;padding:4px 10px;"
                :"font-size:20px;font-weight:bold;color:#D4AF37;font-family:'Courier New';"
                 "background:#0e0b04;border:1px solid #5a3a10;border-radius:6px;padding:4px 10px;");
        });
    }
    if(!moveTimer){
        moveTimer=new QTimer(this);
        moveTimer->setInterval(1000);
        connect(moveTimer,&QTimer::timeout,[this](){
            ++moveStartSecs;
            if(moveLbl) moveLbl->setText(QString("Move time: %1s").arg(moveStartSecs));
        });
    }

    if(board->playerColor==Color::White) playerClockTimer->start();
    else aiClockTimer->start();
    moveTimer->start();
}

void MainWindow::stopAllClocks(){
    if(playerClockTimer) playerClockTimer->stop();
    if(aiClockTimer)     aiClockTimer->stop();
    if(moveTimer)        moveTimer->stop();
    if(clockSwitcher)    clockSwitcher->stop();
}

void MainWindow::switchClocks(){
    moveTimings.append(moveStartSecs);
    moveStartSecs=0;
    if(moveLbl) moveLbl->setText("Move time: 0s");
    if(board->board.turn==board->playerColor){
        if(aiClockTimer)     aiClockTimer->stop();
        if(playerClockTimer) playerClockTimer->start();
    } else {
        if(playerClockTimer) playerClockTimer->stop();
        if(aiClockTimer)     aiClockTimer->start();
    }
    if(moveTimer){ moveTimer->stop(); moveTimer->start(); }
}
