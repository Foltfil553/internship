#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QMenu>
#include <QThread>
#include "RecordTableModel.h"
#include "DatabaseWorker.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onImportClicked();
    void onClearClicked();
    void onCustomContextMenu(const QPoint &pos);
    void onEditRecord();
    void onExportRecord();
    void onDeleteRecord();

    void onRecordsLoaded(const QList<Record> &records);
    void onRecordsInserted(int count);
    void onRecordDeleted(int id);
    void onRecordUpdated(const Record &record);
    void onDbError(const QString &message);

private:
    void setupUi();
    void setupDatabaseThread();
    void startImport(const QString &directory);

    QTableView *m_tableView;
    RecordTableModel *m_model;
    QThread *m_dbThread;
    DatabaseWorker *m_dbWorker;

    QMenu *m_contextMenu;
    QAction *m_editAction;
    QAction *m_exportAction;
    QAction *m_deleteAction;
};

#endif // MAINWINDOW_H