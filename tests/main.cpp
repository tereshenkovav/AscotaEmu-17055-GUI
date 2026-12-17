#include <QTest>
#include "tst_testascotacommand.h"
#include "tst_testascotamodel.h"

int main(int argc, char* argv[]) {
    TESTLIB_SELFCOVERAGE_START(TestAscotaCommand) ;
    TestAscotaCommand tc1 ;
    int r = QTest::qExec(&tc1,argc,argv) ;
    if (r!=0) return r;

    TESTLIB_SELFCOVERAGE_START(TestAscotaModel) ;
    TestAscotaModel tc2 ;
    r = QTest::qExec(&tc2,argc,argv) ;
    if (r!=0) return r;

    return 0 ;
}
