#ifndef DIMENSIONDIALOG_H
#define DIMENSIONDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QDialogButtonBox>

#include "defines.h"

class DimensionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DimensionDialog(QWidget *parent, int w, int h);
    int pWidth() const { return m_widthBox->value(); }
    int pHeight() const { return m_heightBox->value(); }

private:
    QSpinBox *m_widthBox;
    QSpinBox *m_heightBox;
};

#endif // DIMENSIONDIALOG_H
