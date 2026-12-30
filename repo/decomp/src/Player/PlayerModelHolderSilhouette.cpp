#include "Player/PlayerModelHolderSilhouette.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"

void PlayerModelHolder::showSilhouette()
{
    if (mIsHideSilhouette) {
        al::showSilhouetteModel(mModels[mFigure]);
        mIsHideSilhouette = false;
    }
}
