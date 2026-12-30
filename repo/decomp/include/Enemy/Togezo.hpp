#pragma once

#include "Types.hpp"

namespace NrvTogezo { class TogezoNrvAttack; }
namespace NrvTogezo { class TogezoNrvBlowDown; }
namespace NrvTogezo { class TogezoNrvChase; }
namespace NrvTogezo { class TogezoNrvWander; }
class WalkerStateParam;

extern NrvTogezo::TogezoNrvWander sTogezoNrvWander;
extern NrvTogezo::TogezoNrvChase sTogezoNrvChase;
extern NrvTogezo::TogezoNrvAttack sTogezoNrvAttack;
extern NrvTogezo::TogezoNrvBlowDown sTogezoNrvBlowDown;
extern WalkerStateParam sTogezoWalkerStateParam;
extern u8 sTogezoWalkerStateWanderParam[];
extern u8 sTogezoWalkerStateChaseParam[];
