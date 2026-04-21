#ifndef DATABASEWORKER_H
#define DATABASEWORKER_H

#include <QObject>
#include <QSqlDatabase>
#include <QList>
#include <QString>

struct Record {
    int id = -1;
    QString name;
    int value = 0;
    QString description;
};

class DatabaseWorker : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseWorker(const QString &dbPath, QObject *parent = nullptr);
    ~DatabaseWorker();

public slots:
    void initializeDatabase();
    void fetchAllRecords();
    void insertRecords(const QList<Record> &records);
    void deleteRecord(int id);
    void updateRecord(const Record &record);
    void deleteAllRecords();

signals:
    void recordsLoaded(const QList<Record> &records);
    void recordsInserted(int count);
    void recordDeleted(int id);
    void recordUpdated(const Record &record);
    void errorOccurred(const QString &message);

private:
    QSqlDatabase m_db;
    QString m_dbPath;
    bool ensureConnection();
    bool createTables();
};

#endif // DATABASEWORKER_H