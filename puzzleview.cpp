#include "puzzleview.h"
#include <QMouseEvent>
#include <QFontMetrics>
#include <QApplication>

PuzzleCell::PuzzleCell(int position, QWidget *parent)
    : QLabel(parent), m_position(position)
{
    setFrameStyle(QFrame::Box | QFrame::Plain);
    setLineWidth(1);
    setMouseTracking(true);
    setAlignment(Qt::AlignCenter);
}

void PuzzleCell::paint(int state, const nono::PaintValues &colors, bool marked)
{
    QColor c;
    QString text;
    switch (state) {
    case nono::STATUS_UNDECIDED:
        c = colors.undecided;
        text = "";
        break;
    case nono::STATUS_SOLID:
        c = colors.solid;
        text = "";
        break;
    case nono::STATUS_BLANK:
        c = colors.blank;
        text = "X";
        break;
    case nono::STATUS_HINT_BLANK:
        c = colors.hintBlank;
        text = "";
        break;
    case nono::STATUS_HINT_SOLID:
        c = colors.hintSolid;
        text = "";
        break;
    default:
        c = colors.undecided;
    }

    if (marked && state < nono::STATUS_HINT_BLANK) {
        c = c.darker(108);
    }

    setStyleSheet(QString("background-color: rgb(%1,%2,%3)").arg(c.red()).arg(c.green()).arg(c.blue()));
    setText(text);
    setMinimumSize(colors.fieldSize, colors.fieldSize);
    setMaximumSize(colors.fieldSize, colors.fieldSize);
}

void PuzzleCell::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton || e->button() == Qt::RightButton)
        emit clicked(m_position, e->button());
}

// --- PuzzleView ---

PuzzleView::PuzzleView(QWidget *parent)
    : QWidget(parent), m_dragging(false), m_dragButton(0), m_lastDragPos(-1)
{
    m_grid = new QGridLayout(this);
    m_grid->setSpacing(0);
    m_grid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_colors = nono::PaintValues{};
    setMouseTracking(true);
}

void PuzzleView::initialize(int width, int height, int fieldSize)
{
    m_width = width;
    m_height = height;
    m_colors.fieldSize = fieldSize;
    m_dragging = false;
    m_lastDragPos = -1;
    clearGrid();

    // X clue labels (top)
    int spacerX = 0;
    for (int i = 0; i < width; ++i) {
        QLabel *label = new QLabel();
        label->setAlignment(Qt::AlignCenter | Qt::AlignBottom);
        m_xClueLabels.append(label);
        if (i > 0 && i % 5 == 0) {
            ++spacerX;
            m_grid->setColumnMinimumWidth(i + spacerX, 2);
        }
        m_grid->addWidget(label, 0, i + spacerX + 1);
    }

    // Y clue labels (left)
    int spacerY = 0;
    QFontMetrics fm(font());
    m_yClueWidth = fm.horizontalAdvance("99  ") + 8;
    for (int i = 0; i < height; ++i) {
        QLabel *label = new QLabel();
        label->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        label->setMinimumSize(m_yClueWidth, fieldSize);
        if (i > 0 && i % 5 == 0) {
            ++spacerY;
            m_grid->setRowMinimumHeight(i + spacerY, 2);
        }
        m_grid->addWidget(label, i + spacerY + 1, 0);
        m_yClueLabels.append(label);
    }
    m_grid->setColumnMinimumWidth(0, m_yClueWidth);

    // Cells
    spacerY = 0;
    for (int i = 0; i < height; ++i) {
        if (i > 0 && i % 5 == 0) ++spacerY;
        int spacerXCells = 0;
        for (int j = 0; j < width; ++j) {
            if (j > 0 && j % 5 == 0) ++spacerXCells;
            int pos = i * width + j;
            PuzzleCell *cell = new PuzzleCell(pos, this);
            connect(cell, &PuzzleCell::clicked, this, [this](int pos, int btn) {
                m_dragging = true;
                m_dragButton = btn;
                m_lastDragPos = pos;
                grabMouse();
                emit cellClicked(pos, btn);
            });
            m_cells.append(cell);
            m_grid->addWidget(cell, i + spacerY + 1, j + spacerXCells + 1);
        }
    }
}

void PuzzleView::clearGrid()
{
    for (auto *c : m_cells) delete c;
    m_cells.clear();
    for (auto *l : m_xClueLabels) delete l;
    m_xClueLabels.clear();
    for (auto *l : m_yClueLabels) delete l;
    m_yClueLabels.clear();
}

void PuzzleView::mouseMoveEvent(QMouseEvent *e)
{
    if (!m_dragging) {
        QWidget *child = childAt(e->pos());
        if (auto *cell = qobject_cast<PuzzleCell*>(child)) {
            emit cellHovered(cell->position());
        }
        return;
    }

    QPoint globalPos = mapToGlobal(e->pos());
    QWidget *w = QApplication::widgetAt(globalPos);
    PuzzleCell *cell = nullptr;
    while (w) {
        cell = qobject_cast<PuzzleCell*>(w);
        if (cell) break;
        w = w->parentWidget();
    }

    if (cell) {
        int pos = cell->position();
        if (pos != m_lastDragPos) {
            m_lastDragPos = pos;
            emit cellClicked(pos, m_dragButton);
        }
    }
    e->accept();
}

void PuzzleView::mouseReleaseEvent(QMouseEvent *)
{
    if (m_dragging) {
        releaseMouse();
        emit cellReleased(m_lastDragPos);
        m_dragging = false;
        m_dragButton = 0;
    }
}

void PuzzleView::paintCell(int position, int state, bool marked)
{
    if (position >= 0 && position < m_cells.size())
        m_cells[position]->paint(state, m_colors, marked);
}

void PuzzleView::repaintAll(const std::vector<int> &status)
{
    for (int i = 0; i < m_width * m_height && i < m_cells.size(); ++i) {
        int s = (i < static_cast<int>(status.size())) ? status[i] : nono::STATUS_UNDECIDED;
        m_cells[i]->paint(s, m_colors, false);
    }
}

void PuzzleView::setXClue(int index, const std::vector<std::size_t> &clue)
{
    if (index < 0 || index >= m_xClueLabels.size()) return;
    QString str;
    for (size_t i = 0; i < clue.size(); ++i) {
        str.append(QString::number(clue[i]));
        if (i + 1 < clue.size()) str.append("\n");
    }
    m_xClueLabels[index]->setText(str);
}

void PuzzleView::setXClueBold(int index, bool bold)
{
    if (index < 0 || index >= m_xClueLabels.size()) return;
    QFont f = font();
    f.setBold(bold);
    m_xClueLabels[index]->setFont(f);
}

void PuzzleView::setYClue(int index, const std::vector<std::size_t> &clue)
{
    if (index < 0 || index >= m_yClueLabels.size()) return;
    QString str;
    for (std::size_t v : clue) {
        str.append(QString::number(v));
        str.append("  ");
    }
    m_yClueLabels[index]->setText(str);
}

void PuzzleView::setYClueBold(int index, bool bold)
{
    if (index < 0 || index >= m_yClueLabels.size()) return;
    QFont f = font();
    f.setBold(bold);
    m_yClueLabels[index]->setFont(f);
}

QSize PuzzleView::sizeHint() const
{
    int spacerW = m_width / 5;
    int spacerH = m_height / 5;
    int w = m_yClueWidth + m_width * m_colors.fieldSize + spacerW * 2;
    int h = m_height * m_colors.fieldSize + spacerH * 2 + 60;
    return QSize(w, h);
}
