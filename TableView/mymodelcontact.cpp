#include "mymodelcontact.h"
#include <QFile>
#include <QTextStream>

MyModelContact::MyModelContact(QObject *parent): QAbstractTableModel(parent), modelType(0) {}

int MyModelContact::rowCount(const QModelIndex &parent) const
{
    return one.size() + two.size();
}

int MyModelContact::columnCount(const QModelIndex &parent) const
{
    return 4;
}

QVariant MyModelContact::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole) return QVariant();

    int row = index.row();
    int col = index.column();

    if (row < one.size())
    {
        // Это строка из Contact1
        Contact1 c = one[row];
        switch (col)
        {
        case 0: return c.name;
        case 1: return c.tel1;
        case 2: return c.tel2;
        case 3: return "Number two";
        }
    } else
    {
        Contact2 c = two[row - one.size()]; //сдвиг индекса
        switch (col)
        {
        case 0: return c.name;
        case 1: return c.tel3;
        case 2: return c.adr;
        case 3: return "Adress";
        }
    }
    return QVariant();
}

QVariant MyModelContact::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal)
        return QVariant();

    switch (section)
    {
    case 0: return "Фамилия";
    case 1: return "Номер 1";
    case 2: return (modelType == 1) ? "Второй номер" : "Адрес";
    }
    return QVariant();
}

void MyModelContact::loadFromFile1(const QString &path)
{
    modelType = 1;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    beginResetModel();
    one.clear();

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList parts = line.split(" ");
        if (parts.size() < 3) continue;

        Contact1 c;
        c.name    = parts[0];
        c.tel1    = parts[1].toInt();
        c.tel2    = parts[2].toInt();
        one.append(c);
    }
    file.close();
    endResetModel();
}

void MyModelContact::loadFromFile2(const QString &path)
{
    modelType = 2;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    beginResetModel();
    two.clear();

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(" ");
        if (parts.size() < 3) continue;

        Contact2 c;
        c.name    = parts[0];
        c.tel3    = parts[1].toInt();
        c.adr    = parts[2];
        two.append(c);
    }
    file.close();
    endResetModel();
}
