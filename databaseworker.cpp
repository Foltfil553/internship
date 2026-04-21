#include "databaseworker.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QDebug>

DatabaseWorker::DatabaseWorker(const QString &dbPath, QObject *parent)
    : QObject(parent), m_dbPath(dbPath)
{
}

DatabaseWorker::~DatabaseWorker()
{
    if (m_db.isOpen())
        m_db.close();
}

bool DatabaseWorker::ensureConnection()
{
    if (m_db.isOpen())
        return true;

    m_db = QSqlDatabase::addDatabase("QSQLITE", "worker_connection");
    m_db.setDatabaseName(m_dbPath);
    if (!m_db.open()) {
        emit errorOccurred("Не удалось открыть базу данных: " + m_db.lastError().text());
        return false;
    }
    return true;
}

bool DatabaseWorker::createTables()
{
    QSqlQuery query(m_db);
    QString sql = "CREATE TABLE IF NOT EXISTS records ("
                  "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                  "name TEXT NOT NULL,"
                  "value INTEGER NOT NULL,"
                  "description TEXT,"
                  "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
                  ")";
    if (!query.exec(sql)) {
        emit errorOccurred("Ошибка создания таблицы: " + query.lastError().text());
        return false;
    }
    return true;
}

void DatabaseWorker::initializeDatabase()
{
    if (!ensureConnection())
        return;
    if (!createTables())
        return;
    fetchAllRecords();
}

void DatabaseWorker::fetchAllRecords()
{
    if (!ensureConnection())
        return;

    QSqlQuery query(m_db);
    query.prepare("SELECT id, name, value, description FROM records ORDER BY id");
    if (!query.exec()) {
        emit errorOccurred("Ошибка загрузки записей: " + query.lastError().text());
        return;
    }

    QList<Record> records;
    while (query.next()) {
        Record rec;
        rec.id = query.value(0).toInt();
        rec.name = query.value(1).toString();
        rec.value = query.value(2).toInt();
        rec.description = query.value(3).toString();
        records.append(rec);
    }
    emit recordsLoaded(records);
}

void DatabaseWorker::insertRecords(const QList<Record> &records)
{
    if (!ensureConnection())
        return;
    if (records.isEmpty())
        return;

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO records (name, value, description) VALUES (:name, :value, :desc)");

    int successCount = 0;
    for (const Record &rec : records) {
        query.bindValue(":name", rec.name);
        query.bindValue(":value", rec.value);
        query.bindValue(":desc", rec.description);
        if (query.exec()) {
            ++successCount;
        } else {
            emit errorOccurred("Ошибка вставки записи: " + query.lastError().text());
        }
    }
    emit recordsInserted(successCount);
    fetchAllRecords(); // обновляем данные в модели
}

void DatabaseWorker::deleteRecord(int id)
{
    if (!ensureConnection())
        return;

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM records WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec()) {
        emit errorOccurred("Ошибка удаления записи: " + query.lastError().text());
        return;
    }
    emit recordDeleted(id);
    fetchAllRecords(); // обновляем данные в модели
}

void DatabaseWorker::updateRecord(const Record &record)
{
    if (!ensureConnection())
        return;

    QSqlQuery query(m_db);
    query.prepare("UPDATE records SET name = :name, value = :value, description = :desc WHERE id = :id");
    query.bindValue(":name", record.name);
    query.bindValue(":value", record.value);
    query.bindValue(":desc", record.description);
    query.bindValue(":id", record.id);
    if (!query.exec()) {
        emit errorOccurred("Ошибка обновления записи: " + query.lastError().text());
        return;
    }
    emit recordUpdated(record);
    fetchAllRecords(); // обновляем данные в модели
}

void DatabaseWorker::deleteAllRecords()
{
    if (!ensureConnection())
        return;
    QSqlQuery query(m_db);
    if (!query.exec("DELETE FROM records")) {
        emit errorOccurred("Ошибка очистки таблицы: " + query.lastError().text());
        return;
    }
    fetchAllRecords(); // обновим модель пустым списком
}