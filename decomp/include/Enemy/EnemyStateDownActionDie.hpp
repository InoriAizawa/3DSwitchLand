#pragma once

#include "Enemy/EnemyStateDownAction.hpp"

// 0x10 bytes, as far as is known
class EnemyStateDownActionDie : public EnemyStateDownAction
{
public:
    EnemyStateDownActionDie();
    virtual const char* getActionName(); // 0032E084 v20

};
