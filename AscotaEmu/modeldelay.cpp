#include "modeldelay.h"

ModelDelay::ModelDelay()
{
    execute_delay = 1000 ;
    once_delay = std::nullopt ;
}

void ModelDelay::setExecuteDelay(int value) {
    execute_delay = value ;
}

void ModelDelay::setOnceDelay(int value) {
    once_delay = value ;
}

int ModelDelay::getCurrentDelayAndReset() {
    if (once_delay) {
        int tmp = *once_delay ;
        once_delay = std::nullopt ;
        return tmp ;
    }
    return execute_delay ;
}
