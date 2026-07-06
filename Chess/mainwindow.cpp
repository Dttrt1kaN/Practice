#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHeaderView>
#include <QColor>
#include <QFont>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    resize(1400, 800);
    setupBoard();
    connect(ui->boardTable, &QTableWidget::cellClicked, this, &MainWindow::onCellClicked);
    currentTurn = Color::White;
    moveNumber = 1;
    setupTimers();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    int availableWidth = ui->boardTable->viewport()->width();
    int availableHeight = ui->boardTable->viewport()->height();

    int cellSize = std::min(availableWidth, availableHeight) / 8;
    if (cellSize < 20) cellSize = 20;

    for (int i = 0; i < 8; ++i)
    {
        ui->boardTable->setColumnWidth(i, cellSize);
        ui->boardTable->setRowHeight(i, cellSize);
    }
}

void MainWindow::setupBoard()
{
    QStringList files = {"A", "B", "C", "D", "E", "F", "G", "H"};
    ui->boardTable->setHorizontalHeaderLabels(files);

    QStringList ranks = {"8", "7", "6", "5", "4", "3", "2", "1"};
    ui->boardTable->setVerticalHeaderLabels(ranks);

    ui->boardTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    ui->boardTable->horizontalHeader()->setSectionsClickable(false);
    ui->boardTable->verticalHeader()->setSectionsClickable(false);

    ui->boardTable->setSelectionMode(QAbstractItemView::NoSelection);
    ui->boardTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->boardTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->boardTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    ui->boardTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->boardTable->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

    ui->boardTable->horizontalHeader()->setMinimumSectionSize(0);
    ui->boardTable->verticalHeader()->setMinimumSectionSize(0);

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            QTableWidgetItem *item = new QTableWidgetItem();
            bool isLight = (row + col) % 2 == 0;
            item->setBackground(isLight ? QColor("#f0d9b5") : QColor("#b58863"));
            item->setTextAlignment(Qt::AlignCenter);
            ui->boardTable->setItem(row, col, item);
        }
    }

    QFont pieceFont = ui->boardTable->font();
    pieceFont.setPointSize(28);
    ui->boardTable->setFont(pieceFont);
}

void MainWindow::loadPositionFromFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл: " + filePath);
        return;
    }

    QTextStream in(&file);
    QString allContent = in.readAll().trimmed();
    file.close();

    QStringList lines = allContent.split('\n', Qt::SkipEmptyParts);

    if (lines.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Файл пуст");
        return;
    }

    int notationStartIndex = 0;
    if (lines[0].startsWith("Time:"))
    {
        QStringList timeParts = lines[0].split(' ');
        if (timeParts.size() >= 3)
        {
            whiteTimeSeconds = timeParts[1].toInt();
            blackTimeSeconds = timeParts[2].toInt();
        }
        notationStartIndex = 1;
    }
    else
    {
        whiteTimeSeconds = 600;
        blackTimeSeconds = 600;
    }

    resetBoard();

    if (lines[0].startsWith("Time:"))
    {
        QStringList timeParts = lines[0].split(' ');
        if (timeParts.size() >= 3)
        {
            whiteTimeSeconds = timeParts[1].toInt();
            blackTimeSeconds = timeParts[2].toInt();
        }
    }

    updateTimerDisplay();
    if (whiteTimeSeconds != -1)
    {
        whiteTimer->start(1000);
    }
    QString notation = "";
    for (int i = notationStartIndex; i < lines.size(); ++i)
    {
        notation += lines[i] + " ";
    }

    loadPositionFromNotation(notation);
}

void MainWindow::loadPositionFromNotation(const QString &notation)
{
    ui->moveHistoryList->clear();

    QStringList tokens = notation.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);

    for (int i = 0; i < tokens.size(); ++i)
    {
        QString token = tokens[i];

        if (token.contains('.')) continue;

        applyMoveFromNotation(token);

        if (currentTurn == Color::White)
        {
            ui->moveHistoryList->addItem(QString("%1. %2").arg(moveNumber).arg(token));
        }
        else
        {
            int count = ui->moveHistoryList->count();
            if (count > 0)
            {
                QListWidgetItem *item = ui->moveHistoryList->item(count - 1);
                item->setText(item->text() + " " + token);
            }
            moveNumber++;
        }

        currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
    }

    refreshBoardDisplay();
}

void MainWindow::applyMoveFromNotation(const QString &move)
{
    if (move == "O-O" || move == "0-0")
    {
        int row = (currentTurn == Color::White) ? 7 : 0;
        int kingCol = 4, rookCol = 7;
        board[row][5] = std::move(board[row][kingCol]);
        board[row][6] = std::move(board[row][rookCol]);
        return;
    }
    if (move == "O-O-O" || move == "0-0-0")
    {
        int row = (currentTurn == Color::White) ? 7 : 0;
        int kingCol = 4, rookCol = 0;
        board[row][3] = std::move(board[row][kingCol]);
        board[row][2] = std::move(board[row][rookCol]);
        return;
    }
    QString targetSquare = move.right(2);
    int toCol = targetSquare[0].toLower().toLatin1() - 'a';
    int toRow = 8 - targetSquare[1].digitValue();
    QChar pieceChar = move[0];
    bool isCapture = move.contains('x');
    for (int fromR = 0; fromR < 8; ++fromR)
    {
        for (int fromC = 0; fromC < 8; ++fromC)
        {
            if (!board[fromR][fromC] || board[fromR][fromC]->color() != currentTurn) continue;

            QString pieceLetter = board[fromR][fromC]->letter();
            bool matches = false;
            if (pieceLetter.isEmpty() && pieceChar.isLower())
            {
                matches = true;
            }
            else if (!pieceLetter.isEmpty() && pieceLetter[0] == pieceChar)
            {
                matches = true;
            }

            if (!matches) continue;
            auto checkFn = [this](int r, int c) -> std::optional<Color>
            {
                if (r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c])
                    return board[r][c]->color();
                return std::nullopt;
            };

            if (board[fromR][fromC]->isValidMove(fromR, fromC, toRow, toCol, checkFn))
            {
                if (!isMoveLeavesKingInCheck(fromR, fromC, toRow, toCol))
                {
                    board[toRow][toCol] = std::move(board[fromR][fromC]);
                    return;
                }
            }
        }
    }
}

void MainWindow::refreshBoardDisplay()
{
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            QTableWidgetItem *item = ui->boardTable->item(row, col);
            if (!item) continue;

            if (board[row][col]) item->setText(board[row][col]->symbol());
            else item->setText("");
        }
    }
}

QString MainWindow::cellToNotation(int row, int col)
{
    QStringList files = {"A", "B", "C", "D", "E", "F", "G", "H"};
    QStringList ranks = {"8", "7", "6", "5", "4", "3", "2", "1"};
    return files[col] + ranks[row];
}


void MainWindow::onCellClicked(int row, int col)
{

    if (pieceSelected && selectedRow == row && selectedCol == col)
    {
        bool isLight = (selectedRow + selectedCol) % 2 == 0;
        ui->boardTable->item(selectedRow, selectedCol)->setBackground(isLight ? QColor("#f0d9b5") : QColor("#b58863"));
        pieceSelected = false;
        selectedRow = -1;
        selectedCol = -1;
        return;
    }

    auto checkBoardFn = [this](int r, int c) -> std::optional<Color>
    {
        if (r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c])
            return board[r][c]->color();
        return std::nullopt;
    };

    if (pieceSelected)
    {
        Figure* movingPiece = board[selectedRow][selectedCol].get();

        bool isValid = movingPiece && movingPiece->isValidMove(selectedRow, selectedCol, row, col, checkBoardFn);

        if (isValid)
        {
            if (isMoveLeavesKingInCheck(selectedRow, selectedCol, row, col))
            {
                QMessageBox::warning(this, "Недопустимый ход", "Этот ход оставляет вашего короля под шахом!");
                bool isLight = (selectedRow + selectedCol) % 2 == 0;
                ui->boardTable->item(selectedRow, selectedCol)->setBackground(isLight ? QColor("#f0d9b5") : QColor("#b58863"));
                pieceSelected = false;
                selectedRow = -1;
                selectedCol = -1;
                return;
            }
            bool isCapture = (board[row][col] != nullptr);
            bool isCastling = false;
            if (dynamic_cast<King*>(board[selectedRow][selectedCol].get()))
            {
                int colDiff = col - selectedCol;
                if (colDiff == 2 && selectedCol == 4)
                {
                    isCastling = true;
                    board[selectedRow][5] = std::move(board[selectedRow][7]);
                }
                else if (colDiff == -2 && selectedCol == 4)
                {
                    isCastling = true;
                    board[selectedRow][3] = std::move(board[selectedRow][0]);
                }
            }

            bool isPawnPromotion = false;
            int promotionRow = -1;
            if (dynamic_cast<Pawn*>(board[selectedRow][selectedCol].get()))
            {
                if ((board[selectedRow][selectedCol]->color() == Color::White && row == 0) || (board[selectedRow][selectedCol]->color() == Color::Black && row == 7))
                {
                    isPawnPromotion = true;
                    promotionRow = row;
                }
            }

            board[row][col] = std::move(board[selectedRow][selectedCol]);
            refreshBoardDisplay();

            if (isPawnPromotion)
            {
                handlePawnPromotion(row, col);
            }

            QString notation;
            if (isCastling)
            {
                notation = (col == 6) ? "O-O" : "O-O-O";
            }
            else
            {
                notation = moveToAlgebraicNotation(selectedRow, selectedCol, row, col, isCapture);
            }
            if (currentTurn == Color::White)
            {
                ui->moveHistoryList->addItem(QString("%1. %2").arg(moveNumber).arg(notation));
            }
            else
            {
                int count = ui->moveHistoryList->count();
                if (count > 0)
                {
                    QListWidgetItem *item = ui->moveHistoryList->item(count - 1);
                    item->setText(item->text() + " " + notation);
                }
                moveNumber++;
            }

            currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
            if (whiteTimeSeconds != -1)
            {
                if (currentTurn == Color::White)
                {
                    blackTimer->stop();
                    whiteTimer->start(1000);
                }
                else
                {
                    whiteTimer->stop();
                    blackTimer->start(1000);
                }
            }

            updateTimerDisplay();
            checkGameEnd();

            ui->moveHistoryList->scrollToBottom();
        }
        else if (board[row][col] && board[row][col]->color() == movingPiece->color())
        {
            bool isLightOld = (selectedRow + selectedCol) % 2 == 0;
            ui->boardTable->item(selectedRow, selectedCol)->setBackground(isLightOld ? QColor("#f0d9b5") : QColor("#b58863"));

            selectedRow = row;
            selectedCol = col;
            ui->boardTable->item(row, col)->setBackground(QColor("#7fb3d5"));
            return;
        }

        bool isLight = (selectedRow + selectedCol) % 2 == 0;
        ui->boardTable->item(selectedRow, selectedCol)->setBackground(isLight ? QColor("#f0d9b5") : QColor("#b58863"));
        pieceSelected = false;
        selectedRow = -1;
        selectedCol = -1;
        return;
    }
    if (board[row][col] && board[row][col]->color() == currentTurn)
    {
        selectedRow = row;
        selectedCol = col;
        pieceSelected = true;
        ui->boardTable->item(row, col)->setBackground(QColor("#7fb3d5"));
    }
}

QString MainWindow::moveToAlgebraicNotation(int fromRow, int fromCol, int toRow, int toCol, bool isCapture)
{
    Figure *piece = board[toRow][toCol].get();
    if (!piece) return "";

    QString notation = "";

    if (dynamic_cast<King*>(piece))
    {
        if (fromCol == 4 && toCol == 6) return "O-O";
        if (fromCol == 4 && toCol == 2) return "O-O-O";
    }

    QString letter = piece->letter();
    if (!letter.isEmpty()) notation += letter;

    if (dynamic_cast<Pawn*>(piece))
    {
        if (isCapture)
        {
            notation += QChar('a' + fromCol);
        }
    }

    if (isCapture) notation += "x";

    notation += QChar('a' + toCol) + QString::number(8 - toRow);

    if (dynamic_cast<Pawn*>(piece) && (toRow == 0 || toRow == 7))
    {
        QString promoLetter = piece->letter();
        if (!promoLetter.isEmpty()) notation += "=" + promoLetter;
    }

    return notation;
}
void MainWindow::on_loadPositionButton_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Выберите файл позиции", "", "Text files (*.txt)");
    if (!filePath.isEmpty()) loadPositionFromFile(filePath);
}

void MainWindow::on_saveGameButton_clicked()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Сохранить партию", "", "Text files (*.txt)");
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл: " + filePath);
        return;
    }

    QTextStream out(&file);

    out << "Time: " << whiteTimeSeconds << " " << blackTimeSeconds << "\n";

    for (int i = 0; i < ui->moveHistoryList->count(); ++i)
    {
        out << ui->moveHistoryList->item(i)->text() << "\n";
    }

    file.close();
    QMessageBox::information(this, "Успех", "Партия успешно сохранена!");
}

void MainWindow::loadPositionFromFen(const QString &fen)
{
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            board[row][col].reset();
        }
    }

    QStringList parts = fen.split(' ', Qt::SkipEmptyParts);
    if (parts.isEmpty())
    {
        QMessageBox::warning(this, "Ошибка", "Некорректный формат FEN-строки");
        return;
    }

    QStringList ranks = parts[0].split('/');
    if (ranks.size() != 8)
    {
        QMessageBox::warning(this, "Ошибка", "Некорректный формат FEN-строки");
        return;
    }

    for (int row = 0; row < 8; ++row)
    {
        int col = 0;
        for (QChar ch : ranks[row])
        {
            if (ch.isDigit())
            {
                col += ch.digitValue();
            }
            else
            {
                Color color = ch.isUpper() ? Color::White : Color::Black;
                QChar lower = ch.toLower();

                if (lower == 'p') board[row][col] = std::make_unique<Pawn>(color);
                else if (lower == 'r') board[row][col] = std::make_unique<Rook>(color);
                else if (lower == 'n') board[row][col] = std::make_unique<Knight>(color);
                else if (lower == 'b') board[row][col] = std::make_unique<Bishop>(color);
                else if (lower == 'q') board[row][col] = std::make_unique<Queen>(color);
                else if (lower == 'k') board[row][col] = std::make_unique<King>(color);

                col++;
            }
        }
    }

    if (parts.size() >= 2)
    {
        currentTurn = (parts[1] == "w") ? Color::White : Color::Black;
    }
    else
    {
        currentTurn = Color::White;
    }

    refreshBoardDisplay();
}

void MainWindow::on_newGameButton_clicked()
{
    resetBoard();
    showTimeSelectionDialog();

    if (whiteTimeSeconds != -1)
    {
        whiteTimer->start(1000);
    }
}

bool MainWindow::isKingInCheck(Color color)
{
    int kingRow = -1, kingCol = -1;
    for (int r = 0; r < 8; ++r)
    {
        for (int c = 0; c < 8; ++c)
        {
            if (board[r][c] && board[r][c]->color() == color && dynamic_cast<King*>(board[r][c].get()))
            {
                kingRow = r;
                kingCol = c;
                break;
            }
        }
        if (kingRow != -1) break;
    }

    if (kingRow == -1) return false;

    Color enemyColor = (color == Color::White) ? Color::Black : Color::White;

    for (int r = 0; r < 8; ++r)
    {
        for (int c = 0; c < 8; ++c)
        {
            if (board[r][c] && board[r][c]->color() == enemyColor)
            {
                auto checkFn = [this](int checkR, int checkC) -> std::optional<Color>
                {
                    if (checkR >= 0 && checkR < 8 && checkC >= 0 && checkC < 8 && board[checkR][checkC])
                        return board[checkR][checkC]->color();
                    return std::nullopt;
                };

                if (board[r][c]->isValidMove(r, c, kingRow, kingCol, checkFn)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool MainWindow::isMoveLeavesKingInCheck(int fromRow, int fromCol, int toRow, int toCol)
{
    Color movingColor = board[fromRow][fromCol]->color();

    std::unique_ptr<Figure> movingPiece = std::move(board[fromRow][fromCol]);
    std::unique_ptr<Figure> capturedPiece = std::move(board[toRow][toCol]);

    board[toRow][toCol] = std::move(movingPiece);

    bool inCheck = isKingInCheck(movingColor);

    board[fromRow][fromCol] = std::move(board[toRow][toCol]);
    board[toRow][toCol] = std::move(capturedPiece);

    return inCheck;
}

bool MainWindow::hasAnyLegalMove(Color color)
{
    for (int fromR = 0; fromR < 8; ++fromR)
    {
        for (int fromC = 0; fromC < 8; ++fromC)
        {
            if (board[fromR][fromC] && board[fromR][fromC]->color() == color)
            {
                for (int toR = 0; toR < 8; ++toR)
                {
                    for (int toC = 0; toC < 8; ++toC)
                    {
                        auto checkFn = [this](int r, int c) -> std::optional<Color>
                        {
                            if (r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c])
                                return board[r][c]->color();
                            return std::nullopt;
                        };

                        if (board[fromR][fromC]->isValidMove(fromR, fromC, toR, toC, checkFn))
                        {
                            if (!isMoveLeavesKingInCheck(fromR, fromC, toR, toC))
                            {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void MainWindow::checkGameEnd()
{
    if (!hasAnyLegalMove(currentTurn))
    {
        if (isKingInCheck(currentTurn))
        {
            Color winner = (currentTurn == Color::White) ? Color::Black : Color::White;
            QString winnerStr = (winner == Color::White) ? "Белые" : "Чёрные";
            QMessageBox::information(this, "Мат!", QString("Мат! %1 победили!").arg(winnerStr));
        }
        else
        {
            QMessageBox::information(this, "Пат!", "Пат! Ничья.");
        }
    }
}

void MainWindow::handlePawnPromotion(int row, int col)
{
    QStringList choices = {"Ферзь", "Ладья", "Слон", "Конь"};
    QString choice = QInputDialog::getItem(this, "Превращение пешки", "Выберите фигуру:", choices, 0, false);

    if (choice.isEmpty()) choice = "Ферзь";

    Color color = board[row][col]->color();

    if (choice == "Ферзь") board[row][col] = std::make_unique<Queen>(color);
    else if (choice == "Ладья") board[row][col] = std::make_unique<Rook>(color);
    else if (choice == "Слон") board[row][col] = std::make_unique<Bishop>(color);
    else if (choice == "Конь") board[row][col] = std::make_unique<Knight>(color);

    refreshBoardDisplay();
}

void MainWindow::setupTimers()
{
    whiteTimer = new QTimer(this);
    blackTimer = new QTimer(this);

    connect(whiteTimer, &QTimer::timeout, this, [this]() {
        whiteTimeSeconds--;
        updateTimerDisplay();
        if (whiteTimeSeconds == 0)
        {
            whiteTimer->stop();
            QMessageBox::information(this, "Время вышло!", "Время белых истекло. Чёрные победили!");
        }
    });

    connect(blackTimer, &QTimer::timeout, this, [this]() {
        blackTimeSeconds--;
        updateTimerDisplay();
        if (blackTimeSeconds == 0)
        {
            blackTimer->stop();
            QMessageBox::information(this, "Время вышло!", "Время чёрных истекло. Белые победили!");
        }
    });

    updateTimerDisplay();
}

void MainWindow::updateTimerDisplay()
{
    ui->whiteTimeLabel->setText(whiteTimeSeconds == -1 ? "∞" : formatTime(whiteTimeSeconds));
    ui->blackTimeLabel->setText(blackTimeSeconds == -1 ? "∞" : formatTime(blackTimeSeconds));

    QString activeStyle = "QLabel { font-size: 24px; font-weight: bold; color: white; background-color: #2ecc71; padding: 10px; border-radius: 5px; }";
    QString inactiveStyle = "QLabel { font-size: 24px; font-weight: bold; color: white; background-color: #333; padding: 10px; border-radius: 5px; }";

    if (currentTurn == Color::White) {
        ui->whiteTimeLabel->setStyleSheet(activeStyle);
        ui->blackTimeLabel->setStyleSheet(inactiveStyle);
    } else {
        ui->blackTimeLabel->setStyleSheet(activeStyle);
        ui->whiteTimeLabel->setStyleSheet(inactiveStyle);
    }
}

QString MainWindow::formatTime(int seconds)
{
    int minutes = seconds / 60;
    int secs = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));
}

void MainWindow::showTimeSelectionDialog()
{
    QStringList timeOptions = {"1 минута", "3 минуты", "5 минут", "10 минут", "15 минут", "30 минут", "Неограниченно"};
    QString choice = QInputDialog::getItem(this, "Выбор времени", "Выберите время на партию:", timeOptions, 3, false);

    if (choice.isEmpty()) choice = "10 минут";

    if (choice == "Неограниченно")
    {
        whiteTimeSeconds = -1;
        blackTimeSeconds = -1;
    }
    else
    {
        int minutes = choice.split(" ")[0].toInt();
        whiteTimeSeconds = minutes * 60;
        blackTimeSeconds = minutes * 60;
    }

    updateTimerDisplay();
}

void MainWindow::resetBoard()
{
    loadPositionFromFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");
    currentTurn = Color::White;
    moveNumber = 1;
    ui->moveHistoryList->clear();

    whiteTimer->stop();
    blackTimer->stop();

    whiteTimeSeconds = 600;
    blackTimeSeconds = 600;

    updateTimerDisplay();
}
