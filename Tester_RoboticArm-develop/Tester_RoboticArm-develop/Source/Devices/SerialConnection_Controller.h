#ifndef SERIALCONNECTION_CONTROLLER_H
#define SERIALCONNECTION_CONTROLLER_H

#include "Network/SerialCommunication.h"
#include "Network/SerialCommunicationFT.h"
#include <QObject>
#include <QTimer>
#include <QDebug>

class SerialConnection_Controller : public QObject
{
    Q_OBJECT
public:
    explicit SerialConnection_Controller(QObject *parent = nullptr);
    void SetSerialCommuncation(SerialCommunication *serialCommunication);
    void SetSerialCommuncationFT(SerialCommunicationFT *serialCommunicationFT);
    void serialConnectionExists();
    void serialFTConnectionExists();

signals:

    void serialDisconnected();
    void serialFTDisconnected();

private:
    void run(void);
    QTimer m_worker;

    SerialCommunication* m_serialCommunication;
    SerialCommunicationFT* m_serialCommunicationFT;

    bool m_serialConnected;
    bool m_serialFTConnected;

    bool m_serialFirstConnection;
    bool m_serialFTFirstConnection;

public slots:
    void serialPortError(QSerialPort::SerialPortError);
    void serialPortFTError(QSerialPort::SerialPortError);
};

#endif // SERIALCONNECTION_CONTROLLER_H
