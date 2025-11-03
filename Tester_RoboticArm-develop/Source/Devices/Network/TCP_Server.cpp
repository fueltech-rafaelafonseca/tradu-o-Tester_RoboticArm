#include "TCP_Server.h"
#include <QtNetwork>

TCP_Server::TCP_Server(quint16 port, QObject *parent)
    : QTcpServer(parent)
{
    if (listen(QHostAddress::Any, port))
    {
        foreach (const QNetworkInterface &netInterface, QNetworkInterface::allInterfaces())
        {
            QNetworkInterface::InterfaceFlags flags = netInterface.flags();
            if( (bool)(flags & QNetworkInterface::IsRunning) && !(bool)(flags & QNetworkInterface::IsLoopBack))
            {
                foreach (const QNetworkAddressEntry &address, netInterface.addressEntries())
                {
                    if(address.ip().protocol() == QAbstractSocket::IPv4Protocol)
                    {
                        qDebug()  << "<TCP_Server> " << "start listening " << address.ip().toString() <<  " on port" << port;
                        // qDebug() << QSslSocket::supportsSsl() << QSslSocket::sslLibraryBuildVersionString() << QSslSocket::sslLibraryVersionString();
                    }
                }
            }
        }
    }
    else
    {
        qDebug() << "<TCP_Server> Server start fail";
    }
}

void TCP_Server::incomingConnection(qintptr socketDescriptor)
{
    emit newConnection(socketDescriptor);
}

//TCP_Server::TCP_Server(quint16 port, QObject *parent) :
//    QObject(parent),
//    m_server(this)
//{
//    connect(&m_server, &QTcpServer::newConnection, this, &TCP_Server::newConnection);
//    if (m_server.listen(QHostAddress::Any, port))
//    {
//        foreach (const QNetworkInterface &netInterface, QNetworkInterface::allInterfaces())
//        {
//            QNetworkInterface::InterfaceFlags flags = netInterface.flags();
//            if( (bool)(flags & QNetworkInterface::IsRunning) && !(bool)(flags & QNetworkInterface::IsLoopBack))
//            {
//                foreach (const QNetworkAddressEntry &address, netInterface.addressEntries())
//                {
//                    if(address.ip().protocol() == QAbstractSocket::IPv4Protocol)
//                    {
//                        qDebug()  << "<TCP_Server> " << "start listening " << address.ip().toString() <<  " on port" << port;
//                    }
//                }
//            }
//        }
//    }
//    else
//    {
//        qDebug() << "<TCP_Server> Server start fail";
//    }
//}

//quint16 TCP_Server::port()
//{
//    return m_server.serverPort();
//}

//void TCP_Server::newConnection()
//{
//    while (m_server.hasPendingConnections())
//    {
//        QTcpSocket *socket = m_server.nextPendingConnection();
//        connect(socket, &QTcpSocket::readyRead,    this, &TCP_Server::readyRead);
//        connect(socket, &QTcpSocket::disconnected, this, &TCP_Server::disconnected);
//        QByteArray *buffer = new QByteArray();
//        qint32 *s = new qint32(0);
//        buffers.insert(socket, buffer);
//        sizes.insert(socket, s);
//        emit onNewConnection(socket);
//    }
//}

//void TCP_Server::disconnected()
//{
//    QTcpSocket *socket = static_cast<QTcpSocket*>(sender());
//    QByteArray *buffer = buffers.value(socket);
//    qint32 *s = sizes.value(socket);
//    emit onDisconnection(socket);
//    socket->deleteLater();
//    delete buffer;
//    delete s;
//}

//void TCP_Server::readyRead()
//{
//    QTcpSocket *socket = static_cast<QTcpSocket*>(sender());
//    QByteArray *buffer = buffers.value(socket);
//    qint32 *s = sizes.value(socket);
//    qint32 size = *s;
//    while (socket->bytesAvailable() > 0)
//    {
//        buffer->append(socket->readAll());
//        while ((size == 0 && buffer->size() >= 4) || (size > 0 && buffer->size() >= size)) //While can process data, process it
//        {
//            if (size == 0 && buffer->size() >= 4) //if size of data has received completely, then store it on our global variable
//            {
//                size = ArrayToInt(buffer->mid(0, 4));
//                *s = size;
//                buffer->remove(0, 4);
//            }
//            if (size > 0 && buffer->size() >= size) // If data has received completely, then emit our SIGNAL with the data
//            {
//                QByteArray data = buffer->mid(0, size);
//                buffer->remove(0, size);
//                size = 0;
//                *s = size;
//                emit onDataReceived(socket, data);
//            }
//        }
//    }
//}

//qint32 TCP_Server::ArrayToInt(QByteArray source)
//{
//    qint32 temp;
//    QDataStream data(&source, QIODevice::ReadWrite);
//    data >> temp;
//    return temp;
//}
