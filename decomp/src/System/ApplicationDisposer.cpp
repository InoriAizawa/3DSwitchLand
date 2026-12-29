#include "System/ApplicationDisposer.hpp"

#include "System/Application.hpp"
#include "Types.hpp"

ApplicationDisposer::~ApplicationDisposer()
{
    if (this == sApplicationDisposer) {
        sApplicationDisposer = NULL;
        sApplication = NULL;
    }
}
