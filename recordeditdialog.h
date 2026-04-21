#ifndef RECORDEDITDIALOG_H
#define RECORDEDITDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include "DatabaseWorker.h"

class RecordEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RecordEditDialog(const Record &record, QWidget *parent = nullptr);
    Record getRecord() const;

private:
    QLineEdit *m_nameEdit;
    QSpinBox *m_valueSpin;
    QLineEdit *m_descEdit;
    int m_id;
};

#endif // RECORDEDITDIALOG_H