#include "tst_testascotamodel.h"
#include "../AscotaEmu/model.h"
#include "../AscotaEmu/modelpointer.h"
#include "../AscotaEmu/modeldelay.h"

TestAscotaModel::TestAscotaModel()
{

}

TestAscotaModel::~TestAscotaModel()
{

}

void TestAscotaModel::initTestCase()
{

}

void TestAscotaModel::cleanupTestCase()
{

}

void TestAscotaModel::test_ModelDirection()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    Model model ;
    ModelPointer modelpointer(&model) ;
    model.addTranslatedAt(0,list1) ;
    model.addTranslatedAt(1,list1) ;
    model.addTranslatedAt(2,list1) ;
    model.addTranslatedAt(3,list1) ;

    modelpointer.setIndexAndDirectionToStartN(0) ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),3) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),3) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),1) ;
}

void TestAscotaModel::test_ModelDirection_Size1()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    Model model ;
    model.addTranslatedAt(0,list1) ;

    ModelPointer modelpointer(&model) ;

    modelpointer.setIndexAndDirectionToStartN(0) ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),0) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),0) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),0) ;
}

void TestAscotaModel::test_ModelDirection_Size2()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    Model model ;
    model.addTranslatedAt(0,list1) ;
    model.addTranslatedAt(1,list1) ;

    ModelPointer modelpointer(&model) ;
    modelpointer.setIndexAndDirectionToStartN(0) ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;
}

void TestAscotaModel::test_ModelDirection_ManualSet()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    Model model ;
    model.addTranslatedAt(0,list1) ;
    model.addTranslatedAt(1,list1) ;
    model.addTranslatedAt(2,list1) ;

    ModelPointer modelpointer(&model) ;
    modelpointer.setIndexAndDirectionToStartN(0) ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.setDirection(-1) ;
    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;

    modelpointer.setDirection(1) ;
    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.setDirection(1) ;
    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),-1) ;
}

void TestAscotaModel::test_ModelDirection_Set0()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    Model model ;
    model.addTranslatedAt(0,list1) ;
    model.addTranslatedAt(1,list1) ;
    model.addTranslatedAt(2,list1) ;

    ModelPointer modelpointer(&model) ;
    modelpointer.setIndexAndDirectionToStartN(0) ;
    QCOMPARE(modelpointer.getCurrentIndex(),0) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),1) ;

    modelpointer.setDirection(0) ;
    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),0) ;

    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),1) ;
    QCOMPARE(modelpointer.getDirection(),0) ;

    modelpointer.setDirection(1) ;
    modelpointer.updateCurrentIndex() ;
    QCOMPARE(modelpointer.getCurrentIndex(),2) ;
    QCOMPARE(modelpointer.getDirection(),1) ;
}

void TestAscotaModel::test_ModelStopsAndValues() {
    QList<QString> list1 ;
    list1<<"1/3" ;

    QList<QString> list2 ;
    list2<<"1/4" ;

    QList<QString> list3 ;
    list3<<"3/4" ;

    Model model ;

    model.clearTranslated() ;
    QCOMPARE(model.getTranslatedCount(),0) ;

    model.addTranslatedAt(0,list1) ;
    QCOMPARE(model.getTranslatedCount(),1) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;
    QCOMPARE(model.getAllPosesCount(),1) ;
    QCOMPARE(model.getPoseAt(0),1) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),true) ;

    model.addTranslatedAt(0,list3) ;
    QCOMPARE(model.getTranslatedCount(),1) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;
    QCOMPARE(model.getTranslatedByPos(0,3),"3/4") ;
    QCOMPARE(model.getAllPosesCount(),2) ;
    QCOMPARE(model.getPoseAt(0),1) ;
    QCOMPARE(model.getPoseAt(1),3) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),true) ;

    model.setLineValues(1,"A","B") ;
    QCOMPARE(model.getTranslatedCount(),2) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;
    QCOMPARE(model.getTranslatedByPos(0,3),"3/4") ;
    QCOMPARE(model.getTranslatedByPos(1,1),"") ;
    QCOMPARE(model.getTranslatedByPos(1,3),"") ;
    QCOMPARE(model.getLineValue1(0),"") ;
    QCOMPARE(model.getLineValue2(0),"") ;
    QCOMPARE(model.getLineValue1(1),"A") ;
    QCOMPARE(model.getLineValue2(1),"B") ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),false) ;

    model.clearTranslated() ;
    model.setLineValues(0,"A","B") ;
    QCOMPARE(model.getTranslatedCount(),1) ;
    QCOMPARE(model.getLineValue1(0),"A") ;
    QCOMPARE(model.getLineValue2(0),"B") ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),true) ;

    model.addTranslatedAt(1,list1) ;
    QCOMPARE(model.getTranslatedCount(),2) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"") ;
    QCOMPARE(model.getTranslatedByPos(1,1),"1/3") ;
    QCOMPARE(model.getLineValue1(0),"A") ;
    QCOMPARE(model.getLineValue2(0),"B") ;
    QCOMPARE(model.getLineValue1(1),"") ;
    QCOMPARE(model.getLineValue2(1),"") ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),false) ;

    model.clearTranslated() ;
    model.addTranslatedAt(1,list1) ;
    model.setLineValues(2,"A","B") ;
    QCOMPARE(model.getTranslatedCount(),3) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(0),true) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(1),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(2),false) ;
    QCOMPARE(model.isBinaryRowTotalEmpty(3),true) ;
}

void TestAscotaModel::test_RewriteRule()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    QList<QString> list2 ;
    list2<<"1/4" ;

    Model model ;

    // Разрешенная перезапись по умолчанию
    model.clearTranslated() ;
    model.addTranslatedAt(0,list1) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;
    model.addTranslatedAt(0,list2) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/4") ;

    model.setRewriteRule(RewriteRule::Deny) ;
    model.clearTranslated() ;
    model.addTranslatedAt(0,list1) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;
    model.addTranslatedAt(0,list2) ;
    QCOMPARE(model.getTranslatedByPos(0,1),"1/3") ;

}

void TestAscotaModel::test_ModelDelay()
{
    ModelDelay modeldelay ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),1000) ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),1000) ;
    modeldelay.setExecuteDelay(2000) ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),2000) ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),2000) ;
    modeldelay.setOnceDelay(500) ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),500) ;
    QCOMPARE(modeldelay.getCurrentDelayAndReset(),2000) ;
}

void TestAscotaModel::test_BinSrcLinks()
{
    QList<QString> list1 ;
    list1<<"1/3" ;

    QList<QString> list2 ;
    list2<<"1/4" ;

    QList<QString> list3 ;
    list3<<"2/4" ;

    Model model ;
    QList<QPoint> bincells ;
    QList<int> srclines ;

    model.clearTranslated() ;
    // Транслируется строка 0
    model.setCurrentSrcNum(0) ;
    // Добавляем стоп в позицию 1 (1/3) в бинарную строку 0
    model.addTranslatedAt(0,list1) ;
    // Добавляем свободные значения
    model.setLineValues(0,"1","A") ;

    // Проверяем бинарные ячейки по строке кода
    bincells = model.getBinCellsBySrcRow(0) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({0,0}),QPoint({1,0}),QPoint({2,0})})) ;

    // Проверяем строку кода по бинарным ячейкам
    // сначала по стопам
    bincells.clear() ;
    bincells<<QPoint(2,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0});
    // потом по свободным значениям
    bincells.clear() ;
    bincells<<QPoint(0,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;
    bincells.clear() ;
    bincells<<QPoint(1,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;

    // Добавляем стоп в позицию 2 (2/4) в бинарную строку 0
    model.addTranslatedAt(0,list3) ;

    // Проверяем бинарные ячейки по строке кода
    bincells = model.getBinCellsBySrcRow(0) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({0,0}),QPoint({1,0}),QPoint({2,0}),QPoint({3,0})})) ;

    // Проверяем строку кода по бинарным ячейкам
    bincells.clear() ;
    bincells<<QPoint(2,0)<<QPoint(3,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;

    // Теперь транслируется строка 2
    model.setCurrentSrcNum(2) ;
    // Добавляем стоп в позицию 1 (1/4) в бинарную строку 7
    model.addTranslatedAt(7,list2) ;

    // Проверяем бинарные ячейки по строке кода
    // По строке 0 без изменений
    bincells = model.getBinCellsBySrcRow(0) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({0,0}),QPoint({1,0}),QPoint({2,0}),QPoint({3,0})})) ;

    // По строке 1 пусто
    bincells = model.getBinCellsBySrcRow(1) ;
    QCOMPARE(bincells.count(),0) ;

    // По строке 2 одна запись
    bincells = model.getBinCellsBySrcRow(2) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({2,7})})) ;

    // Проверяем строку кода по бинарным ячейкам
    // Старые значения
    bincells.clear() ;
    bincells<<QPoint(2,0)<<QPoint(3,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;

    // Одна новая ячейка
    bincells.clear() ;
    bincells<<QPoint(2,7) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{2}) ;

    // Всё вместе
    bincells.clear() ;
    bincells<<QPoint(2,0)<<QPoint(3,0)<<QPoint(2,7) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,QList<int>({0,2})) ;

    // Отдельный большой тест со сложными случаями
    model.clearTranslated() ;
    // Транслируется строка 0
    model.setCurrentSrcNum(0) ;
    // Добавляем стоп в позицию 1 (1/3) в бинарную строку 2
    model.addTranslatedAt(2,list1) ;
    // Добавляем свободные значения в бинарную строку 1
    model.setLineValues(1,"1","A") ;
    // Транслируется строка 1
    model.setCurrentSrcNum(1) ;
    // Добавляем стоп в позицию 2 (2/4) в бинарную строку 2
    model.addTranslatedAt(2,list3) ;
    // Добавляем стоп в позицию 1 (1/4) в бинарную строку 1
    model.addTranslatedAt(1,list2) ;
    // Добавляем свободные значения в бинарную строку 0
    model.setLineValues(0,"0","AA") ;

    // Карта тестового случая (в квадратных скобках - строка-исходник)
    //   0    1      2      3
    //0: [1]0 [1]AA
    //1: [0]1 [0]A   [1]1/4
    //2:             [0]1/3 [1]2/4

    // Проверка бинарных значений по строке кода
    bincells = model.getBinCellsBySrcRow(0) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({0,1}),QPoint({1,1}),QPoint({2,2})})) ;

    bincells = model.getBinCellsBySrcRow(1) ;
    QCOMPARE(bincells,QList<QPoint>({QPoint({0,0}),QPoint({1,0}),QPoint({2,1}),QPoint({3,2})})) ;

    bincells = model.getBinCellsBySrcRow(2) ;
    QCOMPARE(bincells.count(),0) ;

    // Проверяем строку кода по бинарным ячейкам
    bincells.clear() ;
    bincells<<QPoint(0,0)<<QPoint(1,0) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{1}) ;

    bincells.clear() ;
    bincells<<QPoint(0,1)<<QPoint(1,1) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;

    bincells.clear() ;
    bincells<<QPoint(2,1) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{1}) ;

    bincells.clear() ;
    bincells<<QPoint(2,2) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,{0}) ;

    bincells.clear() ;
    bincells<<QPoint(1,1)<<QPoint(2,1) ;
    srclines = model.getSrcRowsByBinCells(bincells) ;
    QCOMPARE(srclines,QList<int>({0,1})) ;
}
