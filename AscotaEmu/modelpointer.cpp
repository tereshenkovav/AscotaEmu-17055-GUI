#include "modelpointer.h"

ModelPointer::ModelPointer(Model * model)
{
    this->model = model ;
}

int ModelPointer::getCurrentIndex() const
{
    return current_index ;
}

int ModelPointer::getDirection() const
{
    return direction ;
}

void ModelPointer::setDirection(int v)
{
    direction = v ;
}

void ModelPointer::updateCurrentIndex()
{
    // Обработка редкого случая, когда программа из одной строки,
    // или когда пользователь сам установлен нулевое направление
    if (direction==0) return ;

    if (current_index==model->getTranslatedCount()-1) {
        if (direction==1) direction=-1 ; else current_index+=direction ;
    }
    else
    if (current_index==0) {
        if (direction==-1) direction=1 ; else current_index+=direction ;
    }
    else
        current_index+=direction ;
}

void ModelPointer::setIndexAndDirectionToStartN(int startn)
{
    current_index = startn;
    if (current_index>=model->getTranslatedCount()) current_index=model->getTranslatedCount()-1 ;

    direction = (model->getTranslatedCount()>1?1:0) ; // Обработка редкого случая, когда программа из одной строки
}
