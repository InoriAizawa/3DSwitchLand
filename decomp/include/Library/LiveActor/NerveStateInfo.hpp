#pragma once


namespace al { class Nerve; }
namespace al { class NerveStateBase; }
namespace al { class NerveStateInfo; }

// 0xc bytes, as far as is known
class al::NerveStateInfo
{
public:
    al::NerveStateBase* mState; // 0
    al::Nerve* mNerve; // 4
    const char* mName; // 8
};
