#include "SerialConnection_Controller.h"

SerialConnection_Controller::SerialConnection_Controller(QObject *parent)
    :
    QObject{parent},
    m_worker(),
    m_serialCommunication(nullptr),
    m_serialCommunicationFT(nullptr)
{
    connect(&m_worker, &QTimer::timeout, this, &SerialConnection_Controller::run);
    m_worker.start(1500);
    m_serialConnected = false;
    m_serialFTConnected = false;
    m_serialFirstConnection = false;
    m_serialFTFirstConnection = false;
}

void SerialConnection_Controller::SetSerialCommuncation(SerialCommunication *serialCommunication)
{
    m_serialCommunication = serialCommunication;
}

void SerialConnection_Controller::SetSerialCommuncationFT(SerialCommunicationFT *serialCommunicationFT)
{
    m_serialCommunicationFT = serialCommunicationFT;
}

void SerialConnection_Controller::run()
{
    if(m_serialFirstConnection)
    {
        if(m_serialCommunication->isOpen())
        {
            connect(m_serialCommunication, SIGNAL(error(QSerialPort::SerialPortError)), this, SLOT(serialPortError(QSerialPort::SerialPortError)));

            m_serialConnected = true;
            // m_serialFirstConnection = false;
        }
        // else
        // {
        //     m_serialConnected = false;
        //     qDebug() << "Braco Robotico Desconectado";
        //     emit serialDisconnected();
        // }
    }

    // if(m_serialFTFirstConnection)
    // {
    //     if(m_serialCommunicationFT->isOpen())
    //     {
    //         connect(m_serialCommunicationFT, SIGNAL(error(QSerialPort::SerialPortError)), this, SLOT(serialPortFTError(QSerialPort::SerialPortError)));

    //         m_serialFTConnected = true;
    //         // m_serialFTFirstConnection = false;
    //     }
    //     // else
    //     // {
    //     //     m_serialFTConnected = false;
    //     //     qDebug() << "FT700 Desconectada";
    //     //     emit serialFTDisconnected();
    //     // }
    // }

}

void SerialConnection_Controller::serialPortError(QSerialPort::SerialPortError)
{
    qDebug() << "Erro na porta serial do braco robotico:" << m_serialCommunication->errorString();
    m_serialConnected = false;
    m_serialFirstConnection = false;
    emit serialDisconnected();
}

void SerialConnection_Controller::serialPortFTError(QSerialPort::SerialPortError)
{
    qDebug() << "Erro na porta serial da FT700" << m_serialCommunicationFT->errorString();
    m_serialFTConnected = false;
    m_serialFTFirstConnection = false;
    emit serialFTDisconnected();
}

void SerialConnection_Controller::serialConnectionExists()
{
    m_serialFirstConnection = true;
}

void SerialConnection_Controller::serialFTConnectionExists()
{
    m_serialFTFirstConnection = true;
}
