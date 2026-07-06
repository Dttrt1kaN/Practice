#ifndef FIGURE_H
#define FIGURE_H

#include <QString>
#include <functional>
#include <cmath>
#include <optional>

enum class Color { White, Black };

using BoardCheckFn = std::function<std::optional<Color>(int, int)>;

class Figure
{
public:
    Figure(Color color) : m_color(color) {}
    virtual ~Figure() = default;

    virtual QString symbol() const = 0;
    virtual QString letter() const = 0;
    Color color() const { return m_color; }
    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const = 0;

protected:
    Color m_color;
};


class Pawn : public Figure
{
public:
    Pawn(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♙" : "♟"; }
    QString letter() const override { return ""; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        int direction = (m_color == Color::White) ? -1 : 1;
        int startRow  = (m_color == Color::White) ? 6 : 1;

        int rowDiff = toRow - fromRow;
        int colDiff = std::abs(toCol - fromCol);

        if (colDiff == 0 && rowDiff == direction && !checkBoard(toRow, toCol).has_value())
            return true;

        if (colDiff == 0 && rowDiff == 2 * direction && fromRow == startRow)
        {
            if (!checkBoard(toRow, toCol).has_value() && !checkBoard(fromRow + direction, fromCol).has_value())
                return true;
        }

        if (colDiff == 1 && rowDiff == direction)
        {
            auto target = checkBoard(toRow, toCol);
            if (target.has_value() && target.value() != m_color)
                return true;
        }

        return false;
    }
};


class Rook : public Figure
{
public:
    Rook(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♖" : "♜"; }
    QString letter() const override { return "R"; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        if (fromRow == toRow && fromCol == toCol) return false;
        if (fromRow != toRow && fromCol != toCol) return false;

        int rowStep = (toRow == fromRow) ? 0 : ((toRow > fromRow) ? 1 : -1);
        int colStep = (toCol == fromCol) ? 0 : ((toCol > fromCol) ? 1 : -1);

        int r = fromRow + rowStep;
        int c = fromCol + colStep;
        while (r != toRow || c != toCol)
        {
            if (checkBoard(r, c).has_value()) return false;
            r += rowStep;
            c += colStep;
        }

        auto target = checkBoard(toRow, toCol);
        if (target.has_value() && target.value() == m_color) return false;
        return true;
    }
};


class Knight : public Figure
{
public:
    Knight(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♘" : "♞"; }
    QString letter() const override { return "N"; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        if (fromRow == toRow && fromCol == toCol) return false;

        int rowDiff = std::abs(toRow - fromRow);
        int colDiff = std::abs(toCol - fromCol);

        if (!((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)))
            return false;

        auto target = checkBoard(toRow, toCol);
        if (target.has_value() && target.value() == m_color) return false;
        return true;
    }
};


class Bishop : public Figure
{
public:
    Bishop(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♗" : "♝"; }
    QString letter() const override { return "B"; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        if (fromRow == toRow && fromCol == toCol) return false;

        int rowDiff = toRow - fromRow;
        int colDiff = toCol - fromCol;
        if (std::abs(rowDiff) != std::abs(colDiff)) return false;

        int rowStep = (rowDiff > 0) ? 1 : -1;
        int colStep = (colDiff > 0) ? 1 : -1;

        int r = fromRow + rowStep;
        int c = fromCol + colStep;
        while (r != toRow || c != toCol)
        {
            if (checkBoard(r, c).has_value()) return false;
            r += rowStep;
            c += colStep;
        }

        auto target = checkBoard(toRow, toCol);
        if (target.has_value() && target.value() == m_color) return false;
        return true;
    }
};


class Queen : public Figure
{
public:
    Queen(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♕" : "♛"; }
    QString letter() const override { return "Q"; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        if (fromRow == toRow && fromCol == toCol) return false;

        int rowDiff = toRow - fromRow;
        int colDiff = toCol - fromCol;
        bool isStraight  = (rowDiff == 0 || colDiff == 0);
        bool isDiagonal  = (std::abs(rowDiff) == std::abs(colDiff));
        if (!isStraight && !isDiagonal) return false;

        int rowStep = (rowDiff == 0) ? 0 : (rowDiff > 0 ? 1 : -1);
        int colStep = (colDiff == 0) ? 0 : (colDiff > 0 ? 1 : -1);

        int r = fromRow + rowStep;
        int c = fromCol + colStep;
        while (r != toRow || c != toCol)
        {
            if (checkBoard(r, c).has_value()) return false;
            r += rowStep;
            c += colStep;
        }

        auto target = checkBoard(toRow, toCol);
        if (target.has_value() && target.value() == m_color) return false;
        return true;
    }
};


class King : public Figure
{
public:
    King(Color color) : Figure(color) {}
    QString symbol() const override { return m_color == Color::White ? "♔" : "♚"; }
    QString letter() const override { return "K"; }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, BoardCheckFn checkBoard) const override
    {
        if (fromRow == toRow && fromCol == toCol) return false;
        int rowDiff = std::abs(toRow - fromRow);
        int colDiff = std::abs(toCol - fromCol);
        if (rowDiff <= 1 && colDiff <= 1)
        {
            auto target = checkBoard(toRow, toCol);
            if (target.has_value() && target.value() == m_color) return false;
            return true;
        }

        if (rowDiff == 0 && colDiff == 2 && fromRow == (m_color == Color::White ? 7 : 0) && fromCol == 4)
        {
            int direction = (toCol > fromCol) ? 1 : -1;
            int rookCol = (direction == 1) ? 7 : 0;
            auto rookCheck = checkBoard(fromRow, rookCol);
            if (!rookCheck.has_value()) return false;
            for (int c = fromCol + direction; c != rookCol; c += direction)
            {
                if (checkBoard(fromRow, c).has_value()) return false;
            }

            return true;
        }

        return false;
    }
};

#endif // FIGURE_H
