#include "MainWindow.h"
#include "ImportDialog.h"
#include "RecordEditDialog.h"
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QHeaderView>
#include <QJsonDocument>
#include <QJsonObject>
#include <QXmlStreamWriter>
#include <QFile>
#include <QMetaObject>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_tableView(new QTableView(this))
    , m_model(new RecordTableModel(this))
    , m_dbThread(new QThread(this))
    , m_dbWorker(nullptr)
{
    setupUi();
    setupDatabaseThread();
}

MainWindow::~MainWindow()
{
    // Останавливаем поток и ждём завершения
    m_dbThread->quit();
    m_dbThread->wait();

    // Удаляем worker, который находится в том же потоке, но поток уже остановлен,
    // поэтому безопасно вызывать delete, либо deleteLater() до остановки.
    // Лучше использовать deleteLater() до wait(), но тогда worker удалится позже.
    // Сделаем так:
    if (m_dbWorker) {
        m_dbWorker->deleteLater();
    }
}

void MainWindow::setupUi()
{
    setWindowTitle("Менеджер записей");
    resize(800, 500);

    // Таблица
    m_tableView->setModel(m_model);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    setCentralWidget(m_tableView);

    connect(m_tableView, &QTableView::customContextMenuRequested,
            this, &MainWindow::onCustomContextMenu);

    // Панель инструментов
    QToolBar *toolBar = addToolBar("Действия");
    QAction *importAction = toolBar->addAction("Импорт");
    QAction *clearAction = toolBar->addAction("Очистить");
    connect(importAction, &QAction::triggered, this, &MainWindow::onImportClicked);
    connect(clearAction, &QAction::triggered, this, &MainWindow::onClearClicked);

    // Контекстное меню
    m_contextMenu = new QMenu(this);
    m_editAction = m_contextMenu->addAction("Редактировать");
    m_exportAction = m_contextMenu->addAction("Экспортировать");
    m_deleteAction = m_contextMenu->addAction("Удалить");
    connect(m_editAction, &QAction::triggered, this, &MainWindow::onEditRecord);
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::onExportRecord);
    connect(m_deleteAction, &QAction::triggered, this, &MainWindow::onDeleteRecord);

    statusBar()->showMessage("Готово");
}

void MainWindow::setupDatabaseThread()
{
    QString dbPath = QCoreApplication::applicationDirPath() + "/data.db";
    m_dbWorker = new DatabaseWorker(dbPath);
    m_dbWorker->moveToThread(m_dbThread);

    // Подключаем сигналы к главному окну (прямые соединения безопасны, т.к. это разные потоки)
    connect(m_dbWorker, &DatabaseWorker::recordsLoaded,
            this, &MainWindow::onRecordsLoaded);
    connect(m_dbWorker, &DatabaseWorker::recordsInserted,
            this, &MainWindow::onRecordsInserted);
    connect(m_dbWorker, &DatabaseWorker::recordDeleted,
            this, &MainWindow::onRecordDeleted);
    connect(m_dbWorker, &DatabaseWorker::recordUpdated,
            this, &MainWindow::onRecordUpdated);
    connect(m_dbWorker, &DatabaseWorker::errorOccurred,
            this, &MainWindow::onDbError);

    // Запускаем поток, который вызовет initializeDatabase()
    connect(m_dbThread, &QThread::started,
            m_dbWorker, &DatabaseWorker::initializeDatabase);
    m_dbThread->start();
}

void MainWindow::onImportClicked()
{
    QString dir = QFileDialog::getExistingDirectory(this,
                                                    "Выберите папку с JSON/XML файлами");
    if (dir.isEmpty())
        return;
    startImport(dir);
}

void MainWindow::startImport(const QString &directory)
{
    ImportDialog *dialog = new ImportDialog(directory, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose); // автоматическое удаление при закрытии

    connect(dialog, &ImportDialog::finished, this,
            [this](const QList<Record> &records, const QStringList &errors) {
                if (!records.isEmpty()) {
                    // Потокобезопасный вызов слота воркера
                    QMetaObject::invokeMethod(m_dbWorker, "insertRecords",
                                              Qt::QueuedConnection,
                                              Q_ARG(QList<Record>, records));
                }
                if (!errors.isEmpty()) {
                    QMessageBox::warning(this, "Ошибки импорта",
                                         "Некоторые файлы не были импортированы.\n"
                                         "Подробности смотрите в окне импорта.");
                }
            });

    connect(dialog, &ImportDialog::cancelled, dialog, &QDialog::close);

    dialog->show();
}

void MainWindow::onClearClicked()
{
    int ret = QMessageBox::question(this, "Подтверждение",
                                    "Удалить ВСЕ записи из базы данных?");
    if (ret == QMessageBox::Yes) {
        QMetaObject::invokeMethod(m_dbWorker, "deleteAllRecords",
                                  Qt::QueuedConnection);
    }
}

void MainWindow::onCustomContextMenu(const QPoint &pos)
{
    QModelIndex index = m_tableView->indexAt(pos);
    if (index.isValid()) {
        m_contextMenu->popup(m_tableView->viewport()->mapToGlobal(pos));
    }
}

void MainWindow::onEditRecord()
{
    QModelIndex index = m_tableView->currentIndex();
    if (!index.isValid())
        return;
    Record rec = m_model->recordAt(index.row());

    RecordEditDialog dlg(rec, this);
    if (dlg.exec() == QDialog::Accepted) {
        Record updated = dlg.getRecord();
        QMetaObject::invokeMethod(m_dbWorker, "updateRecord",
                                  Qt::QueuedConnection,
                                  Q_ARG(Record, updated));
    }
}

void MainWindow::onExportRecord()
{
    QModelIndex index = m_tableView->currentIndex();
    if (!index.isValid())
        return;
    Record rec = m_model->recordAt(index.row());

    QString filter = "JSON (*.json);;XML (*.xml)";
    QString fileName = QFileDialog::getSaveFileName(this, "Экспорт записи",
                                                    QString(), filter);
    if (fileName.isEmpty())
        return;

    bool success = false;
    if (fileName.endsWith(".json", Qt::CaseInsensitive)) {
        QJsonObject obj;
        obj["name"] = rec.name;
        obj["value"] = rec.value;
        obj["description"] = rec.description;
        QJsonDocument doc(obj);
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(doc.toJson());
            success = true;
        }
    } else if (fileName.endsWith(".xml", Qt::CaseInsensitive)) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly)) {
            QXmlStreamWriter xml(&file);
            xml.setAutoFormatting(true);
            xml.writeStartDocument();
            xml.writeStartElement("record");
            xml.writeTextElement("name", rec.name);
            xml.writeTextElement("value", QString::number(rec.value));
            xml.writeTextElement("description", rec.description);
            xml.writeEndElement();
            xml.writeEndDocument();
            success = true;
        }
    }

    if (!success) {
        QMessageBox::warning(this, "Ошибка", "Не удалось записать файл.");
    } else {
        statusBar()->showMessage(QString("Запись экспортирована в %1").arg(fileName), 3000);
    }
}

void MainWindow::onDeleteRecord()
{
    QModelIndex index = m_tableView->currentIndex();
    if (!index.isValid())
        return;
    Record rec = m_model->recordAt(index.row());

    int ret = QMessageBox::question(this, "Подтверждение",
                                    QString("Удалить запись ID %1?").arg(rec.id));
    if (ret == QMessageBox::Yes) {
        QMetaObject::invokeMethod(m_dbWorker, "deleteRecord",
                                  Qt::QueuedConnection,
                                  Q_ARG(int, rec.id));
    }
}

// ---------- Слоты ответа от DatabaseWorker ----------
void MainWindow::onRecordsLoaded(const QList<Record> &records)
{
    m_model->setRecords(records);
    statusBar()->showMessage(QString("Загружено %1 записей").arg(records.size()), 2000);
}

void MainWindow::onRecordsInserted(int count)
{
    statusBar()->showMessage(QString("Импортировано %1 записей").arg(count), 3000);
}

void MainWindow::onRecordDeleted(int id)
{
    m_model->removeRecord(id);
    statusBar()->showMessage(QString("Запись ID %1 удалена").arg(id), 3000);
}

void MainWindow::onRecordUpdated(const Record &record)
{
    m_model->updateRecord(record);
    statusBar()->showMessage(QString("Запись ID %1 обновлена").arg(record.id), 3000);
}

void MainWindow::onDbError(const QString &message)
{
    QMessageBox::critical(this, "Ошибка базы данных", message);
}