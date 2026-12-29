#pragma once

#include "Enemy/EnemyStateDownAction.hpp"

// 0x10 bytes, as far as is known
class EnemyStateDownActionDiePress : public EnemyStateDownAction
{
public:
    EnemyStateDownActionDiePress();
    virtual const char* getActionName(); // 0032E4C0 v20

};
