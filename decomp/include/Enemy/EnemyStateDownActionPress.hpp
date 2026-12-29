#pragma once

#include "Enemy/EnemyStateDownAction.hpp"

// 0x10 bytes, as far as is known
class EnemyStateDownActionPress : public EnemyStateDownAction
{
public:
    EnemyStateDownActionPress();
    virtual const char* getActionName(); // 0032E070 v20

};
