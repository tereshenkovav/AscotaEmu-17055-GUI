#ifndef MODELDELAY_H
#define MODELDELAY_H

#include <optional>

class ModelDelay
{
private:
    int execute_delay ;
    std::optional<int> once_delay ;
public:
    ModelDelay();
    void setExecuteDelay(int value) ;
    void setOnceDelay(int value) ;
    int getCurrentDelayAndReset() ;
};

#endif // MODELDELAY_H
