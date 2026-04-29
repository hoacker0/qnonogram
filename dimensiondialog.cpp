#include "dimensiondialog.h"

DimensionDialog::DimensionDialog(QWidget *parent, int w, int h)
    : QDialog(parent)
{
    m_widthBox = new QSpinBox(this);
    m_heightBox = new QSpinBox(this);
    m_widthBox->setRange(nono::MIN_PUZZLE_SIZE, nono::MAX_PUZZLE_SIZE);
    m_heightBox->setRange(nono::MIN_PUZZLE_SIZE, nono::MAX_PUZZLE_SIZE);
    m_widthBox->setValue(w);
    m_heightBox->setValue(h);

    auto *heightLabel = new QLabel(tr("Rows"), this);
    auto *widthLabel = new QLabel(tr("Columns"), this);

    auto *sizeBoxLayout = new QHBoxLayout;
    sizeBoxLayout->addWidget(heightLabel);
    sizeBoxLayout->addWidget(m_heightBox);
    sizeBoxLayout->addWidget(widthLabel);
    sizeBoxLayout->addWidget(m_widthBox);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);

    auto *dialogLayout = new QVBoxLayout;
    dialogLayout->addLayout(sizeBoxLayout);
    dialogLayout->addWidget(buttonBox);

    setLayout(dialogLayout);
    setWindowTitle(tr("Puzzle dimensions"));
}
