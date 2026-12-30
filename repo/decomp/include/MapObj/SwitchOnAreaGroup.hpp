#pragma once

#include "Math/Vector.hpp"

namespace al { class AreaObjGroup; }
namespace al { class SwitchOnAreaGroup; }

// 0x4 bytes, as far as is known
class al::SwitchOnAreaGroup
{
public:
    void update(const sead::Vector3f& position); // 0026D348

    al::AreaObjGroup* mAreaGroup; // 0
};
