#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <QTcpServer>

class Connection_Instance;

class TCP_Server : public QTcpServer
{
    Q_OBJECT

public:
    TCP_Server(quint16 port, QObject *parent = nullptr);

signals:
    void newConnection(qintptr socketDescriptor);

protected:
    void incomingConnection(qintptr socketDescriptor) override;
};



//#include <QObject>
//#include <QtGlobal>
//#include <QtCore>
//#include <QtNetwork>

//class TCP_Server : public QObject
//{
//    Q_OBJECT
//public:
//    explicit TCP_Server(quint16 port = 1024, QObject *parent = nullptr);
//    quint16 port();

//signals:
//    void onDataReceived(QTcpSocket* socket, QByteArray data);
//    void onNewConnection(QTcpSocket* socket);
//    void onDisconnection(QTcpSocket* socket);

//private:
//    void newConnection();
//    void disconnected();
//    void readyRead();

//    QTcpServer m_server;
//    QHash<QTcpSocket*, QByteArray*> buffers;    //We need a buffer to store data until block has completely received
//    QHash<QTcpSocket*, qint32*> sizes;          //We need to store the size to verify if a block has received completely

//    static inline qint32 ArrayToInt(QByteArray source);
//};

#endif // TCP_SERVER_H
