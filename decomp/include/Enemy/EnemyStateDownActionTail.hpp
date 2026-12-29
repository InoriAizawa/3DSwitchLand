#pragma once

#include "Enemy/EnemyStateDownAction.hpp"

// 0x10 bytes, as far as is known
class EnemyStateDownActionTail : public EnemyStateDownAction
{
public:
    EnemyStateDownActionTail();
    virtual const char* getActionName(); // 0032DD4C v20

};
