#include "Library/Camera/CameraSwitcherEnd.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Scene/Scene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

s32 al::getAreaObjArg1(al::AreaObj* areaObj)
{
    s32 argValue;
    s32 arg;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        argValue = -1;
        if (placementInfo->tryGetIntByKey(&argValue, "Arg1")) {
            arg = argValue;
            return arg;
        }
    }
    arg = -1;
    return arg;
}

void al::CameraSwitcher::removeWaitTicket(al::CameraTicket* ticket)
{
    al::CameraTicket** waitTickets = mWaitTickets;
    if (*waitTickets == ticket) {
        *waitTickets = NULL;
    } else if (waitTickets[1] == ticket) {
        waitTickets[1] = NULL;
    } else if (waitTickets[2] == ticket) {
        waitTickets[2] = NULL;
    } else if (waitTickets[3] == ticket) {
        waitTickets[3] = NULL;
    } else if (waitTickets[4] == ticket) {
        waitTickets[4] = NULL;
    }
}

void al::CameraSwitcher::end(al::CameraTicket* ticket)
{
    al::CameraTicket* currentTicket = mCurrentTicket;
    if (currentTicket != ticket) {
        removeWaitTicket(ticket);
        al::endCameraTicket(ticket);
        return;
    }
    removeWaitTicket(currentTicket);
    al::endCameraTicket(mCurrentTicket);
    al::CameraTicket* nextTicket = NULL;
    s32 ticketIndex = (s32)nextTicket;
    do {
        al::CameraTicket* waitTicket = mWaitTickets[ticketIndex];
        if (waitTicket) {
            if (nextTicket) {
                s32 nextKind = al::getCameraTicketKind(nextTicket);
                if (nextKind > al::getCameraTicketKind(waitTicket)) goto L1A;
            }
            nextTicket = waitTicket;
        }
    L1A:;
        ticketIndex++;
    } while (ticketIndex < 5);
    removeWaitTicket(nextTicket);
    al::startCameraInterpole(nextTicket);
    mCurrentTicket = nextTicket;
}

void al::endCameraTicket(al::CameraTicket* ticket)
{
    ((al::CameraDirector*)al::getSceneObj(cSceneObjId_CameraDirector))->endTicketCamera(ticket);
}

s32 al::getCameraTicketKind(al::CameraTicket* ticket)
{
    return ticket->mId->mKind;
}
