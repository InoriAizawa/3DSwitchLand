#include "Library/Thread/AsyncFunctorThreadStart.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Types.hpp"

void al::AsyncFunctorThread::start()
{
    sead::DelegateThread* thread = mThread;
    thread->sendMessage(1, 1);
    mIsDone = false;
}

// Those in flight stay.
void BrosWeaponHolder::killHeldWeapons()
{
    al::LiveActor** weapons = mWeapons;
    while (weapons != &mWeapons[mWeaponNum]) {
        if (!(*weapons)->mFlags.mIsDead) {
            al::LiveActor* weapons2 = *weapons;
            if (vcall<s32>(weapons2, 0x68) == 0) {
                al::LiveActor* weapons3 = *weapons;
                weapons3->kill();
            }
        }
        weapons = &weapons[1];
    }
}
