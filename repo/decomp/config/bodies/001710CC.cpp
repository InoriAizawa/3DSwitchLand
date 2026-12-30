void NoteObjGenerator::onGetNote()
{
    sead::Quatf itemQuat;
    sead::Vector3f headPos;
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    if (!mIsStartedBgm) {
        al::startNoteObjBgm(sNoteObjMelodies[mMelodyIndex].mBgmName);
        mIsStartedBgm = true;
    } else {
        f32 tempoRate = 16.0f / mFramesSinceGet;
        if (0.4f > tempoRate) {
            tempoRate = 0.4f;
        } else if (tempoRate > 2.0f) {
            tempoRate = 2.0f;
        }
        al::LiveActorGroup* noteObjGroup = mNoteObjGroup;
        s32 gotNum = 0;
        s32 noteIndex = gotNum;
        s32 actorNum = noteObjGroup->mActorNum;
        while (actorNum > noteIndex) {
            al::LiveActor* noteObj = noteObjGroup->mActors[noteIndex];
            noteIndex++;
            if (field<u8>(noteObj, 0x70) != 0) gotNum++;
        }
        al::playNoteObjBgmNote(gotNum, tempoRate);
    }
    al::LiveActorGroup* noteObjGroup2 = mNoteObjGroup;
    s32 j = 0;
    s32 actorNum2 = noteObjGroup2->mActorNum;
    while (actorNum2 > j) {
        if (field<u8>(noteObjGroup2->mActors[j], 0x70) != 0) {
            j++;
            continue;
        }
    L83:;
        mFramesSinceGet = 0.0f;
        return;
    }
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyNoteObjComplete");
    headPos = *&sead::Vector3f::zero;
    rp::getPlayerHeadPos(&headPos);
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, this);
    copy<4>(&itemQuat, (void*)&sead::Quatf::unit);
    upDir = *&sead::Vector3f::ey;
    al::makeQuatFrontUp(&itemQuat, frontDir, upDir);
    if (!rp::isPlayerFigureSuperOrMini()) {
        if (rp::isPlayerPowerUp()) rp::appearOneUpPopUpForward(this, headPos, itemQuat);
    } else {
        NoteObjItem item = mItem;
        if (item == cNoteObjItem_SuperLeaf) {
            rp::appearItemSuperLeafPopUp(this, headPos, itemQuat);
        } else if (item == cNoteObjItem_FireFlower) {
            rp::appearItemFireFlowerPopUp(this, headPos, itemQuat);
        } else if (item == cNoteObjItem_BoomerangFlower) {
            rp::appearItemBoomerangFlowerPopUp(this, headPos, itemQuat);
        }
    }
    al::startNerveAction(this, "Success");
    goto L83;
}
