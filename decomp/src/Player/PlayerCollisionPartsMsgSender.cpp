#include "Player/PlayerCollisionPartsMsgSenderParts.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerCollisionPartsMsgSender.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerCollisionPartsMsgSender::send(al::CollisionParts* parts, s32 type)
{
    s32 v;
    al::LiveActor* parentActor;
    switch (type) {
    case 1:
        v = 0x1B;
        break;
    case 2:
        v = 0x1C;
        break;
    case 3:
        v = 0x1D;
        break;
    case 4:
        v = 0x1E;
        break;
    case 5:
        v = 5;
        break;
    case 6:
        v = 8;
        break;
    case 7:
        v = 2;
        break;
    case 8:
        v = 0xE;
        break;
    case 9:
        v = 0xD;
        break;
    case 0: default:
        v = 4;
        break;
    }
    al::HitSensor* connectedSensor = parts->mConnectedSensor;
    if (!connectedSensor) {
        parentActor = NULL;
    } else {
        parentActor = connectedSensor->mParentActor;
        if (parentActor) {
            parentActor = (al::LiveActor*)al::isSensorValid(connectedSensor);
            if (parentActor) {
                al::LiveActor* parentActor2 = connectedSensor->mParentActor;
                return parentActor2->receiveMsg(v, mSensor, connectedSensor);
            }
        }
    }
    return (s32)parentActor;
}

PlayerCollisionPartsMsgSender::PlayerCollisionPartsMsgSender(al::HitSensor* sensor)
{
    mSensor = sensor;
}
