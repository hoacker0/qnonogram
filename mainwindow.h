#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QLayout>
#include <QPushButton>

#include "gamecontroller.h"
#include "defines.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void keyPressEvent(QKeyEvent *event) override;

private:
    QMenu *m_gameMenu;
    QMenu *m_helpMenu;
    QAction *m_newAction;
    QAction *m_restartAction;
    QAction *m_settingsAction;
    QAction *m_quitAction;
    QAction *m_helpAction;
    QAction *m_aboutAction;

    QVBoxLayout *m_mainLayout;
    QHBoxLayout *m_top;
    QPushButton *m_undoButton;
    QPushButton *m_redoButton;
    QPushButton *m_toggleSolutionButton;

    QPushButton *m_paintSolid;
    QPushButton *m_paintEmpty;
    QPushButton *m_paintUndecided;

    GameController *m_controller;
    int m_gameWidth = nono::DEFAULT_PUZZLE_SIZE;
    int m_gameHeight = nono::DEFAULT_PUZZLE_SIZE;
    int m_defaultWidth = nono::DEFAULT_PUZZLE_SIZE;
    int m_defaultHeight = nono::DEFAULT_PUZZLE_SIZE;
    int m_clickMode = nono::CLICK_MODE_LEFT_RIGHT;
    bool m_solutionShown = false;

    nono::PaintValues m_paintValues;

    void showStateSelectors(bool show);
    void createMenu();
    void createLayout();
    void loadSettings();
    void saveSettings();
    void fitWindowToGrid();

private slots:
    void solved();
    void updateUndoRedo(bool canUndo, bool canRedo);
    void undo();
    void redo();
    void toggleSolution();
    void newGame();
    void restartGame();
    void settings();
    void quit();
    void help();
    void about();
    void setClickSolid();
    void setClickEmpty();
    void setClickUndecided();
};

#endif // MAINWINDOW_H
