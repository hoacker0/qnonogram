#ifndef PUZZLE_VIEW_H
#define PUZZLE_VIEW_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include <QVector>
#include <vector>
#include <cstddef>

#include "defines.h"

class PuzzleCell : public QLabel
{
    Q_OBJECT

public:
    explicit PuzzleCell(int position, QWidget *parent = nullptr);
    int position() const { return m_position; }
    void paint(int state, const nono::PaintValues &colors, bool marked = false);

signals:
    void clicked(int position, int button);

protected:
    void mousePressEvent(QMouseEvent *e) override;

private:
    int m_position;
};

class PuzzleView : public QWidget
{
    Q_OBJECT

public:
    explicit PuzzleView(QWidget *parent = nullptr);

    void initialize(int width, int height, int fieldSize);
    void initializeWithClues(int width, int height, int fieldSize,
                             const std::vector<std::vector<std::size_t>> &xClues,
                             const std::vector<std::vector<std::size_t>> &yClues);
    void paintCell(int position, int state, bool marked = false);
    void setXClue(int index, const std::vector<std::size_t> &clue);
    void setXClueBold(int index, bool bold);
    void setYClue(int index, const std::vector<std::size_t> &clue);
    void setYClueBold(int index, bool bold);
    void setPaintValues(const nono::PaintValues &colors) { m_colors = colors; }
    void repaintAll(const std::vector<int> &status);
    int yClueWidth() const { return m_yClueWidth; }
    int xClueHeight() const;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void cellClicked(int position, int button);
    void cellHovered(int position);
    void cellReleased(int position);

protected:
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

private:
    void clearGrid();

    QGridLayout *m_grid = nullptr;
    QVector<QLabel*> m_xClueLabels;
    QVector<QLabel*> m_yClueLabels;
    QVector<PuzzleCell*> m_cells;

    nono::PaintValues m_colors;
    int m_width = 0;
    int m_height = 0;
    int m_yClueWidth = 0;

    bool m_dragging = false;
    int m_dragButton = 0;
    int m_lastDragPos = -1;
};

#endif // PUZZLE_VIEW_H
