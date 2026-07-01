#ifndef MYMODELCONTACT_H
#define MYMODELCONTACT_H

#include <QTextStream>
#include "contacts.h"
#include <QList>
#include <QAbstractTableModel>

class MyModelContact : public QAbstractTableModel
{
    Q_OBJECT
    int modelType;
    QList<Contact1> one;
    QList<Contact2> two;
public:
    explicit MyModelContact(QObject *parent = nullptr);
    void loadFromFile1(const QString &path);
    void loadFromFile2(const QString &path);
    int rowCount(const QModelIndex &parent = QModelIndex()) const;
    int columnCount(const QModelIndex &parent = QModelIndex()) const;
    QVariant data(const QModelIndex &index, int role) const;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;
};

#endif // MYMODELCONTACT_H
