#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"

void GameDataCommon::setFlag(const char* name, bool isOn)
{
    NamedFlags* flags = mFlags;
    if (!isOn) {
        flags->off(name);
        return;
    }
    flags->on(name);
}
