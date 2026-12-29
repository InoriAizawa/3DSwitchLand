#pragma once

#include "Enemy/EnemyStateDownAction.hpp"

// 0x10 bytes, as far as is known
class EnemyStateDownActionFireBall : public EnemyStateDownAction
{
public:
    EnemyStateDownActionFireBall();
    virtual const char* getActionName(); // 0032DD34 v20

};
