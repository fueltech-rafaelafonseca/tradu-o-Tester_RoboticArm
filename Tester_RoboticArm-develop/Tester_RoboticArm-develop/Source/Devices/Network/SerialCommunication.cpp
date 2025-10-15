#include "SerialCommunication.h"

SerialCommunication::SerialCommunication(QObject *parent)
    : QSerialPort{parent}
{

}

void SerialCommunication::connect(const QString &name)
{
    setPortName(name);
    setBaudRate(230400);
    setDataBits(QSerialPort::Data8);
    setParity(QSerialPort::NoParity);
    setStopBits(QSerialPort::OneStop);
    setFlowControl(QSerialPort::NoFlowControl);
    open(ReadWrite);
    serialOpen = true;
    if (serialOpen == true)
    {
        qDebug() << "Serial conected";
        emit serialConnected();
    }
}

void SerialCommunication::disconnect()
{
    close();
    serialOpen = false;
    if (serialOpen == false)
    {
        qDebug() << "Serial disconected";
        emit serialDisconnected();
    }
}

void SerialCommunication::connection(const QString &name)
{
    if(serialOpen == true)
    {
        disconnect();
    }
    else
    {
        connect(name);
    }
}
