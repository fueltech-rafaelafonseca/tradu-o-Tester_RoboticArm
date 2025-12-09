#ifndef COMPORTSLIST_H
#define COMPORTSLIST_H

#include <QAbstractListModel>

struct Port {
    Port() {}
    Port(const QString& name)
        : name(name) {}
    QString name;
};

class ComPortsList : public QAbstractListModel
{
    Q_OBJECT
public:

    enum Roles {
        NameRole = Qt::UserRole,
    };

    explicit ComPortsList(QObject *parent = nullptr);

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;

    void addComPort();

    QHash<int, QByteArray> roleNames() const override;

private:

    QVector< Port > m_port;
};

#endif // COMPORTSLIST_H
