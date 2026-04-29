#include "puzzlemodel.h"
#include "defines.h"

PuzzleModel::PuzzleModel(QObject *parent)
    : QObject(parent)
{
}

void PuzzleModel::initialize(int width, int height, const std::vector<std::size_t> &solution)
{
    m_width = width;
    m_height = height;
    m_solution = solution;
    m_status.assign(static_cast<std::size_t>(width * height), nono::STATUS_UNDECIDED);
    m_undoStack.clear();
    m_redoStack.clear();
    emit undoRedoChanged(false, false);
}

void PuzzleModel::reset()
{
    for (int i = 0; i < m_width * m_height; ++i) {
        int old = m_status[static_cast<std::size_t>(i)];
        if (old != nono::STATUS_UNDECIDED) {
            m_status[static_cast<std::size_t>(i)] = nono::STATUS_UNDECIDED;
            emit cellChanged(i, old, nono::STATUS_UNDECIDED);
        }
    }
    m_undoStack.clear();
    m_redoStack.clear();
    emit undoRedoChanged(false, false);
}

int PuzzleModel::status(int position) const
{
    if (position < 0 || position >= m_width * m_height)
        return nono::STATUS_UNDECIDED;
    return m_status[static_cast<std::size_t>(position)];
}

void PuzzleModel::setStatus(int position, int state)
{
    if (position < 0 || position >= m_width * m_height)
        return;

    std::size_t idx = static_cast<std::size_t>(position);
    int oldState = m_status[idx];
    if (oldState == state)
        return;

    addUndoStep(position, oldState);
    m_status[idx] = state;
    emit cellChanged(position, oldState, state);

    if (checkSolution()) {
        emit solutionFound();
    }
}

void PuzzleModel::setStatusDirect(int position, int state)
{
    if (position < 0 || position >= m_width * m_height)
        return;

    std::size_t idx = static_cast<std::size_t>(position);
    int oldState = m_status[idx];
    if (oldState == state)
        return;

    m_status[idx] = state;
    emit cellChanged(position, oldState, state);
}

void PuzzleModel::undo()
{
    if (m_undoStack.empty())
        return;

    CellChange change = m_undoStack.back();
    m_undoStack.pop_back();

    std::size_t idx = static_cast<std::size_t>(change.position);
    int currentState = m_status[idx];
    m_status[idx] = change.oldState;

    m_redoStack.push_back({change.position, change.oldState, currentState});

    emit cellChanged(change.position, currentState, change.oldState);
    emit undoRedoChanged(!m_undoStack.empty(), true);
}

void PuzzleModel::redo()
{
    if (m_redoStack.empty())
        return;

    CellChange change = m_redoStack.back();
    m_redoStack.pop_back();

    std::size_t idx = static_cast<std::size_t>(change.position);
    int currentState = m_status[idx];
    m_status[idx] = change.newState;

    m_undoStack.push_back({change.position, change.newState, currentState});

    emit cellChanged(change.position, currentState, change.newState);
    emit undoRedoChanged(true, !m_redoStack.empty());
}

bool PuzzleModel::canUndo() const
{
    return !m_undoStack.empty();
}

bool PuzzleModel::canRedo() const
{
    return !m_redoStack.empty();
}

bool PuzzleModel::checkSolution() const
{
    for (int row = 0; row < m_height; ++row) {
        std::size_t test = 0;
        std::size_t mask = std::size_t(1) << (m_width - 1);
        for (int col = 0; col < m_width; ++col, mask >>= 1) {
            if (m_status[static_cast<std::size_t>(row * m_width + col)] == nono::STATUS_SOLID) {
                test |= mask;
            }
        }
        if (test != m_solution[static_cast<std::size_t>(row)]) {
            return false;
        }
    }
    return true;
}

void PuzzleModel::addUndoStep(int position, int oldState)
{
    m_undoStack.push_back({position, oldState, nono::STATUS_UNDECIDED});
    m_redoStack.clear();
    emit undoRedoChanged(true, false);
}
