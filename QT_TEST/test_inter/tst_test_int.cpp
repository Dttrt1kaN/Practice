#include <QtTest/QtTest>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <sstream>
#include <QString>
#include "CLass.h"

class tst_IntegerTest : public QObject
{
    Q_OBJECT

private slots:
    void testConstructors();
    void testNod();
    void testNok();
    void testIsPrime();
    void testPrimeFactors();
    void testOutputStream();
};

void tst_IntegerTest::testConstructors()
{
    Integer def;
    QCOMPARE(def.getValueA(), 0); QCOMPARE(def.getValueB(), 0);

    Integer single(42);
    QCOMPARE(single.getValueA(), 42); QCOMPARE(single.getValueB(), 42);

    Integer pair(10, 20);
    QCOMPARE(pair.getValueA(), 10); QCOMPARE(pair.getValueB(), 20);
}

void tst_IntegerTest::testNod()
{
    QCOMPARE(Integer::nod(12, 18), 6);
    QCOMPARE(Integer::nod(7, 5), 1);
    QCOMPARE(Integer::nod(-12, 8), 4);
    QCOMPARE(Integer(18, 24).nod(), 6);
}

void tst_IntegerTest::testNok()
{
    QCOMPARE(Integer::nok(4, 6), 12LL);
    QCOMPARE(Integer::nok(2147483647, 12), 25769803764LL);
    QCOMPARE(Integer(4, 6).nok(), 12LL);
}

void tst_IntegerTest::testIsPrime()
{
    QVERIFY(Integer::isPrime(7));
    QVERIFY(!Integer::isPrime(10));
    QVERIFY(!Integer::isPrime(1));
    QVERIFY(Integer(7, 0).isPrime());
}

void tst_IntegerTest::testPrimeFactors()
{
    std::vector<int> res = Integer::getPrimeFactors(12);
    std::vector<int> expected = {2, 2, 3};
    QCOMPARE(res, expected);
}

void tst_IntegerTest::testOutputStream()
{
    Integer obj(42, -17);
    std::ostringstream oss;
    oss << obj;
    QVERIFY(QString::fromStdString(oss.str()).contains("42"));
}


QTEST_APPLESS_MAIN(tst_IntegerTest)

#include "tst_test_int.moc"
