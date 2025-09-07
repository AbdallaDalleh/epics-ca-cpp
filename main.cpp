#include <iostream>
#include "epics.h"

int main()
{
    epics::PV<double> pv("SRC01-DI-DCCT1:getDcctCurrent");
    std::cout << "PV::get : " << pv.get().value() << std::endl;

    return 0;
}

