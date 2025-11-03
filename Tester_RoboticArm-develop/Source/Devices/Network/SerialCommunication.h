#ifndef SERIALCOMMUNICATION_H
#define SERIALCOMMUNICATION_H

#include <QObject>
#include <QDebug>
#include <QSerialPort>
#include <QIODevice>

class SerialCommunication : public QSerialPort
{
    Q_OBJECT
public:
    explicit SerialCommunication(QObject *parent = nullptr);

private:

    bool serialOpen = false;

public slots:
    void connect(const QString &name);

    void disconnect();

    void connection(const QString &name);

signals:
    void serialConnected();

    void serialDisconnected();

};

#endif // SERIALCOMMUNICATION_H
