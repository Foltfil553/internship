#ifndef RECORDTABLEMODEL_H
#define RECORDTABLEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include "DatabaseWorker.h"

class RecordTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum Column { IdColumn, NameColumn, ValueColumn, DescriptionColumn, ColumnCount };

    explicit RecordTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    void setRecords(const QList<Record> &records);
    void addRecords(const QList<Record> &records);
    void removeRecord(int id);
    void updateRecord(const Record &record);

    Record recordAt(int row) const;

private:
    QList<Record> m_records;
    int findRowById(int id) const;
    QList<Record> records() const { return m_records; }
};

Q_DECLARE_METATYPE(Record)
Q_DECLARE_METATYPE(QList<Record>)

#endif // RECORDTABLEMODEL_H