#pragma once
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QNetworkInterface>
#include <functional>

// ─── NetworkManager — Singleton Pattern ──────────────────────────────────────
// Single instance manages the TCP peer-to-peer connection.
// One player acts as HOST (QTcpServer on port 45678),
// the other as CLIENT (QTcpSocket connecting to host's IP).
// Moves are transmitted as plain-text lines: "MOVE fr fc tr tc\n"
class NetworkManager : public QObject {
    Q_OBJECT
public:
    // Singleton accessor
    static NetworkManager& inst(){ static NetworkManager n; return n; }

    bool    isConnected() const;
    bool    isHost()      const { return m_isHost; }
    QString localIP()     const;

    bool startHost();                       // Host: listen on port 45678
    void connectToHost(const QString& ip);  // Client: dial host
    void sendMove(int fromR, int fromC, int toR, int toC);
    void disconnect();

    // Observer-style callbacks (set by MainWindow)
    std::function<void()>               onConnected;
    std::function<void(const QString&)> onError;
    std::function<void(int,int,int,int)> onMoveReceived;

private:
    NetworkManager() = default;
    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;

    void setupSocket();
    void processLine(const QString& line);

    QTcpServer* m_server = nullptr;
    QTcpSocket* m_socket = nullptr;
    bool        m_isHost = false;
    QString     m_buffer;
};
