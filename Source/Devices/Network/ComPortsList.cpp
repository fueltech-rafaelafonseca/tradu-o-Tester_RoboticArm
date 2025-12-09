#include "ComPortsList.h"
#include "qserialportinfo.h"

#include <QTimer>
#include <QDebug>

ComPortsList::ComPortsList(QObject *parent)
    : QAbstractListModel{parent}
{
    m_port << Port("Nenhuma COM");

    QTimer *refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &ComPortsList::addComPort);
    refreshTimer->start(2000);
}

int ComPortsList::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_port.count();
}

QVariant ComPortsList::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    const Port &comPort = m_port.at(index.row());
    if ( role == NameRole ){
        return comPort.name;
    }
    else
        return QVariant();
}

Qt::ItemFlags ComPortsList::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

void ComPortsList::addComPort()
{
    const auto infos = QSerialPortInfo::availablePorts();
    beginResetModel();
    m_port.clear();
    if (infos.isEmpty())
    {
        m_port << Port("Nenhuma COM");
    }
    else
    {
        for (const QSerialPortInfo &info : infos)
        {
            m_port << Port(info.portName());
        }
    }
    endResetModel();
}

QHash<int, QByteArray> ComPortsList::roleNames() const
{
    static QHash<int, QByteArray> mapping {
        {NameRole, "name"},
    };
    return mapping;
}
