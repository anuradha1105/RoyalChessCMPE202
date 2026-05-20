#include "DataMgr.h"
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDateTime>

// ─── PlayerProfile serialisation ─────────────────────────────────────────────
QJsonObject PlayerProfile::toJson() const {
    QJsonObject o;
    o["name"]=name; o["elo"]=elo; o["wins"]=wins;
    o["losses"]=losses; o["draws"]=draws; o["joinDate"]=joinDate;
    QJsonArray arr;
    for(auto& m:history){
        QJsonObject mo;
        mo["opponent"]=m.opponent; mo["result"]=m.result;
        mo["playerColor"]=m.playerColor; mo["timeControl"]=m.timeControl;
        mo["date"]=m.date; mo["moves"]=m.moves; mo["eloChange"]=m.eloChange;
        arr.append(mo);
    }
    o["history"]=arr;
    return o;
}

PlayerProfile PlayerProfile::fromJson(const QJsonObject& o){
    PlayerProfile p;
    p.name=o["name"].toString(); p.elo=o["elo"].toInt(1000);
    p.wins=o["wins"].toInt(); p.losses=o["losses"].toInt();
    p.draws=o["draws"].toInt(); p.joinDate=o["joinDate"].toString();
    for(auto v:o["history"].toArray()){
        auto mo=v.toObject(); MatchRecord m;
        m.opponent=mo["opponent"].toString(); m.result=mo["result"].toString();
        m.playerColor=mo["playerColor"].toString(); m.timeControl=mo["timeControl"].toString();
        m.date=mo["date"].toString(); m.moves=mo["moves"].toInt(); m.eloChange=mo["eloChange"].toInt();
        p.history.append(m);
    }
    return p;
}

// ─── DataMgr ─────────────────────────────────────────────────────────────────
QString DataMgr::path() const {
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)
           + "/RoyalChess/players.json";
}

QList<PlayerProfile> DataMgr::loadAll(){
    QFile f(path());
    if(!f.exists()||!f.open(QIODevice::ReadOnly)) return {};
    auto arr=QJsonDocument::fromJson(f.readAll()).array(); f.close();
    QList<PlayerProfile> list;
    for(auto v:arr) list.append(PlayerProfile::fromJson(v.toObject()));
    return list;
}

void DataMgr::saveAll(const QList<PlayerProfile>& players){
    QDir().mkpath(QFileInfo(path()).absolutePath());
    QJsonArray arr;
    for(auto& p:players) arr.append(p.toJson());
    QFile f(path());
    if(f.open(QIODevice::WriteOnly)){ f.write(QJsonDocument(arr).toJson()); f.close(); }
}

bool DataMgr::registerPlayer(const QString& name){
    if(name.trimmed().isEmpty()) return false;
    auto players=loadAll();
    for(auto& p:players) if(p.name.toLower()==name.toLower()) return false;
    PlayerProfile np;
    np.name=name.trimmed(); np.elo=1000;
    np.joinDate=QDateTime::currentDateTime().toString("MMM yyyy").toUpper();
    players.append(np); saveAll(players);
    current=np; loggedIn=true;
    return true;
}

bool DataMgr::loginPlayer(const QString& name){
    auto players=loadAll();
    for(auto& p:players){
        if(p.name.toLower()==name.trimmed().toLower()){
            current=p; loggedIn=true; return true;
        }
    }
    return false;
}

// Facade: all ELO/win/loss/persist logic hidden here
void DataMgr::saveMatch(const QString& result,
                         const QString& opp, int oppElo,
                         int moves,
                         const QString& col,
                         const QString& tc)
{
    if(!loggedIn){
        if(current.name.isEmpty()) return;
        current.elo=1000; current.wins=0; current.losses=0; current.draws=0;
        current.joinDate=QDateTime::currentDateTime().toString("MMM yyyy").toUpper();
        loggedIn=true;
        auto players=loadAll();
        players.append(current);
        saveAll(players);
    }
    int ec=PlayerProfile::calcElo(current.elo, oppElo, result);
    current.elo=qMax(0, current.elo+ec);
    if(result=="WIN")       ++current.wins;
    else if(result=="LOSS") ++current.losses;
    else                    ++current.draws;
    MatchRecord m;
    m.opponent=opp; m.result=result; m.playerColor=col;
    m.timeControl=tc; m.moves=moves; m.eloChange=ec;
    m.date=QDateTime::currentDateTime().toString("MMM dd yyyy").toUpper();
    current.history.prepend(m);
    auto players=loadAll();
    for(auto& p:players){
        if(p.name.toLower()==current.name.toLower()){ p=current; break; }
    }
    saveAll(players);
}
