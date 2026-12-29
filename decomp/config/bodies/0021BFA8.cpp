void PhotoInfoEntry::setByPicture(PhotoJpegReader* reader)
{
    nn::fnd::DateTime dateTime;
    if (reader->getDateTime(&dateTime)) {
        mTakenTime.setByDateTime(&dateTime);
    } else {
        PhotoTime::getMin(&mTakenTime);
    }
    PhotoTime now;
    now.setNow();
    mNoteTime = now;
    if (!reader->getMakerNote()) return;

    PhotoMakerNote makerNote;
    memcpy(&makerNote, reader->getMakerNote(), sizeof(PhotoMakerNote));
    PhotoInfo noteInfo;
    noteInfo.clear();
    PhotoTime noteTime;
    noteTime.clear();
    noteTime.setSeconds(0, *(s64*)&makerNote.mTime);
    noteInfo.mNoteTime = noteTime;
    noteInfo.mUniqueId = makerNote.mUniqueId;
    noteInfo.setFlags((u8)makerNote.mFlags);
    func_0021CBC4(&noteInfo, func_00373CC0(&makerNote));
    noteInfo.setCategory(makerNote.getCategory());
    noteInfo.setType((u8)makerNote.mType);
    for (u8 i = 0; i < 4; i++) {
        if (makerNote.mParamMask & 1 << i) noteInfo.setParam(i, makerNote.mParams[i]);
    }
    noteInfo.setUsed(true);

    if (noteInfo.isValidTime()) {
        mNoteTime = noteInfo.mNoteTime;
        mUniqueId = noteInfo.mUniqueId;
        setFlags(noteInfo.getFlags());
        func_0021CBC4(this, func_00374B44(&noteInfo));
        setCategory(noteInfo.getCategory());
        setType(noteInfo.getType());
        for (u8 i = 0; i < 4; i++) {
            if (noteInfo.isParamSet(i)) setParam(i, noteInfo.getParam(i));
        }
    }

    // The photos of the camera application also tell where the faces are.
    u16 header[4];
    if (makerNote.mUniqueId != 0x204 || !reader->getUserData() || reader->getUserDataSize() < sizeof(header)) return;
    copy8Bytes(header, reader->getUserData());
    if (header[0] != 1 || reader->getUserDataSize() != sizeof(PhotoFaceList)) return;
    PhotoFaceList faceList;
    memcpy(&faceList, reader->getUserData(), sizeof(PhotoFaceList));
    for (s32 i = 0; i < 4; i++) {
        if (faceList.getFace(i)->isValid()) memcpy(&mFaces[i], faceList.getFace(i), sizeof(PhotoFace));
    }
}
