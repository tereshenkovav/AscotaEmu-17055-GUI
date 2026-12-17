#ifndef MODELPOINTER_H
#define MODELPOINTER_H

#include "model.h"

class ModelPointer
{
private:
    int current_index ;
    int direction ;
    Model * model ;
public:
    ModelPointer(Model * model);
    int getCurrentIndex() const ;
    int getDirection() const ;
    void setDirection(int v) ;
    void updateCurrentIndex() ;
    void setIndexAndDirectionToStartN(int startn) ;
};

#endif // MODELPOINTER_H
