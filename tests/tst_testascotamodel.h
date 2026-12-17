#ifndef TST_TESTASCOTAMODEL
#define TST_TESTASCOTAMODEL

#include <QtTest>

class TestAscotaModel : public QObject
{
    Q_OBJECT

public:
    TestAscotaModel();
    ~TestAscotaModel();

private slots:
    void initTestCase();
    void cleanupTestCase();
    void test_ModelDirection();
    void test_ModelDirection_Size1();
    void test_ModelDirection_Size2();
    void test_ModelDirection_ManualSet();
    void test_ModelDirection_Set0();
    void test_ModelStopsAndValues();
    void test_RewriteRule();
    void test_ModelDelay();
    void test_BinSrcLinks();
};

#endif //TST_TESTASCOTAMODEL

