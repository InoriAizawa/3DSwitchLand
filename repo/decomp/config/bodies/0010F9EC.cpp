// A Mii may be bound to the consoles of one region.
static bool isUsableInRegion(s32 regionMove)
{
    enum { cRegionMove_All = 0, cRegionMove_Japan = 1, cRegionMove_America = 2, cRegionMove_Europe = 3 };
    enum { cRegion_Japan = 0, cRegion_America = 1, cRegion_Europe = 2 };

    if (regionMove == cRegionMove_All) return true;
    const s32 region = nn::cfg::getRegion();
    switch (regionMove) {
    case cRegionMove_Japan:
        return region == cRegion_Japan;
    case cRegionMove_America:
        return region == cRegion_America;
    case cRegionMove_Europe:
        return region == cRegion_Europe;
    }
    return true;
}

static bool isBlocked(const cfl::AuthorID* id)
{
    if (cfl::isOwnAuthorID(id)) return false;
    cfl::AuthorID authorID;
    cfl::copyAuthorID(&authorID, id);
    return nn::ubl::isInBlockList(*(const s32*)&authorID.mValue[0], *(const s32*)&authorID.mValue[2]);
}

// Puts a default Mii without a name of its own in the place of one that may not be shown: special ones, and those of blocked players.
bool cfl::replaceRestrictedMii(cfl::CharInfo* charInfo)
{
    enum { cGender_Female = 1 };

    const bool isSpecial = cfl::isCreateIDValid(&charInfo->mCreateID) && !cfl::isNormalMii(&charInfo->mCreateID);
    if (isSpecial || !isBlocked(&charInfo->mAuthorID)) {
        if (!isSpecial) return false;
        if (sIsSpecialMiiAllowed && isUsableInRegion(charInfo->mRegionMove)) return false;
    }

    const u8 isFavorite = charInfo->mIsFavorite;
    const s32 roomIndex = charInfo->mRoomIndex;
    const s32 positionInRoom = charInfo->mPositionInRoom;
    cfl::CreateID createID = charInfo->mCreateID;
    cfl::AuthorID authorID = charInfo->mAuthorID;

    s32 index = ((const u8*)&createID)[3] % 3;                              // three of each gender
    if (charInfo->mGender == cGender_Female) index += 3;
    cfl::MiiDataOfficial* mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
    cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);

    const u16* name = (const u16*)(isSpecial ? L"Mii" : L"???");
    cfl::copyString(charInfo->mName, name, 11);
    if (!isSpecial) cfl::copyString(charInfo->mCreatorName, name, 11);
    charInfo->mIsFavorite = isFavorite;
    charInfo->mRoomIndex = roomIndex;
    charInfo->mPositionInRoom = positionInRoom;
    cfl::copyCreateID(&charInfo->mCreateID, &createID);
    charInfo->mAuthorID = authorID;
    return true;
}
