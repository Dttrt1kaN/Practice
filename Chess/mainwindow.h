#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "figure.h"
#include <array>
#include <memory>
#include <QResizeEvent>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCellClicked(int row, int col);
    void on_loadPositionButton_clicked();
    void on_newGameButton_clicked();
    void on_saveGameButton_clicked();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    Ui::MainWindow *ui;
    std::array<std::array<std::unique_ptr<Figure>, 8>, 8> board;

    bool pieceSelected = false;
    int selectedRow = -1;
    int selectedCol = -1;
    Color currentTurn = Color::White;
    int moveNumber = 1;

    void setupBoard();
    void refreshBoardDisplay();
    void loadPositionFromFile(const QString &filePath);
    void loadPositionFromNotation(const QString &notation);
    void loadPositionFromFen(const QString &fen);
    void applyMoveFromNotation(const QString &move);
    QString cellToNotation(int row, int col);
    QString moveToAlgebraicNotation(int fromRow, int fromCol, int toRow, int toCol, bool isCapture);
    bool isKingInCheck(Color color);
    bool isMoveLeavesKingInCheck(int fromRow, int fromCol, int toRow, int toCol);
    bool hasAnyLegalMove(Color color);
    void checkGameEnd();
    void handlePawnPromotion(int row, int col);

    QTimer *whiteTimer;
    QTimer *blackTimer;

    int whiteTimeSeconds = 600;
    int blackTimeSeconds = 600;

    void setupTimers();
    void updateTimerDisplay();
    QString formatTime(int seconds);
    void showTimeSelectionDialog();
    void resetBoard();
};
#endif // MAINWINDOW_H
