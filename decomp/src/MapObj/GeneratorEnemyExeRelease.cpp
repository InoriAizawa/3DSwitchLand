#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorEnemyNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Throws out the first enemy that is free again.
void GeneratorEnemy::exeRelease()
{
    sead::Vector3f upVelocity;
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f frontVelocity;
    sead::Vector3f velocity;
    sead::Quatf quatf;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Release");
        s32 i = 0;
        if (mEnemyNum > 0) {
            for (;;) {
                IThrowObj* enemies = mEnemies[i];
                if (enemies->isEnableThrow()) break;
                i++;
                if (mEnemyNum <= i) goto L4C;
            }
            sead::Vector3f* vector3f = &al::getFront(this);
            f32 x25 = vector3f->x;
            f32 y = vector3f->y;
            front.z = vector3f->z;
            front.x = x25;
            front.y = y;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            frontVelocity.setMul(front, 10.0f);
            vector = frontVelocity;
            upVelocity.setMul(up, 38.0f);
            vector3 = upVelocity;
            vector2.setAdd(vector, vector3);
            velocity = vector2;
            al::makeQuatFrontUp(&quatf, front, up);
            IThrowObj* enemy = mEnemies[i];
            sead::Vector3f* vector3f2 = &al::getTrans(this);
            enemy->startThrow(*vector3f2, quatf, velocity);
            return;
        }
    }
L4C:;
    if (al::isActionEnd(this)) al::setNerve(this, &sGeneratorEnemyNrvWait);
}
