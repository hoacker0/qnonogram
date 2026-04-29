#ifndef DEFINES_H
#define DEFINES_H

#include <QColor>

namespace nono {

constexpr int MIN_PUZZLE_SIZE = 3;
constexpr int MAX_PUZZLE_SIZE = 30;
constexpr int DEFAULT_PUZZLE_SIZE = 20;
constexpr int DEFAULT_FIELD_SIZE = 20;
constexpr double STATE_SELECT_FACTOR = 1.3;

constexpr int CLICK_MODE_LEFT_RIGHT = 0;
constexpr int CLICK_MODE_LEFT_ONLY  = 1;

constexpr int STATUS_UNDECIDED  = 2;
constexpr int STATUS_BLANK      = 1;
constexpr int STATUS_SOLID      = 0;
constexpr int STATUS_HINT_BLANK = 11;
constexpr int STATUS_HINT_SOLID = 10;

static const QColor COLOR_SOLID       = QColor(50, 50, 150);
static const QColor COLOR_BLANK       = QColor(215, 215, 215);
static const QColor COLOR_UNDECIDED   = QColor(255, 255, 255);
static const QColor COLOR_HINT_SOLID  = QColor(150, 150, 255);
static const QColor COLOR_HINT_BLANK  = QColor(255, 0, 0);

struct PaintValues {
    QColor solid      = COLOR_SOLID;
    QColor blank      = COLOR_BLANK;
    QColor undecided  = COLOR_UNDECIDED;
    QColor hintSolid  = COLOR_HINT_SOLID;
    QColor hintBlank  = COLOR_HINT_BLANK;
    int    fieldSize  = DEFAULT_FIELD_SIZE;
};

} // namespace nono

#endif // DEFINES_H
