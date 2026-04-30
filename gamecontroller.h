#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <QObject>
#include <vector>
#include <cstddef>

#include "puzzlemodel.h"
#include "puzzleview.h"
#include "defines.h"

class GameController : public QObject
{
    Q_OBJECT

public:
    explicit GameController(QWidget *parent = nullptr);

    void newGame(int width, int height,
                 const std::vector<std::size_t> &solution,
                 const std::vector<std::vector<std::size_t>> &xClues,
                 const std::vector<std::vector<std::size_t>> &yClues);
    void setClickMode(int mode) { m_clickMode = mode; }
    void setClickStatus(int status) { m_currentStatus = status; }
    void setPaintValues(const nono::PaintValues &colors);

    PuzzleView *view() const { return m_view; }
    bool isRunning() const { return m_running; }
    void restart();
    void undo();
    void redo();
    void showSolution();
    void hideSolution();

signals:
    void solved();
    void undoRedoChanged(bool canUndo, bool canRedo);

public slots:
    void onCellClicked(int position, int button);
    void onCellHovered(int position);
    void onCellReleased(int position);

private:
    void markPosition(int x, int y, int mark);
    void paintCell(int position, int state, int mark = 0);

    PuzzleModel *m_model;
    PuzzleView *m_view;
    nono::PaintValues m_colors;

    int m_clickMode = nono::CLICK_MODE_LEFT_RIGHT;
    int m_currentStatus = nono::STATUS_SOLID;
    bool m_firstClick = true;
    bool m_running = false;
    bool m_solutionShown = false;
    int m_lastMousePos = -1;
    int m_width = 0;
    int m_height = 0;
    std::vector<std::size_t> m_solution;
};

#endif // GAME_CONTROLLER_H
