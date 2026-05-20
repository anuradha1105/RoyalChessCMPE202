#include "NetworkManager.h"

bool NetworkManager::isConnected() const {
    return m_socket && m_socket->state()==QAbstractSocket::ConnectedState;
}

QString NetworkManager::localIP() const {
    for(auto& addr : QNetworkInterface::allAddresses())
        if(addr.protocol()==QAbstractSocket::IPv4Protocol && !addr.isLoopback())
            return addr.toString();
    return "127.0.0.1";
}

bool NetworkManager::startHost(){
    if(!m_server){ m_server=new QTcpServer(this); }
    if(!m_server->listen(QHostAddress::Any, 45678)) return false;
    m_isHost=true;
    connect(m_server,&QTcpServer::newConnection,[this](){
        m_socket=m_server->nextPendingConnection();
        m_server->close();
        setupSocket();
        if(onConnected) onConnected();
    });
    return true;
}

void NetworkManager::connectToHost(const QString& ip){
    if(!m_socket) m_socket=new QTcpSocket(this);
    m_isHost=false;
    connect(m_socket,&QTcpSocket::connected,[this](){
        setupSocket();
        if(onConnected) onConnected();
    });
    connect(m_socket,&QTcpSocket::errorOccurred,[this](QAbstractSocket::SocketError){
        if(onError) onError(m_socket->errorString());
    });
    m_socket->connectToHost(ip, 45678);
}

void NetworkManager::sendMove(int fromR, int fromC, int toR, int toC){
    if(!isConnected()) return;
    QString msg=QString("MOVE %1 %2 %3 %4\n").arg(fromR).arg(fromC).arg(toR).arg(toC);
    m_socket->write(msg.toUtf8());
}

void NetworkManager::disconnect(){
    if(m_socket) m_socket->disconnectFromHost();
    if(m_server) m_server->close();
    m_socket=nullptr;
}

void NetworkManager::setupSocket(){
    connect(m_socket,&QTcpSocket::readyRead,[this](){
        m_buffer+=QString::fromUtf8(m_socket->readAll());
        while(m_buffer.contains('\n')){
            int idx=m_buffer.indexOf('\n');
            QString line=m_buffer.left(idx).trimmed();
            m_buffer=m_buffer.mid(idx+1);
            processLine(line);
        }
    });
    connect(m_socket,&QTcpSocket::disconnected,[this](){
        if(onError) onError("Opponent disconnected.");
    });
}

void NetworkManager::processLine(const QString& line){
    if(line.startsWith("MOVE")){
        auto parts=line.split(' ');
        if(parts.size()==5 && onMoveReceived)
            onMoveReceived(parts[1].toInt(),parts[2].toInt(),
                           parts[3].toInt(),parts[4].toInt());
    }
}
