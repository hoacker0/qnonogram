#ifndef PUZZLE_MODEL_H
#define PUZZLE_MODEL_H

#include <QObject>
#include <vector>
#include <cstddef>

struct CellChange {
    int position;
    int oldState;
    int newState;
};

class PuzzleModel : public QObject
{
    Q_OBJECT

public:
    explicit PuzzleModel(QObject *parent = nullptr);

    void initialize(int width, int height, const std::vector<std::size_t> &solution);
    void reset();

    int status(int position) const;
    void setStatus(int position, int state);
    void setStatusDirect(int position, int state);

    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;

    int width() const { return m_width; }
    int height() const { return m_height; }
    const std::vector<std::size_t> &solution() const { return m_solution; }

    bool checkSolution() const;

signals:
    void cellChanged(int position, int oldState, int newState);
    void solutionFound();
    void undoRedoChanged(bool canUndo, bool canRedo);

private:
    void addUndoStep(int position, int oldState);
    void clearRedoStack();

    int m_width = 0;
    int m_height = 0;
    std::vector<int> m_status;
    std::vector<std::size_t> m_solution;

    std::vector<CellChange> m_undoStack;
    std::vector<CellChange> m_redoStack;
};

#endif // PUZZLE_MODEL_H
