#include "Library/Nerve/GeneratorBoxHopChildNrvAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GeneratorBoxHopChildNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GeneratorBoxHopChild.hpp"
#include "Math/Vector.hpp"

void GeneratorBoxHopChildNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    GeneratorBoxHopChild* host = (GeneratorBoxHopChild*)a1->mHost;
    if (al::isFirstStep(host)) {
        vector2.setSub(host->mInitTrans, al::getTrans(host));
        vector = vector2;
        vector.setDiv(vector, 5.0f);
        al::addVelocity(host, vector);
        al::tryStartAction(host, "Appear");
    }
    if (!al::isGreaterEqualStep(host, 5)) return;
    al::validateCollisionParts(host);
    al::tryStartAction(host, "Bound");
    al::setVelocityZero(host);
    al::setTrans(host, host->mInitTrans);
    al::setNerve(host, &sGeneratorBoxHopChildNrvWait);
}
