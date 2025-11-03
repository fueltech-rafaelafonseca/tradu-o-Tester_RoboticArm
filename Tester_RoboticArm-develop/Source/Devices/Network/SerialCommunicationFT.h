#ifndef SERIALCOMMUNICATIONFT_H
#define SERIALCOMMUNICATIONFT_H

#include <QObject>
#include <QDebug>
#include <QSerialPort>
#include <QIODevice>

class SerialCommunicationFT : public QSerialPort
{
    Q_OBJECT
public:
    explicit SerialCommunicationFT(QObject *parent = nullptr);

    bool serialConectionExists() const;

    bool serialFTOpen = false;
private:

public slots:
    void connectFT(const QString &name);

    void disconnectFT();

    void connectionFT(const QString &name);

signals:
    void serialConnectedFT();

    void serialDisconnectedFT();
};

#endif // SERIALCOMMUNICATIONFT_H
