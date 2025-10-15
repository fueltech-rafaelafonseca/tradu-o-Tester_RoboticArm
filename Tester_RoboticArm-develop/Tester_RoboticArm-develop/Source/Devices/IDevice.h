#ifndef IDEVICE_H
#define IDEVICE_H

#include <QObject>
#include <QIODevice>
#include "IProtocol.h"

class IDevice
{
public:
    enum Devices
    {
        ECU_Control,                   // MPC5777
        ECU_Aux,                       // imxRT
        ECU_Interface,                 // imx8
        Desktop_App,                   // PC
        Mobile_App,                    // Smartphone

        Interface_Control = 0x05,      //Placa_A
        Source_Control = 0x06,         //Placa_B
        Output_Control = 0x07,         //Placa_C
        Input_Control = 0x08,          //Placa_D
        Communication_Control = 0x09,  //Placa_E

        Unknown
    };

    virtual ~IDevice(){}

    virtual void Timming_Proc(void) = 0;
    virtual IProtocol* Protocol(void) = 0;
};

Q_DECLARE_INTERFACE(IDevice, "FTInterfaces");

#endif // IDEVICE_H
