#include "WiFi_Item_ViewModel.h"

WiFi_Item_ViewModel::WiFi_Item_ViewModel(QObject *parent) :
    QObject(parent),
    Bars{0},
    Connected{false},
    markedForDeletion{false}
{

}

WiFi_Item_ViewModel::WiFi_Item_ViewModel(const WiFi_Item_ViewModel &other) :
    QObject(other.parent()),
    Bars{0},
    Connected{false},
    markedForDeletion{false}
{
    Equal(other);
}

WiFi_Item_ViewModel &WiFi_Item_ViewModel::operator=(const WiFi_Item_ViewModel &other)
{
    if (this != &other)
    {
        Equal(other);
    }
    return *this;
}

bool WiFi_Item_ViewModel::operator==(const WiFi_Item_ViewModel& other) const
{
    return IsEqual(other);
}

void WiFi_Item_ViewModel::Equal(const WiFi_Item_ViewModel &other)
{
    this->SSI = other.SSI;
    this->BSSI = other.BSSI;
    this->Rate = other.Rate;
    this->Signal = other.Signal;
    this->Security = other.Security;
    this->Bars = other.Bars;
    this->Connected = other.Connected;
    this->markedForDeletion = other.markedForDeletion;
}

bool WiFi_Item_ViewModel::IsEqual(const WiFi_Item_ViewModel& other) const
{
    if (this->SSI == other.SSI)
    {
        return true;
    }
    return false;
}

QString WiFi_Item_ViewModel::toExpandedDesc()
{
    QString _result(this->SSI);
    _result.append(" ");
    _result.append(QString::number(this->Bars));
    return _result;
}


const QString &WiFi_Item_ViewModel::SSIGet() const
{
    return SSI;
}

void WiFi_Item_ViewModel::SSISet(const QString &newSSI)
{
    if (SSI == newSSI)
        return;
    SSI = newSSI;
    emit SSIChanged();
}

const QString &WiFi_Item_ViewModel::BSSIGet() const
{
    return BSSI;
}

void WiFi_Item_ViewModel::BSSISet(const QString &newBSSI)
{
    if (BSSI == newBSSI)
        return;
    BSSI = newBSSI;
    emit BSSIChanged();
}

const QString &WiFi_Item_ViewModel::RateGet() const
{
    return Rate;
}

void WiFi_Item_ViewModel::RateSet(const QString &newRate)
{
    if (Rate == newRate)
        return;
    Rate = newRate;
    emit RateChanged();
}

const QString &WiFi_Item_ViewModel::SignalGet() const
{
    return Signal;
}

void WiFi_Item_ViewModel::SignalSet(const QString &newSignal)
{
    if (Signal == newSignal)
        return;
    Signal = newSignal;
    emit SignalChanged();
}

const QString &WiFi_Item_ViewModel::SecurityGet() const
{
    return Security;
}

void WiFi_Item_ViewModel::SecuritySet(const QString &newSecurity)
{
    if (Security == newSecurity)
        return;
    Security = newSecurity;
    emit SecurityChanged();
}

int WiFi_Item_ViewModel::BarsGet() const
{
    return Bars;
}

void WiFi_Item_ViewModel::BarsSet(int newBars)
{
    if (Bars == newBars)
        return;
    Bars = newBars;
    emit BarsChanged();
}

bool WiFi_Item_ViewModel::ConnectedGet() const
{
    return Connected;
}

void WiFi_Item_ViewModel::ConnectedSet(bool newConnected)
{
    if (Connected == newConnected)
        return;
    Connected = newConnected;
    emit ConnectedChanged();
}
