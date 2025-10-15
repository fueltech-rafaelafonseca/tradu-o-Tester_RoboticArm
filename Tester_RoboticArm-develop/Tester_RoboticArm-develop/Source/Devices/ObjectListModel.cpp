#include "ObjectListModel.h"

ObjectListModel::ObjectListModel(QObject *parent) :
      QAbstractListModel(parent)
{

}

ObjectListModel::ObjectListModel(const QList<QObject*>& items, QObject* parent) :
      QAbstractListModel(parent)
{
    append(items);
}

int ObjectListModel::count() const
{
    return m_data.size();
}

void ObjectListModel::move(int from, int to)
{
    // valido os extremos
    if (from < 0)
        from = 0;
    if (from >= m_data.count())
        from = m_data.count() - 1;

    if (to < 0)
        to = 0;
    if (to >= m_data.count())
        to = m_data.count() - 1;

    // valido os indices
    if (from == to)
        return;

    // movo o item
    if (from > to)
    {
        if (beginMoveRows(QModelIndex(), from, from, QModelIndex(), to))
        {
            m_data.move(from, to);
            endMoveRows();
        }
    }
    else
    {
        if (beginMoveRows(QModelIndex(), to, to, QModelIndex(), from))
        {
            m_data.move(to, from);
            endMoveRows();
        }
    }
}

void ObjectListModel::clear()
{
    if (m_data.size())
    {
        beginRemoveRows(QModelIndex(), 0, m_data.size());
        m_data.clear();
        endRemoveRows();

        // Emit changed signals
        emit countChanged(count());
    }
}

void ObjectListModel::ClearAndDelete()
{
    if (m_data.size())
    {
        int _index;
        beginRemoveRows(QModelIndex(), 0, m_data.size());
        for (_index = 0; _index < m_data.size(); _index++)
        {
            QObject* _obj;
            _obj = m_data[_index];
            if (_obj != nullptr)
            {
                delete _obj;
            }
        }
        m_data.clear();
        endRemoveRows();
        emit countChanged(count());
    }
}

void ObjectListModel::RemoveAndDelete(QObject *item)
{
    int _idx = m_data.indexOf(item, 0);
    if (_idx >= 0)
    {
        beginRemoveRows(QModelIndex(), _idx, _idx);
        m_data.removeAt(_idx);
        endRemoveRows();
        emit countChanged(count());
    }
    delete item;
}

int ObjectListModel::rowCount(const QModelIndex &p) const
{
    Q_UNUSED(p)
    return m_data.size();
}

QVariant ObjectListModel::data(const QModelIndex &index, int role) const
{
    Q_UNUSED(role)
    return QVariant::fromValue(m_data[index.row()]);
}

QHash<int, QByteArray> ObjectListModel::roleNames() const
{
    static QHash<int, QByteArray> *pHash;
    if (!pHash)
    {
        pHash = new QHash<int, QByteArray>;
        (*pHash)[Qt::UserRole + 1] = "item";
    }
    return *pHash;
}


void ObjectListModel::prepend(QObject *item)
{
    beginInsertRows(QModelIndex(), 0, 0);
    m_data.prepend(item);

    // Emit changed signals
    emit countChanged(count());

    endInsertRows();
}

void ObjectListModel::append(QObject* item)
{
    int init = m_data.size();
    beginInsertRows(QModelIndex(), init, init);
    m_data.append(item);

    // Emit changed signals
    emit countChanged(count());

    endInsertRows();
}

void ObjectListModel::append(const QList<QObject*>& list)
{
    int i = m_data.size();
    beginInsertRows(QModelIndex(), i, i + list.size());
    m_data.append(list);
    emit countChanged(count());

    endInsertRows();
}

void ObjectListModel::insert(QObject* item, int index)
{
    beginInsertRows(QModelIndex(), index, index);
    m_data.insert(index, item);

    // Emit changed signals
    emit countChanged(count());

    endInsertRows();
}

void ObjectListModel::remove(QObject* item)
{
    int _index;
    for (_index = 0; _index < m_data.size(); _index++)
    {
        if (m_data[_index] == item)
        {
            beginRemoveRows(QModelIndex(), _index, _index);
            m_data.removeAt(_index);
            endRemoveRows();
            delete item;

            // Emit changed signals
            emit countChanged(count());

            break;
        }
	}
}

void ObjectListModel::remove(int index)
{
	// pego o item para deletar
	QObject* item = m_data[index];

	// inicio a remoção
	beginRemoveRows(QModelIndex(), index, index);
	m_data.removeAt(index);
	endRemoveRows();
	delete item;

	// Emit changed signals
	emit countChanged(count());
}

int ObjectListModel::find(QObject *o)
{
    int _index;
    for (_index = 0; _index < m_data.size(); _index++)
    {
        if (m_data[_index] == o)
        {
            return _index;
        }
    }
    return -1;
}

QObject* ObjectListModel::get(int index)
{
    if (index >= 0 && index < m_data.size())
    {
        return m_data[index];
    }
    return nullptr;
}

QQmlListProperty<QObject> ObjectListModel::content()
{
    return QQmlListProperty<QObject>(this,
                                         nullptr,
                                         &ObjectListModel::dataObjectAppend,
                                         &ObjectListModel::dataObjectCount,
                                         &ObjectListModel::dataObjectAt,
                                         &ObjectListModel::dataObjectClear);
}

void ObjectListModel::dataObjectAppend(QQmlListProperty<QObject> *list, QObject *o)
{
    ObjectListModel *dom = qobject_cast<ObjectListModel*>(list->object);
    if (dom && o)
    {
        dom->append(o);
    }
}

int ObjectListModel::dataObjectCount(QQmlListProperty<QObject> *list)
{
    ObjectListModel *dom = qobject_cast<ObjectListModel*>(list->object);
    if (dom)
    {
        return dom->m_data.count();
    }
    return 0;
}

QObject *ObjectListModel::dataObjectAt(QQmlListProperty<QObject> *list, int i)
{
    ObjectListModel *dom = qobject_cast<ObjectListModel*>(list->object);
    if (dom)
    {
        return dom->get(i);
    }
    return 0;
}

void ObjectListModel::dataObjectClear(QQmlListProperty<QObject> *list)
{
    ObjectListModel *dom = qobject_cast<ObjectListModel*>(list->object);
    if (dom)
    {
        dom->m_data.clear();
    }
}
