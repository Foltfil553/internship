#ifndef IMPORTDIALOG_H
#define IMPORTDIALOG_H

#include <QDialog>
#include <QProgressBar>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QList>
#include <QThread>
#include <QMutex>
#include "DatabaseWorker.h"

class ImportWorker : public QObject
{
    Q_OBJECT
public:
    explicit ImportWorker(const QString &dir, QObject *parent = nullptr);
    ~ImportWorker();

public slots:
    void process();

signals:
    void progress(int current, int total, const QString &fileName);
    void finished(const QList<Record> &records, const QStringList &errors);
    void error(const QString &message);

private:
    QString m_directory;
    QList<Record> parseJsonFile(const QString &filePath);
    QList<Record> parseXmlFile(const QString &filePath);
};

class ImportDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ImportDialog(const QString &directory, QWidget *parent = nullptr);
    ~ImportDialog();

signals:
    void finished(const QList<Record> &records, const QStringList &errors);
    void cancelled();

private slots:
    void updateProgress(int current, int total, const QString &fileName);
    void onFinished(const QList<Record> &records, const QStringList &errors);
    void onError(const QString &message);
    void onCancel();

private:
    QProgressBar *m_progressBar;
    QLabel *m_statusLabel;
    QTextEdit *m_errorLog;
    QPushButton *m_cancelButton;
    QThread *m_workerThread;
    ImportWorker *m_worker;
    QList<Record> m_importedRecords;
    QStringList m_errors;
};

#endif // IMPORTDIALOG_H