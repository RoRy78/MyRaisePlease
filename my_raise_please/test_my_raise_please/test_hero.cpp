#include <QtTest>

// add necessary includes here

class test_hero : public QObject
{
    Q_OBJECT

public:
    test_hero();
    ~test_hero();

private slots:
    void test_case1();

};

test_my_raise_please::test_my_raise_please()
{

}

test_my_raise_please::~test_my_raise_please()
{

}

void test_my_raise_please::test_case1()
{

}

QTEST_APPLESS_MAIN(test_my_raise_please)

#include "tst_test_my_raise_please.moc"
