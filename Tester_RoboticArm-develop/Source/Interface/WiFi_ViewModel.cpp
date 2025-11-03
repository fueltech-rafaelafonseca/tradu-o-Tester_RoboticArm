#include "WiFi_ViewModel.h"

WiFi_ViewModel::WiFi_ViewModel() :
    m_refreshTimer{this},
    m_Scanning{true},
    m_scanMode(true)
{
    WiFi_RefreshConection();

    m_refreshTimer.setTimerType(Qt::VeryCoarseTimer);
    connect(&m_refreshTimer, &QTimer::timeout, this, &WiFi_ViewModel::Scanner_Refresh);

    Scanner_AddTestNetwork();
//    Scanner_Config();
}

WiFi_ViewModel::~WiFi_ViewModel()
{
    m_refreshTimer.stop();
    disconnect(m_scanner, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(Scanner_OnFinished(int,QProcess::ExitStatus)));
    if(m_scanner != nullptr)
    {
        m_scanner->deleteLater();
    }
    m_Networks.ClearAndDelete();
}

void WiFi_ViewModel::networkConnect(WiFi_Item_ViewModel *network, const QString &password)
{
    //qDebug() << "<Connect> " << network->SSI << " / " << password;
    // nmcli dev wifi connect "FuelTechVision" password "12345678" ifname wlan0

    m_connector = new QProcess();
    //    m_connector->setWorkingDirectory("./");
    //    m_connector->setProgram("nmcli");
    //    m_connector->setArguments(QStringList()
    //                              << "dev"
    //                              << "wifi"
    //                              << "connect"
    //                              << QString('"' + network->SSI + '"')
    //                              << "password"
    //                              << QString('"' + password + '"')
    //                              << "ifname"
    //                              << "wlan0");

    m_connector->setWorkingDirectory("/opt/Interface/bin/");
    m_connector->setProgram("connect_wifi.sh");
    m_connector->setArguments(QStringList()
//                              << QString('"' + network->SSI + '"')
//                              << QString('"' + password + '"')
                              << QString(network->SSI)
                              << QString(password)
                              );

    qDebug() << "<WiFi_ViewModel> Connector commmand";
    qDebug() << "<WiFi_ViewModel> " << m_connector->workingDirectory() << m_connector->program() << " " << m_connector->arguments().join(" ");

    connect(m_connector, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(Connector_OnFinished(int,QProcess::ExitStatus)));
    m_connector->start();
    qDebug() << "<WiFi_ViewModel> Connector started";
}

void WiFi_ViewModel::scanMode(bool onOff)
{
    m_scanMode = onOff;
}

ObjectListModel *WiFi_ViewModel::NetworksGet()
{
    return &m_Networks;
}

bool WiFi_ViewModel::ScanningGet() const
{
    return m_Scanning;
}

const QString &WiFi_ViewModel::StatusGet() const
{
    return m_Status;
}

void WiFi_ViewModel::StatusSet(const QString &newStatus)
{
    if (m_Status == newStatus)
        return;
    m_Status = newStatus;
    emit StatusChanged();
}

const QString &WiFi_ViewModel::ActualIPGet() const
{
    return m_ActualIP;
}

void WiFi_ViewModel::ActualIPSet(const QString &newActualIP)
{
    if (m_ActualIP == newActualIP)
        return;
    m_ActualIP = newActualIP;
    emit ActualIPChanged();
}

const QString &WiFi_ViewModel::ActualIPv6Get() const
{
    return m_ActualIPv6;
}

void WiFi_ViewModel::ActualIPv6Set(const QString &newActualIPv6)
{
    if (m_ActualIPv6 == newActualIPv6)
        return;
    m_ActualIPv6 = newActualIPv6;
    emit ActualIPv6Changed();
}

const QString &WiFi_ViewModel::ActualMACGet() const
{
    return m_ActualMAC;
}

void WiFi_ViewModel::ActualMACSet(const QString &newActualMAC)
{
    if (m_ActualMAC == newActualMAC)
        return;
    m_ActualMAC = newActualMAC;
    emit ActualMACChanged();
}

void WiFi_ViewModel::Scanner_OnFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitCode);
    QProcess* _process = qobject_cast<QProcess*>(sender());
    if (exitStatus == QProcess::ExitStatus::NormalExit)
    {
        if (m_scanMode)
        {
            QString s = QString(_process->readAllStandardOutput());
            QStringList _list = s.split(QRegularExpression("[\r\n]"), Qt::SkipEmptyParts);
            for (int _item = 0; _item < m_Networks.count(); _item++)
            {
                WiFi_Item_ViewModel* _itemPtr = qobject_cast<WiFi_Item_ViewModel*>(m_Networks.get(_item));
                _itemPtr->markedForDeletion = true;
                _itemPtr->Connected_Temp = false;
                _itemPtr->Bars_Temp = 0;
            }

            QString& _header = _list[0];
            int m_inUsePos = 0;
            int m_BSSIDPos = _header.indexOf("BSSID", m_inUsePos);
            int m_SSIDPos = _header.indexOf("SSID", m_BSSIDPos+5);
            int m_ModePos = _header.indexOf("MODE", m_SSIDPos);
            int m_ChannelPos = _header.indexOf("CHAN", m_ModePos);
            int m_RatePos = _header.indexOf("RATE", m_ChannelPos);
            int m_SignalPos = _header.indexOf("SIGNAL", m_RatePos);
            int m_BarsPos = _header.indexOf("BARS", m_SignalPos);
            int m_SecurityPos = _header.indexOf("SECURITY ", m_BarsPos);
            if ((m_inUsePos >= 0) &&
                (m_BSSIDPos >= 0) &&
                (m_SSIDPos >= 0) &&
                (m_ModePos >= 0) &&
                (m_ChannelPos >= 0) &&
                (m_RatePos >= 0) &&
                (m_SignalPos >= 0) &&
                (m_BarsPos >= 0) &&
                (m_SecurityPos >= 0))
            {
                for (int _line = 1; _line < _list.size(); _line++)
                {
                    QString& _lineStr = _list[_line];

                    bool _connected = _lineStr.mid(m_inUsePos, 1) == "*" ? true : false;

                    int _nameEnd;
                    for (_nameEnd = m_ModePos - 1; _nameEnd > m_SSIDPos; _nameEnd--)
                    {
                        if (!_lineStr.at(_nameEnd).isSpace())
                        {
                            break;
                        }
                    }
                    QString _ssi = _lineStr.mid(m_SSIDPos, _nameEnd - m_SSIDPos + 1);
                    int _bars = 0;
                    for (int _barPos = m_BarsPos; _barPos < m_BarsPos + 4; _barPos++)
                    {
                        if (_lineStr.at(_barPos).isSpace())
                        {
                            break;
                        }
                        _bars++;
                    }
                    bool _found = false;
                    for (int _item = 0; _item < m_Networks.count(); _item++)
                    {
                        WiFi_Item_ViewModel* _itemPtr = qobject_cast<WiFi_Item_ViewModel*>(m_Networks.get(_item));
                        if (_itemPtr->SSI == _ssi)
                        {
                            if (_itemPtr->Connected_Temp == false)
                            {
                                _itemPtr->Connected_Temp = _connected;
                            }
                            if (_bars > _itemPtr->Bars_Temp)
                            {
                                _itemPtr->Bars_Temp = _bars;
                            }
                            _itemPtr->markedForDeletion = false;
                            _found = true;
                            break;
                        }
                    }
                    if (!_found)
                    {
                        if (_ssi != "--")
                        {
                            WiFi_Item_ViewModel* _newItem = new WiFi_Item_ViewModel(this);
                            _newItem->Connected      = _connected;
                            _newItem->Connected_Temp = _connected;
                            _newItem->SSI       = _ssi;
                            _newItem->BSSI      = _lineStr.mid(m_BSSIDPos, 17);
                            _newItem->Rate      = _lineStr.mid(m_RatePos, m_SignalPos - 2);
                            _newItem->Signal    = _lineStr.mid(m_SignalPos, 3);
                            _newItem->Security  = _lineStr.mid(m_SecurityPos, _lineStr.length() - m_SecurityPos);
                            _newItem->Bars      = _bars;
                            _newItem->Bars_Temp = _bars;
                            _newItem->markedForDeletion = false;
                            m_Networks.append(_newItem);
                        }
                    }
                }
            }
            for (int _item = 0; _item < m_Networks.count(); _item++)
            {
                WiFi_Item_ViewModel* _itemPtr = qobject_cast<WiFi_Item_ViewModel*>(m_Networks.get(_item));
                if (_itemPtr->markedForDeletion)
                {
                    m_Networks.remove(_item);
                }
                else
                {
                    _itemPtr->ConnectedSet(_itemPtr->Connected_Temp);
                    _itemPtr->BarsSet(_itemPtr->Bars_Temp);
                }
            }
        }
        if (m_Scanning)
        {
            m_Scanning = false;
            emit ScanningChanged();
        }
    }
    WiFi_RefreshConection();
    m_refreshTimer.start(2000);
}

void WiFi_ViewModel::Connector_OnFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitCode);
    Q_UNUSED(exitStatus);
    QProcess* _process = qobject_cast<QProcess*>(sender());
//    if (exitStatus == QProcess::ExitStatus::NormalExit)
//    { ​
//    }
    qDebug() << "<WiFi_ViewModel> Connector output: " << _process->readAll();

    qDebug() << "<WiFi_ViewModel> Connector finished";
    _process->deleteLater();
}

void WiFi_ViewModel::Scanner_AddTestNetwork()
{
    WiFi_Item_ViewModel* _firstNet = new WiFi_Item_ViewModel(this);
    _firstNet->SSI      = "Rede de teste 1";
    _firstNet->BSSI     = "00:00:00:00:00";
    _firstNet->Rate     = "0 mpbs";
    _firstNet->Signal   = "100";
    _firstNet->Security = "wpa";
    _firstNet->Bars = 4;
    m_Networks.append(_firstNet);

    WiFi_Item_ViewModel* _secNet = new WiFi_Item_ViewModel(this);
    _secNet->SSI      = "Rede de teste 2";
    _secNet->BSSI     = "00:00:00:00:00";
    _secNet->Rate     = "0 mpbs";
    _secNet->Signal   = "100";
    _secNet->Security = "wpa";
    _secNet->Bars = 4;
    m_Networks.append(_secNet);

    WiFi_Item_ViewModel* _thirdNet = new WiFi_Item_ViewModel(this);
    _thirdNet->SSI      = "Rede de teste 3";
    _thirdNet->BSSI     = "00:00:00:00:00";
    _thirdNet->Rate     = "0 mpbs";
    _thirdNet->Signal   = "100";
    _thirdNet->Security = "wpa";
    _thirdNet->Bars = 3;
    m_Networks.append(_thirdNet);

    WiFi_Item_ViewModel* _forthNet = new WiFi_Item_ViewModel(this);
    _forthNet->SSI      = "Rede de teste 4";
    _forthNet->BSSI     = "00:00:00:00:00";
    _forthNet->Rate     = "0 mpbs";
    _forthNet->Signal   = "100";
    _forthNet->Security = "wpa";
    _forthNet->Bars = 2;
    m_Networks.append(_forthNet);

    WiFi_Item_ViewModel* _fifthNet = new WiFi_Item_ViewModel(this);
    _fifthNet->SSI      = "Rede de teste 5";
    _fifthNet->BSSI     = "00:00:00:00:00";
    _fifthNet->Rate     = "0 mpbs";
    _fifthNet->Signal   = "100";
    _fifthNet->Security = "wpa";
    _fifthNet->Bars = 1;
    m_Networks.append(_fifthNet);

    m_Scanning = false;
    emit ScanningChanged();
}

void WiFi_ViewModel::Scanner_Config()
{
    m_Scanning = true;
    m_scanner = new QProcess();
//    m_scanner->setWorkingDirectory("./");
//    m_scanner->setProgram("nmcli");
//    m_scanner->setArguments(QStringList() << "dev" << "wifi" << "list" << "--rescan" << "auto");
//    //m_scanner->setArguments(QStringList() << "dev" << "wifi" << "list" << "--rescan" << "yes");
    m_scanner->setProgram("netsh");
    m_scanner->setArguments(QStringList() << "wlan" << "show" << "network");
    connect(m_scanner, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(Scanner_OnFinished(int,QProcess::ExitStatus)));
    m_scanMode = true;
    m_scanner->start();
}

void WiFi_ViewModel::Scanner_Refresh()
{
    m_refreshTimer.stop();
    m_scanner->start();
}

void WiFi_ViewModel::WiFi_RefreshConection()
{
    QString _newIP = "";
    QString _newIPv6 = "";
    QString _newMAC = "";
    const QList<QNetworkInterface> _interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &_interface : _interfaces)
    {
        if (_newIP != "")
        {
            break;
        }
        if ((_interface.type() == QNetworkInterface::Wifi) ||
            (_interface.type() == QNetworkInterface::Ieee80211))
        {
            QNetworkInterface::InterfaceFlags flags = _interface.flags();
            _newMAC = _interface.hardwareAddress();

            if( (bool)(flags & QNetworkInterface::IsRunning) &&
                !(bool)(flags & QNetworkInterface::IsLoopBack))
            {
                const QList<QNetworkAddressEntry> _entries = _interface.addressEntries();
                for (const QNetworkAddressEntry &_entry : _entries)
                {
                    QHostAddress _ip = _entry.ip();
                    if ((_ip != QHostAddress::Null) &&
                        (_ip != QHostAddress::LocalHost))
                    {
                        if (_ip.protocol() == QAbstractSocket::IPv6Protocol)
                        {
                            _newIPv6 = _ip.toString();
                        }
                        else
                        {
                            _newIP = _ip.toString();
                        }
                    }
                }
            }
        }
    }

    ActualIPSet(_newIP);
    ActualIPv6Set(_newIPv6);
    ActualMACSet(_newMAC);
    if ((_newIP != "") || (_newIPv6 != ""))
    {
        StatusSet(QT_TR_NOOP("Conectado"));
    }
    else
    {
        StatusSet(QT_TR_NOOP("Desconectado"));
    }
}
