#include "RecordTableModel.h"

RecordTableModel::RecordTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int RecordTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_records.size();
}

int RecordTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return ColumnCount;
}

QVariant RecordTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_records.size())
        return QVariant();

    const Record &rec = m_records.at(index.row());
    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case IdColumn:
            return rec.id;
        case NameColumn:
            return rec.name;
        case ValueColumn:
            return rec.value;
        case DescriptionColumn:
            return rec.description;
        default:
            return QVariant();
        }
    }
    return QVariant();
}

QVariant RecordTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case IdColumn:
            return "ID";
        case NameColumn:
            return "Имя";
        case ValueColumn:
            return "Значение";
        case DescriptionColumn:
            return "Описание";
        default:
            return QVariant();
        }
    }
    return QAbstractTableModel::headerData(section, orientation, role);
}

bool RecordTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole)
        return false;

    Record &rec = m_records[index.row()];
    switch (index.column()) {
    case NameColumn:
        rec.name = value.toString();
        break;
    case ValueColumn:
        rec.value = value.toInt();
        break;
    case DescriptionColumn:
        rec.description = value.toString();
        break;
    default:
        return false;
    }

    emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
    return true;
}

Qt::ItemFlags RecordTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags flags = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    if (index.column() != IdColumn)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void RecordTableModel::setRecords(const QList<Record> &records)
{
    beginResetModel();
    m_records = records;
    endResetModel();
}

void RecordTableModel::addRecords(const QList<Record> &records)
{
    if (records.isEmpty())
        return;
    beginInsertRows(QModelIndex(), m_records.size(), m_records.size() + records.size() - 1);
    m_records.append(records);
    endInsertRows();
}

void RecordTableModel::removeRecord(int id)
{
    int row = findRowById(id);
    if (row >= 0) {
        beginRemoveRows(QModelIndex(), row, row);
        m_records.removeAt(row);
        endRemoveRows();
    }
}

void RecordTableModel::updateRecord(const Record &record)
{
    int row = findRowById(record.id);
    if (row >= 0) {
        m_records[row] = record;
        emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
    }
}

Record RecordTableModel::recordAt(int row) const
{
    if (row >= 0 && row < m_records.size())
        return m_records.at(row);
    return Record();
}

int RecordTableModel::findRowById(int id) const
{
    for (int i = 0; i < m_records.size(); ++i) {
        if (m_records.at(i).id == id)
            return i;
    }
    return -1;
}