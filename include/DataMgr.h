#pragma once
#include <QString>
#include <QList>
#include <QJsonObject>

// ─── Match Record ─────────────────────────────────────────────────────────────
struct MatchRecord {
    QString opponent, result, playerColor, timeControl, date;
    int moves=0, eloChange=0;
};

// ─── Player Profile ───────────────────────────────────────────────────────────
struct PlayerProfile {
    QString name, joinDate;
    int elo=1000, wins=0, losses=0, draws=0;
    QList<MatchRecord> history;

    int    total()   const { return wins+losses+draws; }
    double winRate() const { return total()>0 ? (wins*100.0/total()) : 0; }

    QString title() const {
        if(elo>=2000) return "Grandmaster";
        if(elo>=1800) return "Master";
        if(elo>=1600) return "Expert";
        if(elo>=1400) return "Knight";
        return "Squire";
    }

    // Fixed +10 / -10 / 0 ELO delta system
    static int calcElo(int myElo, int oppElo, const QString& result){
        Q_UNUSED(myElo) Q_UNUSED(oppElo)
        if(result=="WIN")  return  10;
        if(result=="LOSS") return -10;
        return 0;
    }

    QJsonObject toJson()   const;
    static PlayerProfile fromJson(const QJsonObject& o);
};

// ─── DataMgr — Singleton + Facade Pattern ────────────────────────────────────
// Singleton: one shared instance, no conflicts across UI screens.
// Facade:    hides JSON serialisation, file I/O, ELO calculation, and
//            player-list management behind a minimal public interface.
//            Callers only need: registerPlayer / loginPlayer / saveMatch / loadAll.
class DataMgr {
public:
    // Singleton accessor
    static DataMgr& inst(){ static DataMgr d; return d; }

    PlayerProfile current;
    bool loggedIn = false;

    QString path() const;
    QList<PlayerProfile> loadAll();
    void    saveAll(const QList<PlayerProfile>& players);

    bool registerPlayer(const QString& name);
    bool loginPlayer   (const QString& name);

    // Facade: one call saves result, updates ELO, updates win/loss, persists JSON
    void saveMatch(const QString& result,
                   const QString& opp, int oppElo,
                   int moves,
                   const QString& col,
                   const QString& tc);

private:
    DataMgr() = default;
    DataMgr(const DataMgr&) = delete;
    DataMgr& operator=(const DataMgr&) = delete;
};
