#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QColor>
#include "defines.h"

class settingsDialog : public QDialog
{
    Q_OBJECT

public:
    settingsDialog(QWidget *parent, int w, int h, nono::PaintValues pVals, int cm);
    int sWidth() const;
    int sHeight() const;
    nono::PaintValues sPaintValues() const { return m_paintValues; }
    void setClickMode(int mode);
    int getClickMode() const;

private:
    nono::PaintValues m_paintValues;

    QLabel *m_heightLabel;
    QSpinBox *m_widthBox;
    QLabel *m_widthLabel;
    QSpinBox *m_heightBox;

    QPushButton *m_colorSolidButton;
    QPushButton *m_colorBlankButton;
    QPushButton *m_colorUndecidedButton;
    QPushButton *m_colorHintSolidButton;
    QPushButton *m_colorHintBlankButton;

    QLabel *m_fieldSizeLabel;
    QSpinBox *m_fieldSizeBox;

    QLabel *m_clickModeLabel;
    QComboBox *m_clickModeCombo;

    QPushButton *m_resetButton;

    QDialogButtonBox *m_buttonBox;

    void paintColorButtons();
    void sizeColorButtons(int size);
    QColor getColor(const QColor &pColor);

private slots:
    void setSolid();
    void setBlank();
    void setUndecided();
    void setHintSolid();
    void setHintBlank();
    void setFieldSize();
    void reset();
};

#endif // SETTINGSDIALOG_H
