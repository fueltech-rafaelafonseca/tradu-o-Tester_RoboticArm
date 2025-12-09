#include "SerialCommunicationFT.h"

SerialCommunicationFT::SerialCommunicationFT(QObject *parent)
    : QSerialPort{parent}
{

}

bool SerialCommunicationFT::serialConectionExists() const
{
    return serialFTOpen;
}

void SerialCommunicationFT::connectFT(const QString &name)
{
    setPortName(name);
    setBaudRate(1500000);
    setDataBits(QSerialPort::Data8);
    setParity(QSerialPort::NoParity);
    setStopBits(QSerialPort::OneStop);
    setFlowControl(QSerialPort::NoFlowControl);
    open(ReadWrite);
    serialFTOpen = true;
    // if (serialFTOpen == true)
    // {
    //     qDebug() << "Serial conectedFT";
    //     emit serialConnectedFT();
    // }
}

void SerialCommunicationFT::disconnectFT()
{
    close();
    serialFTOpen = false;
    if (serialFTOpen == false)
    {
        qDebug() << "Serial disconectedFT";
        emit serialDisconnectedFT();
    }
}

void SerialCommunicationFT::connectionFT(const QString &name)
{
    if(serialFTOpen == true)
    {
        disconnectFT();
    }
    else
    {
        connectFT(name);
    }
}
