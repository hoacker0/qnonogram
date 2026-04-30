#include "gamecontroller.h"
#include <QMouseEvent>
#include <algorithm>

GameController::GameController(QWidget *parent)
    : QObject(parent),
      m_model(new PuzzleModel(this)),
      m_view(new PuzzleView(parent))
{
    connect(m_model, &PuzzleModel::cellChanged, this, [this](int pos, int oldS, int newS) {
        (void)oldS;
        if (pos >= 0) paintCell(pos, newS);
    });
    connect(m_model, &PuzzleModel::solutionFound, this, [this]() {
        m_running = false;
        emit solved();
    });
    connect(m_model, &PuzzleModel::undoRedoChanged, this, &GameController::undoRedoChanged);
    connect(m_view, &PuzzleView::cellClicked, this, &GameController::onCellClicked);
    connect(m_view, &PuzzleView::cellHovered, this, &GameController::onCellHovered);
    connect(m_view, &PuzzleView::cellReleased, this, &GameController::onCellReleased);
}

void GameController::newGame(int width, int height,
                             const std::vector<std::size_t> &solution,
                             const std::vector<std::vector<std::size_t>> &xClues,
                             const std::vector<std::vector<std::size_t>> &yClues)
{
    m_width = width;
    m_height = height;
    m_solution = solution;
    m_lastMousePos = -1;
    m_firstClick = true;
    m_solutionShown = false;
    m_running = true;

    m_model->initialize(width, height, solution);
    m_view->initializeWithClues(width, height, m_colors.fieldSize, xClues, yClues);

    // Paint all cells as undecided
    for (int i = 0; i < width * height; ++i)
        paintCell(i, nono::STATUS_UNDECIDED);
}

void GameController::setPaintValues(const nono::PaintValues &colors)
{
    m_colors = colors;
    m_view->setPaintValues(colors);
    if (m_running) {
        for (int i = 0; i < m_width * m_height; ++i)
            paintCell(i, m_model->status(i));
    }
}

void GameController::restart()
{
    m_model->reset();
    m_firstClick = true;
    m_running = true;
}

void GameController::undo()
{
    if (!m_running) return;
    m_model->undo();
}

void GameController::redo()
{
    if (!m_running) return;
    m_model->redo();
}

void GameController::showSolution()
{
    m_solutionShown = true;
    for (int row = 0; row < m_height; ++row) {
        std::size_t mask = std::size_t(1) << (m_width - 1);
        for (int col = 0; col < m_width; ++col, mask >>= 1) {
            int pos = row * m_width + col;
            int st = m_model->status(pos);
            bool isSolSolid = (m_solution[row] & mask) != 0;
            if (st == nono::STATUS_SOLID && !isSolSolid) {
                paintCell(pos, nono::STATUS_HINT_BLANK);
            } else if (st != nono::STATUS_SOLID && isSolSolid) {
                paintCell(pos, nono::STATUS_HINT_SOLID);
            } else {
                paintCell(pos, st);
            }
        }
    }
}

void GameController::hideSolution()
{
    m_solutionShown = false;
    for (int i = 0; i < m_width * m_height; ++i)
        paintCell(i, m_model->status(i));
}

void GameController::onCellClicked(int position, int button)
{
    if (!m_running) return;
    if (position < 0 || position >= m_width * m_height) return;

    if (m_clickMode == nono::CLICK_MODE_LEFT_RIGHT) {
        if (m_firstClick) {
            if (button == Qt::LeftButton) {
                m_currentStatus = (m_model->status(position) == nono::STATUS_SOLID)
                                      ? nono::STATUS_UNDECIDED : nono::STATUS_SOLID;
            } else {
                m_currentStatus = (m_model->status(position) == nono::STATUS_BLANK)
                                      ? nono::STATUS_UNDECIDED : nono::STATUS_BLANK;
            }
            m_firstClick = false;
        }
        m_model->setStatus(position, m_currentStatus);
    } else {
        m_model->setStatus(position, m_currentStatus);
    }
}

void GameController::onCellHovered(int position)
{
    if (m_lastMousePos != position) {
        if (m_lastMousePos >= 0)
            markPosition(m_lastMousePos % m_width, m_lastMousePos / m_width, 0);
        if (position >= 0 && position < m_width * m_height)
            markPosition(position % m_width, position / m_width, 1);
        m_lastMousePos = position;
    }
}

void GameController::onCellReleased(int position)
{
    (void)position;
    m_firstClick = true;
    if (m_lastMousePos >= 0)
        markPosition(m_lastMousePos % m_width, m_lastMousePos / m_width, 0);
    m_lastMousePos = -1;
}

void GameController::markPosition(int x, int y, int mark)
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;
    for (int i = 0; i < m_height; ++i)
        paintCell(x + i * m_width, m_model->status(x + i * m_width), mark);
    for (int i = 0; i < m_width; ++i)
        paintCell(y * m_width + i, m_model->status(y * m_width + i), mark);
    m_view->setYClueBold(y, mark != 0);
    m_view->setXClueBold(x, mark != 0);
}

void GameController::paintCell(int position, int state, int mark)
{
    m_view->paintCell(position, state, mark != 0);
}
