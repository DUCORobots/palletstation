#include <string>
#include <iosfwd>
#include <memory>
#include "StartControl.h"

using namespace s;
using namespace s::common;

int main(int argc, char *argv[])
{
    sapp::StartControl start;
    start.init();
    start.run(argc,argv);
}
