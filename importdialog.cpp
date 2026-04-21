#include "ImportDialog.h"
#include <QDirIterator>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QXmlStreamReader>
#include <QFile>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

// ---------- ImportWorker ----------
ImportWorker::ImportWorker(const QString &dir, QObject *parent)
    : QObject(parent), m_directory(dir)
{
}

ImportWorker::~ImportWorker()
{
}

void ImportWorker::process()
{
    QList<Record> allRecords;
    QStringList errors;

    QDirIterator it(m_directory, {"*.json", "*.xml"}, QDir::Files, QDirIterator::Subdirectories);
    QList<QString> files;
    while (it.hasNext()) {
        files.append(it.next());
    }

    int total = files.size();
    for (int i = 0; i < total; ++i) {
        const QString &filePath = files.at(i);
        emit progress(i + 1, total, QFileInfo(filePath).fileName());

        QList<Record> records;
        if (filePath.endsWith(".json", Qt::CaseInsensitive)) {
            records = parseJsonFile(filePath);
        } else if (filePath.endsWith(".xml", Qt::CaseInsensitive)) {
            records = parseXmlFile(filePath);
        }

        if (records.isEmpty()) {
            errors.append(QString("Файл не содержит корректных записей или повреждён: %1").arg(filePath));
        } else {
            allRecords.append(records);
        }
    }

    emit finished(allRecords, errors);
}

QList<Record> ImportWorker::parseJsonFile(const QString &filePath)
{
    QList<Record> records;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return records;
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        return records;
    }

    // Поддержка как одиночного объекта, так и массива
    if (doc.isObject()) {
        QJsonObject obj = doc.object();
        Record rec;
        rec.name = obj.value("name").toString();
        rec.value = obj.value("value").toInt();
        rec.description = obj.value("description").toString();
        if (!rec.name.isEmpty()) // простая проверка
            records.append(rec);
    } else if (doc.isArray()) {
        QJsonArray arr = doc.array();
        for (const QJsonValue &val : arr) {
            if (!val.isObject()) continue;
            QJsonObject obj = val.toObject();
            Record rec;
            rec.name = obj.value("name").toString();
            rec.value = obj.value("value").toInt();
            rec.description = obj.value("description").toString();
            if (!rec.name.isEmpty())
                records.append(rec);
        }
    }
    return records;
}

QList<Record> ImportWorker::parseXmlFile(const QString &filePath)
{
    QList<Record> records;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return records;
    }

    QXmlStreamReader xml(&file);
    Record currentRec;
    QString currentElement;

    while (!xml.atEnd() && !xml.hasError()) {
        QXmlStreamReader::TokenType token = xml.readNext();
        if (token == QXmlStreamReader::StartElement) {
            currentElement = xml.name().toString();
            if (currentElement == "record") {
                currentRec = Record(); // сброс
            }
        } else if (token == QXmlStreamReader::Characters) {
            QString text = xml.text().toString().trimmed();
            if (currentElement == "name") {
                currentRec.name = text;
            } else if (currentElement == "value") {
                currentRec.value = text.toInt();
            } else if (currentElement == "description") {
                currentRec.description = text;
            }
        } else if (token == QXmlStreamReader::EndElement) {
            if (xml.name().toString() == "record") {
                if (!currentRec.name.isEmpty()) {
                    records.append(currentRec);
                }
            }
            currentElement.clear();
        }
    }

    if (xml.hasError()) {
        records.clear();
    }
    return records;
}

// ---------- ImportDialog ----------
ImportDialog::ImportDialog(const QString &directory, QWidget *parent)
    : QDialog(parent), m_workerThread(new QThread(this)), m_worker(new ImportWorker(directory))
{
    setWindowTitle("Импорт данных");
    setMinimumSize(500, 400);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    mainLayout->addWidget(m_progressBar);

    m_statusLabel = new QLabel("Подготовка...", this);
    mainLayout->addWidget(m_statusLabel);

    m_errorLog = new QTextEdit(this);
    m_errorLog->setReadOnly(true);
    mainLayout->addWidget(m_errorLog);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_cancelButton = new QPushButton("Отмена", this);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_cancelButton);
    mainLayout->addLayout(buttonLayout);

    connect(m_cancelButton, &QPushButton::clicked, this, &ImportDialog::onCancel);

    // Настройка потока
    m_worker->moveToThread(m_workerThread);
    connect(m_workerThread, &QThread::started, m_worker, &ImportWorker::process);
    connect(m_worker, &ImportWorker::progress, this, &ImportDialog::updateProgress);
    connect(m_worker, &ImportWorker::finished, this, &ImportDialog::onFinished);
    connect(m_worker, &ImportWorker::error, this, &ImportDialog::onError);
    connect(m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);

    m_workerThread->start();
}

ImportDialog::~ImportDialog()
{
    m_workerThread->quit();
    m_workerThread->wait();
}

void ImportDialog::updateProgress(int current, int total, const QString &fileName)
{
    int percent = (current * 100) / total;
    m_progressBar->setValue(percent);
    m_statusLabel->setText(QString("Обработано %1 из %2: %3").arg(current).arg(total).arg(fileName));
}

void ImportDialog::onFinished(const QList<Record> &records, const QStringList &errors)
{
    m_importedRecords = records;
    m_errors = errors;

    m_workerThread->quit();
    m_workerThread->wait();

    QString summary = QString("Успешно импортировано записей: %1\nОшибок: %2")
                          .arg(records.size()).arg(errors.size());
    m_statusLabel->setText(summary);
    m_cancelButton->setText("Закрыть");
    disconnect(m_cancelButton, &QPushButton::clicked, this, &ImportDialog::onCancel);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::accept); // теперь кнопка просто закрывает окно

    if (!errors.isEmpty()) {
        m_errorLog->setPlainText(errors.join("\n"));
    } else {
        m_errorLog->setPlainText("Ошибок нет.");
    }

    emit finished(records, errors);
}

void ImportDialog::onError(const QString &message)
{
    m_errorLog->append("КРИТИЧЕСКАЯ ОШИБКА: " + message);
}

void ImportDialog::onCancel()
{
    m_workerThread->requestInterruption();
    m_workerThread->quit();
    m_workerThread->wait();
    emit cancelled();
    reject();
}