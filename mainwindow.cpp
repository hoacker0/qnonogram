#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QSettings>
#include <QScreen>
#include <QKeyEvent>
#include <QFontMetrics>
#include "dimensiondialog.h"
#include "settingsdialog.h"
#include "nonoengine.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    loadSettings();

    m_controller = new GameController(this);
    connect(m_controller, &GameController::solved, this, &MainWindow::solved);
    connect(m_controller, &GameController::undoRedoChanged, this, &MainWindow::updateUndoRedo);

    m_controller->setPaintValues(m_paintValues);
    m_controller->setClickMode(m_clickMode);

    QWidget *central = new QWidget;
    setCentralWidget(central);

    createMenu();
    createLayout();
    central->setLayout(m_mainLayout);

    m_restartAction->setEnabled(false);
    m_solutionShown = false;
}

void MainWindow::loadSettings()
{
    QSettings settings;

    m_defaultWidth = settings.value("width", nono::DEFAULT_PUZZLE_SIZE).toInt();
    m_defaultHeight = settings.value("height", nono::DEFAULT_PUZZLE_SIZE).toInt();

    if (m_defaultWidth < nono::MIN_PUZZLE_SIZE || m_defaultWidth > nono::MAX_PUZZLE_SIZE)
        m_defaultWidth = nono::DEFAULT_PUZZLE_SIZE;
    if (m_defaultHeight < nono::MIN_PUZZLE_SIZE || m_defaultHeight > nono::MAX_PUZZLE_SIZE)
        m_defaultHeight = nono::DEFAULT_PUZZLE_SIZE;

    m_gameWidth = m_defaultWidth;
    m_gameHeight = m_defaultHeight;
    m_clickMode = settings.value("clickMode", nono::CLICK_MODE_LEFT_RIGHT).toInt();

    m_paintValues.solid = settings.value("color solid", nono::COLOR_SOLID).value<QColor>();
    m_paintValues.blank = settings.value("color blank", nono::COLOR_BLANK).value<QColor>();
    m_paintValues.undecided = settings.value("color undecided", nono::COLOR_UNDECIDED).value<QColor>();
    m_paintValues.hintSolid = settings.value("color hint solid", nono::COLOR_HINT_SOLID).value<QColor>();
    m_paintValues.hintBlank = settings.value("color hint blank", nono::COLOR_HINT_BLANK).value<QColor>();
    m_paintValues.fieldSize = settings.value("field size", nono::DEFAULT_FIELD_SIZE).toInt();
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue("width", m_defaultWidth);
    settings.setValue("height", m_defaultHeight);
    settings.setValue("clickMode", m_clickMode);
    settings.setValue("color solid", m_paintValues.solid);
    settings.setValue("color blank", m_paintValues.blank);
    settings.setValue("color undecided", m_paintValues.undecided);
    settings.setValue("color hint solid", m_paintValues.hintSolid);
    settings.setValue("color hint blank", m_paintValues.hintBlank);
    settings.setValue("field size", m_paintValues.fieldSize);
}

void MainWindow::createMenu()
{
    m_gameMenu = menuBar()->addMenu(tr("&Game"));

    m_newAction = new QAction(tr("&New game"), this);
    connect(m_newAction, &QAction::triggered, this, &MainWindow::newGame);
    m_gameMenu->addAction(m_newAction);

    m_restartAction = new QAction(tr("&Restart game"), this);
    connect(m_restartAction, &QAction::triggered, this, &MainWindow::restartGame);
    m_gameMenu->addAction(m_restartAction);

    m_settingsAction = new QAction(tr("&Settings"), this);
    connect(m_settingsAction, &QAction::triggered, this, &MainWindow::settings);
    m_gameMenu->addAction(m_settingsAction);

    m_quitAction = new QAction(tr("&Quit"), this);
    connect(m_quitAction, &QAction::triggered, this, &MainWindow::quit);
    m_gameMenu->addAction(m_quitAction);

    m_helpMenu = menuBar()->addMenu(tr("&Help"));

    m_helpAction = new QAction(tr("&Help"), this);
    connect(m_helpAction, &QAction::triggered, this, &MainWindow::help);
    m_helpMenu->addAction(m_helpAction);

    m_aboutAction = new QAction(tr("&About"), this);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::about);
    m_helpMenu->addAction(m_aboutAction);
}

void MainWindow::showStateSelectors(bool show)
{
    m_paintSolid->setVisible(show);
    m_paintEmpty->setVisible(show);
    m_paintUndecided->setVisible(show);
}

void MainWindow::createLayout()
{
    m_mainLayout = new QVBoxLayout;

    m_undoButton = new QPushButton(this);
    m_undoButton->setIcon(QIcon(":/undo.png"));
    m_redoButton = new QPushButton(this);
    m_redoButton->setIcon(QIcon(":/redo.png"));
    m_undoButton->setEnabled(false);
    m_redoButton->setEnabled(false);

    m_toggleSolutionButton = new QPushButton(tr("Show solution"), this);
    m_toggleSolutionButton->setEnabled(false);

    m_top = new QHBoxLayout();
    m_top->setAlignment(Qt::AlignLeft);
    m_top->addWidget(m_undoButton);
    connect(m_undoButton, &QPushButton::released, this, &MainWindow::undo);
    m_top->addWidget(m_redoButton);
    connect(m_redoButton, &QPushButton::released, this, &MainWindow::redo);
    m_top->addWidget(m_toggleSolutionButton);
    connect(m_toggleSolutionButton, &QPushButton::released, this, &MainWindow::toggleSolution);

    m_paintSolid = new QPushButton(this);
    m_paintSolid->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.solid.red()).arg(m_paintValues.solid.green()).arg(m_paintValues.solid.blue()));
    int selectSize = static_cast<int>(nono::STATE_SELECT_FACTOR * m_paintValues.fieldSize);
    m_paintSolid->setMinimumSize(selectSize, selectSize);
    m_paintSolid->setMaximumSize(selectSize, selectSize);
    connect(m_paintSolid, &QPushButton::released, this, &MainWindow::setClickSolid);

    m_paintEmpty = new QPushButton(this);
    m_paintEmpty->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.blank.red()).arg(m_paintValues.blank.green()).arg(m_paintValues.blank.blue()));
    m_paintEmpty->setText("X");
    m_paintEmpty->setMinimumSize(selectSize, selectSize);
    m_paintEmpty->setMaximumSize(selectSize, selectSize);
    connect(m_paintEmpty, &QPushButton::released, this, &MainWindow::setClickEmpty);

    m_paintUndecided = new QPushButton(this);
    m_paintUndecided->setStyleSheet(QString("background-color: rgb(%1,%2,%3)")
        .arg(m_paintValues.undecided.red()).arg(m_paintValues.undecided.green()).arg(m_paintValues.undecided.blue()));
    m_paintUndecided->setMinimumSize(selectSize, selectSize);
    m_paintUndecided->setMaximumSize(selectSize, selectSize);
    connect(m_paintUndecided, &QPushButton::released, this, &MainWindow::setClickUndecided);

    m_top->addSpacerItem(new QSpacerItem(30, 0, QSizePolicy::Fixed, QSizePolicy::Ignored));
    m_top->addWidget(m_paintSolid);
    m_top->addSpacerItem(new QSpacerItem(10, 0, QSizePolicy::Fixed, QSizePolicy::Ignored));
    m_top->addWidget(m_paintEmpty);
    m_top->addSpacerItem(new QSpacerItem(10, 0, QSizePolicy::Fixed, QSizePolicy::Ignored));
    m_top->addWidget(m_paintUndecided);

    if (m_clickMode == nono::CLICK_MODE_LEFT_RIGHT) {
        showStateSelectors(false);
    }

    m_mainLayout->addLayout(m_top);
    m_mainLayout->addWidget(m_controller->view());
}

void MainWindow::fitWindowToGrid()
{
    int spacerCols = m_gameWidth / 5;
    int spacerRows = m_gameHeight / 5;
    int fieldSize = m_paintValues.fieldSize;

    QFontMetrics fm(font());
    int yClueW = fm.horizontalAdvance("99  ") + 8;
    int gridW = yClueW + m_gameWidth * fieldSize + spacerCols * 2 + 20;
    int gridH = m_gameHeight * fieldSize + spacerRows * 2 + 60;

    m_controller->view()->setMinimumSize(gridW, gridH);

    QApplication::processEvents();

    QSize avail = this->screen()->availableSize();
    int desiredW = gridW + 20;
    int desiredH = gridH + m_top->sizeHint().height() + menuBar()->height() + 40;
    if (desiredW > avail.width()) desiredW = avail.width();
    if (desiredH > avail.height()) desiredH = avail.height();

    resize(desiredW, desiredH);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if ((event->modifiers() & Qt::ControlModifier) && (event->modifiers() & Qt::ShiftModifier)
        && (event->key() == Qt::Key_Z)) {
        redo();
        return;
    }
    if ((event->modifiers() & Qt::ControlModifier) && (event->key() == Qt::Key_Z)) {
        undo();
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::solved()
{
    m_toggleSolutionButton->setEnabled(false);
    QMessageBox mb;
    mb.setWindowTitle(tr("Well done"));
    mb.setText(tr("You have solved the puzzle!"));
    mb.exec();
}

void MainWindow::updateUndoRedo(bool canUndo, bool canRedo)
{
    m_undoButton->setEnabled(canUndo);
    m_redoButton->setEnabled(canRedo);
}

void MainWindow::undo()
{
    m_controller->undo();
}

void MainWindow::redo()
{
    m_controller->redo();
}

void MainWindow::setClickSolid()
{
    m_controller->setClickStatus(nono::STATUS_SOLID);
}

void MainWindow::setClickEmpty()
{
    m_controller->setClickStatus(nono::STATUS_BLANK);
}

void MainWindow::setClickUndecided()
{
    m_controller->setClickStatus(nono::STATUS_UNDECIDED);
}

void MainWindow::toggleSolution()
{
    if (m_solutionShown) {
        m_controller->hideSolution();
        m_toggleSolutionButton->setText(tr("Show solution"));
    } else {
        m_controller->showSolution();
        m_toggleSolutionButton->setText(tr("Hide solution"));
    }
    m_solutionShown = !m_solutionShown;
}

void MainWindow::newGame()
{
    if (m_controller->isRunning()) {
        QMessageBox msgBox;
        msgBox.setText(tr("A game is running. Quit game and start new?"));
        msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        if (msgBox.exec() == QMessageBox::Cancel)
            return;
    }

    DimensionDialog dimDialog(this, m_gameWidth, m_gameHeight);
    dimDialog.exec();

    m_gameWidth = dimDialog.pWidth();
    m_gameHeight = dimDialog.pHeight();

    QApplication::setOverrideCursor(Qt::WaitCursor);

    nonoengine engine(m_gameWidth, m_gameHeight);
    m_controller->newGame(m_gameWidth, m_gameHeight, engine.field());

    auto *view = m_controller->view();
    const auto &xAxis = engine.xAxis();
    const auto &yAxis = engine.yAxis();
    for (int i = 0; i < m_gameWidth; ++i)
        view->setXClue(i, xAxis[i]);
    for (int i = 0; i < m_gameHeight; ++i)
        view->setYClue(i, yAxis[i]);

    QApplication::restoreOverrideCursor();

    m_restartAction->setEnabled(true);
    m_toggleSolutionButton->setEnabled(true);
    m_toggleSolutionButton->setText(tr("Show solution"));

    fitWindowToGrid();
}

void MainWindow::restartGame()
{
    QMessageBox msgBox;
    msgBox.setText(tr("Restart game?"));
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Cancel);
    if (msgBox.exec() == QMessageBox::Ok) {
        m_controller->restart();
    }
}

void MainWindow::settings()
{
    settingsDialog setDialog(this, m_defaultWidth, m_defaultHeight, m_paintValues, m_clickMode);
    if (setDialog.exec() == QDialog::Accepted) {
        m_defaultWidth = setDialog.sWidth();
        m_defaultHeight = setDialog.sHeight();
        m_clickMode = setDialog.getClickMode();
        m_paintValues = setDialog.sPaintValues();
        saveSettings();
        m_controller->setPaintValues(m_paintValues);
        m_controller->setClickMode(m_clickMode);
        showStateSelectors(m_clickMode != nono::CLICK_MODE_LEFT_RIGHT);
    }
}

void MainWindow::quit()
{
    if (m_controller->isRunning()) {
        QMessageBox msgBox;
        msgBox.setText(tr("A game is running. Quit anyway?"));
        msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        if (msgBox.exec() == QMessageBox::Cancel)
            return;
    }
    QApplication::quit();
}

void MainWindow::about()
{
    QMessageBox mb;
    mb.setWindowTitle(tr("About"));
    mb.setText(tr("<p><h3>qnonogram</h3></p><p>Copyright: Holger Ackermann, 2021.<br>"
                  "Based on nonogram-qt by Daniel Suni.</p>"
                  "<p>Distributed under the GNU GPL v3</p>"));
    mb.exec();
}

void MainWindow::help()
{
    QWidget *helpWindow = new QWidget();
    helpWindow->setWindowTitle(tr("Help"));
    QHBoxLayout *bl = new QHBoxLayout(helpWindow);
    QLabel *text = new QLabel(tr("<h2>What are nonograms?</h2>"
"<p>Nonograms are logic puzzles consisting of a rectangular grid divided into cells. These cells can be either<br>"
"colored (solids) or blank (X). At the start of the game all cells are empty, and the purpose of the game is<br>"
"to figure out which ones should be colored.</p>"
"<p>Each row and column in the grid is fitted with a clue consisting of a series of numbers. These numbers reveal<br>"
"how many solids there are on the row/column as well as something about their grouping. If e.g. the clue is<br>"
"(3 1 2) we know that from left to right there is first a series of 3 consequtive solids, then one or more blanks,<br>"
", then a single solid, then another unspecified number of blanks, and finally 2 consequtive solids.<br>"
"If the row was 10 cells long, one possible arrangement would be (-###-#--##), another one would be (###-#-##--).<br>"
"Since there are rules for both rows and columns, only one arrangement is actually correct, though. The puzzle is<br>"
"to find the arrangement that conforms to all the given clues.</p>"
"<h2>How to play</h2>"
"<p>When you start a new game, you set the size of the desired playing field. Generating the puzzle can take a few seconds"
" - especially if it's a big one, so please be patient.</p>"
"<p>When starting all cells are blank. You can mark a cell as a solid by clicking on it. You can also mark larger areas<br>"
"by dragging the mouse with the button pressed. If you've made a mistake, just click the cell again to revert it to a<br>"
"blank. You can also mark known blanks by right clicking (and dragging). This will be shown by an 'X' appearing in that<br>"
"cell. Notice that you don't need to explicitly mark the blanks in order to solve the puzzle. That functionality only<br>"
"exists for your own convenience.</p>"
"<p>Every time you make a move the computer will automatically check whether you've successfully solved the puzzle<br>"
" or not. Once the puzzle is solved, you will immediately be informed. If the puzzle turns out to be too hard, you can<br>"
"take a peak at the solution by pressing the &quot;Show solution&quot; button. Remaining solids will be displayed in<br>"
"grey, and possible mistakes (i.e. blanks marked as solids) will be displayed in red. You can hide the solution by pressing "
"the button again</p>"), helpWindow);
    helpWindow->setLayout(bl);
    bl->addWidget(text);
    helpWindow->show();
}
