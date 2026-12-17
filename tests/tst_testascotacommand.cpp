#include "tst_testascotacommand.h"
#include "../AscotaEmu/command.h"

TestAscotaCommand::TestAscotaCommand()
{

}

TestAscotaCommand::~TestAscotaCommand()
{

}

void TestAscotaCommand::initTestCase()
{

}

void TestAscotaCommand::cleanupTestCase()
{

}

void TestAscotaCommand::test_CreateCommand()
{
    QString errmsg ;

    auto res1 = Command::createCommand("",123,&errmsg) ;
    QCOMPARE(res1.has_value(),false) ;
    QCOMPARE(errmsg,"Не найден символ-разделитель / в команде ") ;

    auto res2 = Command::createCommand("1",123,&errmsg) ;
    QCOMPARE(res2.has_value(),false) ;
    QCOMPARE(errmsg,"Не найден символ-разделитель / в команде 1") ;

    auto res3 = Command::createCommand("A/1",123,&errmsg) ;
    QCOMPARE(res3.has_value(),false) ;
    QCOMPARE(errmsg,"В команде A/1 первая часть не является целым положительным числом") ;

    auto res4 = Command::createCommand("1/A",123,&errmsg) ;
    QCOMPARE(res4.has_value(),true) ;

    QCOMPARE(res4.value().src,"1/A") ;
    QCOMPARE(res4.value().pos,1) ;
    QCOMPARE(res4.value().cmd,"A") ;
    QCOMPARE(res4.value().src_line_num,123) ;
}
