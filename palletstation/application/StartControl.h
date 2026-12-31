#ifndef SAPP_START_CONTROL_H
#define SAPP_START_CONTROL_H
#include "s/common/Core/PropertyMap.h"

#include <memory>
#include <pluma/Pluma.hpp>
#include <string>
#include <vector>

namespace sapp {

class StartControl
{
public:
    void init();
    void load();
    void run(int nArgc, char *ppArgv[]);
    void logClear();

private:
    unsigned int                        _slm_handle;
};

}    // namespace sapp
#endif
