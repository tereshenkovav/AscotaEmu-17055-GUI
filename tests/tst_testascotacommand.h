#ifndef TST_TESTASCOTACOMMAND
#define TST_TESTASCOTACOMMAND

#include <QTest>

class TestAscotaCommand : public QObject
{
    Q_OBJECT

public:
    TestAscotaCommand();
    ~TestAscotaCommand();

private slots:
    void initTestCase();
    void cleanupTestCase();
    void test_CreateCommand();
};

#endif // TST_TESTASCOTACOMMAND
