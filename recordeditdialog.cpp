#include "RecordEditDialog.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QLabel>

RecordEditDialog::RecordEditDialog(const Record &record, QWidget *parent)
    : QDialog(parent), m_id(record.id)
{
    setWindowTitle(record.id < 0 ? "Новая запись" : "Редактирование записи");

    QFormLayout *layout = new QFormLayout(this);

    m_nameEdit = new QLineEdit(record.name, this);
    layout->addRow("Имя:", m_nameEdit);

    m_valueSpin = new QSpinBox(this);
    m_valueSpin->setRange(0, 1000000);
    m_valueSpin->setValue(record.value);
    layout->addRow("Значение:", m_valueSpin);

    m_descEdit = new QLineEdit(record.description, this);
    layout->addRow("Описание:", m_descEdit);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addRow(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

Record RecordEditDialog::getRecord() const
{
    Record rec;
    rec.id = m_id;
    rec.name = m_nameEdit->text();
    rec.value = m_valueSpin->value();
    rec.description = m_descEdit->text();
    return rec;
}