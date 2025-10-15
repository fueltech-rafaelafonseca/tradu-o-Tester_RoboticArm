#ifndef OBJECTLISTMODEL_H
#define OBJECTLISTMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include <QtQml>

class ObjectListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_DISABLE_COPY(ObjectListModel)
    QML_ELEMENT

    Q_PROPERTY(int count READ count NOTIFY countChanged)

    Q_PROPERTY(QQmlListProperty<QObject> content READ content)
    Q_CLASSINFO("DefaultProperty", "content")

public:
    explicit ObjectListModel(QObject *parent = nullptr);
    explicit ObjectListModel(const QList<QObject*>& items, QObject *parent = nullptr);

    Q_INVOKABLE void prepend(QObject* item);

    Q_INVOKABLE void append(QObject* item);
    Q_INVOKABLE void append(const QList<QObject*>& list);

    Q_INVOKABLE void insert(QObject* item, int index);
    Q_INVOKABLE QObject* get(int index);
    Q_INVOKABLE void remove(QObject* item);
	Q_INVOKABLE void remove(int index);
    Q_INVOKABLE void clear();
    Q_INVOKABLE int find(QObject* o);
    Q_INVOKABLE int count() const;
    Q_INVOKABLE void move(int from, int to);

    QList<QObject*> Items() { return m_data; }
    void ClearAndDelete();
    void RemoveAndDelete(QObject* item);

    int rowCount(const QModelIndex &p) const;
    QVariant data(const QModelIndex &index, int role) const;
    QHash<int, QByteArray> roleNames() const;

    QQmlListProperty<QObject> content();
    static void dataObjectAppend(QQmlListProperty<QObject> *list, QObject *e);
    static int dataObjectCount(QQmlListProperty<QObject> *list);
    static QObject* dataObjectAt(QQmlListProperty<QObject> *list, int i);
    static void dataObjectClear(QQmlListProperty<QObject> *list);

signals:

    void countChanged(int count);

private:
    QList<QObject*> m_data;
};

#endif // OBJECTLISTMODEL_H
