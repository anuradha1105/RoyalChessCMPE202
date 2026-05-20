#pragma once
#include "BoardWidget.h"
#include "DataMgr.h"
#include "NetworkManager.h"
#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QTimer>

// ─── MainWindow — Controller in MVC ──────────────────────────────────────────
// Orchestrates all screens (register → home → game).
// Wires BoardWidget (View) events to DataMgr (Singleton/Facade) and
// NetworkManager (Singleton) without either knowing about the other.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent=nullptr);

private:
    // ── Screen builders ───────────────────────────────────────────────────────
    QWidget* makeRegisterScreen();
    QWidget* makeHomeScreen();
    QWidget* makeGameScreen();

    // ── Home tab builders (called on each tab switch to refresh data) ─────────
    void buildProfilePage();
    void buildRanksPage();
    void buildHistoryPage();
    void refreshHomeData();

    // ── Game lifecycle ────────────────────────────────────────────────────────
    void startGame       (Color pc, int depth);
    void startNetworkGame(Color myColor);

    // ── Clock helpers ─────────────────────────────────────────────────────────
    void    startClocks  (int secs);
    void    stopAllClocks();
    void    switchClocks ();
    QString formatTime   (int secs);

    // ── Widgets ───────────────────────────────────────────────────────────────
    QStackedWidget* stack       = nullptr;
    BoardWidget*    board       = nullptr;
    QLabel*         statusLbl   = nullptr;
    QLabel*         playerNameLbl = nullptr;
    QStackedWidget* homePages   = nullptr;
    QWidget*        profilePage = nullptr;
    QWidget*        ranksPage   = nullptr;
    QWidget*        historyPage = nullptr;

    // Player state
    QString playerName     = "Player";
    int     playerElo      = 1000;
    int     currentDifficulty = 3;
    int     currentColorInt   = 0;
    int     movesPlayed       = 0;
    bool    m_networkGame     = false;

    // Clock widgets & timers
    QLabel* playerClockLbl = nullptr;
    QLabel* aiClockLbl     = nullptr;
    QLabel* moveLbl        = nullptr;
    QLabel* m_topName      = nullptr;
    QLabel* m_botName      = nullptr;

    int    gameTimeSecs  = 600;
    int    playerSecs    = 600;
    int    aiSecs        = 600;
    int    moveStartSecs = 0;

    QTimer* playerClockTimer = nullptr;
    QTimer* aiClockTimer     = nullptr;
    QTimer* moveTimer        = nullptr;
    QTimer* clockSwitcher    = nullptr;

    QList<int> moveTimings;
};
