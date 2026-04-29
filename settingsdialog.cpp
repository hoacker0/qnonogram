#include "settingsdialog.h"
#include <QColorDialog>

settingsDialog::settingsDialog(QWidget *parent, int w, int h, nono::PaintValues pVals, int cm)
    : QDialog(parent), m_paintValues(pVals)
{
    // Sizes
    m_widthBox = new QSpinBox(this);
    m_heightBox = new QSpinBox(this);
    m_widthBox->setRange(nono::MIN_PUZZLE_SIZE, nono::MAX_PUZZLE_SIZE);
    m_heightBox->setRange(nono::MIN_PUZZLE_SIZE, nono::MAX_PUZZLE_SIZE);
    m_widthBox->setValue(w);
    m_heightBox->setValue(h);
    m_heightLabel = new QLabel(tr("Default Rows"), this);
    m_widthLabel = new QLabel(tr("Columns"), this);

    QHBoxLayout *sizeBoxLayout = new QHBoxLayout;
    sizeBoxLayout->addWidget(m_heightLabel);
    sizeBoxLayout->addWidget(m_heightBox);
    sizeBoxLayout->addWidget(m_widthLabel);
    sizeBoxLayout->addWidget(m_widthBox);

    // Click mode
    m_clickModeLabel = new QLabel(tr("Click mode"), this);
    m_clickModeCombo = new QComboBox(this);
    m_clickModeCombo->addItem(tr("left and right click"));
    m_clickModeCombo->addItem(tr("left click or tap"));
    m_clickModeCombo->setCurrentIndex(cm);

    QHBoxLayout *clickModeLayout = new QHBoxLayout;
    clickModeLayout->addWidget(m_clickModeLabel);
    clickModeLayout->addWidget(m_clickModeCombo);

    // Field size
    m_fieldSizeBox = new QSpinBox(this);
    m_fieldSizeBox->setRange(15, 40);
    m_fieldSizeBox->setValue(m_paintValues.fieldSize);
    m_fieldSizeLabel = new QLabel(tr("Puzzle field size: "), this);
    connect(m_fieldSizeBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &settingsDialog::setFieldSize);

    // Color buttons
    m_colorSolidButton = new QPushButton(this);
    connect(m_colorSolidButton, &QPushButton::released, this, &settingsDialog::setSolid);

    m_colorBlankButton = new QPushButton(this);
    connect(m_colorBlankButton, &QPushButton::released, this, &settingsDialog::setBlank);

    m_colorUndecidedButton = new QPushButton(this);
    connect(m_colorUndecidedButton, &QPushButton::released, this, &settingsDialog::setUndecided);

    m_colorHintSolidButton = new QPushButton(this);
    connect(m_colorHintSolidButton, &QPushButton::released, this, &settingsDialog::setHintSolid);

    m_colorHintBlankButton = new QPushButton(this);
    connect(m_colorHintBlankButton, &QPushButton::released, this, &settingsDialog::setHintBlank);

    sizeColorButtons(m_paintValues.fieldSize);
    paintColorButtons();

    int row = 0;
    QGridLayout *optionsGrid = new QGridLayout;
    optionsGrid->addWidget(m_fieldSizeLabel, row, 0, 1, 1);
    optionsGrid->addWidget(m_fieldSizeBox, row++, 1, 1, 1);
    optionsGrid->addWidget(new QLabel(tr("\"Solid\" color"), this), row, 0, 1, 1);
    optionsGrid->addWidget(m_colorSolidButton, row++, 1, 1, 1);
    optionsGrid->addWidget(new QLabel(tr("\"Blank\" mark color"), this), row, 0, 1, 1);
    optionsGrid->addWidget(m_colorBlankButton, row++, 1, 1, 1);
    optionsGrid->addWidget(new QLabel(tr("Undecided field color"), this), row, 0, 1, 1);
    optionsGrid->addWidget(m_colorUndecidedButton, row++, 1, 1, 1);
    optionsGrid->addWidget(new QLabel(tr("Hint \"Solid\" color"), this), row, 0, 1, 1);
    optionsGrid->addWidget(m_colorHintSolidButton, row++, 1, 1, 1);
    optionsGrid->addWidget(new QLabel(tr("Hint \"Blank\" color"), this), row, 0, 1, 1);
    optionsGrid->addWidget(m_colorHintBlankButton, row++, 1, 1, 1);

    // Reset button
    m_resetButton = new QPushButton(tr("Reset to defaults"), this);
    connect(m_resetButton, &QPushButton::released, this, &settingsDialog::reset);

    // Buttonbox
    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    // Assemble layout
    QVBoxLayout *dialogLayout = new QVBoxLayout;
    dialogLayout->addLayout(sizeBoxLayout);
    dialogLayout->addLayout(optionsGrid);
    dialogLayout->addLayout(clickModeLayout);
    dialogLayout->addWidget(m_resetButton);
    dialogLayout->addWidget(m_buttonBox);

    setLayout(dialogLayout);
    setWindowTitle(tr("Settings"));
}

void settingsDialog::sizeColorButtons(int size)
{
    m_colorSolidButton->setMinimumSize(size, size);
    m_colorSolidButton->setMaximumSize(size, size);
    m_colorBlankButton->setMinimumSize(size, size);
    m_colorBlankButton->setMaximumSize(size, size);
    m_colorUndecidedButton->setMinimumSize(size, size);
    m_colorUndecidedButton->setMaximumSize(size, size);
    m_colorHintSolidButton->setMinimumSize(size, size);
    m_colorHintSolidButton->setMaximumSize(size, size);
    m_colorHintBlankButton->setMinimumSize(size, size);
    m_colorHintBlankButton->setMaximumSize(size, size);
}

void settingsDialog::paintColorButtons()
{
    m_colorSolidButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.solid.red()).arg(m_paintValues.solid.green()).arg(m_paintValues.solid.blue()));
    m_colorBlankButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3);")
        .arg(m_paintValues.blank.red()).arg(m_paintValues.blank.green()).arg(m_paintValues.blank.blue()));
    m_colorBlankButton->setText("X");
    m_colorUndecidedButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.undecided.red()).arg(m_paintValues.undecided.green()).arg(m_paintValues.undecided.blue()));
    m_colorHintSolidButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.hintSolid.red()).arg(m_paintValues.hintSolid.green()).arg(m_paintValues.hintSolid.blue()));
    m_colorHintBlankButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.hintBlank.red()).arg(m_paintValues.hintBlank.green()).arg(m_paintValues.hintBlank.blue()));
}

QColor settingsDialog::getColor(const QColor &pColor)
{
    QColor color = QColorDialog::getColor(pColor, this);
    return color.isValid() ? color : pColor;
}

void settingsDialog::setSolid()
{
    m_paintValues.solid = getColor(m_paintValues.solid);
    m_colorSolidButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.solid.red()).arg(m_paintValues.solid.green()).arg(m_paintValues.solid.blue()));
}

void settingsDialog::setBlank()
{
    m_paintValues.blank = getColor(m_paintValues.blank);
    m_colorBlankButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.blank.red()).arg(m_paintValues.blank.green()).arg(m_paintValues.blank.blue()));
}

void settingsDialog::setUndecided()
{
    m_paintValues.undecided = getColor(m_paintValues.undecided);
    m_colorUndecidedButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.undecided.red()).arg(m_paintValues.undecided.green()).arg(m_paintValues.undecided.blue()));
}

void settingsDialog::setHintSolid()
{
    m_paintValues.hintSolid = getColor(m_paintValues.hintSolid);
    m_colorHintSolidButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.hintSolid.red()).arg(m_paintValues.hintSolid.green()).arg(m_paintValues.hintSolid.blue()));
}

void settingsDialog::setHintBlank()
{
    m_paintValues.hintBlank = getColor(m_paintValues.hintBlank);
    m_colorHintBlankButton->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.hintBlank.red()).arg(m_paintValues.hintBlank.green()).arg(m_paintValues.hintBlank.blue()));
}

void settingsDialog::setFieldSize()
{
    m_paintValues.fieldSize = m_fieldSizeBox->value();
    sizeColorButtons(m_paintValues.fieldSize);
}

void settingsDialog::setClickMode(int cm)
{
    m_clickModeCombo->setCurrentIndex(cm);
}

int settingsDialog::getClickMode() const
{
    return m_clickModeCombo->currentIndex();
}

void settingsDialog::reset()
{
    m_widthBox->setValue(nono::DEFAULT_PUZZLE_SIZE);
    m_heightBox->setValue(nono::DEFAULT_PUZZLE_SIZE);

    m_paintValues.solid = nono::COLOR_SOLID;
    m_paintValues.blank = nono::COLOR_BLANK;
    m_paintValues.undecided = nono::COLOR_UNDECIDED;
    m_paintValues.hintSolid = nono::COLOR_HINT_SOLID;
    m_paintValues.hintBlank = nono::COLOR_HINT_BLANK;

    m_fieldSizeBox->setValue(nono::DEFAULT_FIELD_SIZE);

    paintColorButtons();
}

int settingsDialog::sWidth() const { return m_widthBox->value(); }
int settingsDialog::sHeight() const { return m_heightBox->value(); }
