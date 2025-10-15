#ifndef IPROTOCOL_H
#define IPROTOCOL_H

#include <QObject>
#include <QAbstractSocket>

class IProtocol
{
public:
    virtual ~IProtocol(){}

    virtual void Timming_Proc(void) = 0;
    virtual QAbstractSocket* Comm_Socket(void) = 0;
    virtual QIODevice* Comm_Port(void) = 0;
};

Q_DECLARE_INTERFACE(IProtocol, "FTInterfaces");

#endif // IPROTOCOL_H
