#include "Message/WorldCourseText.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The world's number and that of the course, or an icon for castles, airships, Toad houses and so on.
const char16* rp::makeWorldCourseText(const CourseId& courseId, bool isLong, bool isUseSpace)
{
    s32 icon;
    const char* label;
    s32 worldNo = ((CourseId&)courseId).getWorldNumber();
    if (!isLong) {
        bool v2 = ((CourseId&)courseId).isSpecialWorld();
        label = v2 ? "SpecialShort" : "WorldShort";
    } else {
        bool v4 = ((CourseId&)courseId).isSpecialWorld();
        label = v4 ? "Special" : "World";
    }
    const char16* worldText = rp::getSystemMessageText("WorldString", label);
    sead::WFormatFixedSafeString<128> text;
    text.formatV(worldText, args_at(&text));
    bool isNormal = ((CourseId&)courseId).isNormal();
    if (!isNormal) {
        bool isKoopaCastle = ((CourseId&)courseId).isKoopaCastle();
        if (isKoopaCastle) {
            icon = 0x3C;
        } else {
            bool isKoopaFortress = ((CourseId&)courseId).isKoopaFortress();
            if (isKoopaFortress) {
                icon = 0x7D;
            } else {
                bool isKoopaBattleShip = ((CourseId&)courseId).isKoopaBattleShip();
                if (isKoopaBattleShip) {
                    icon = 0x7B;
                } else {
                    bool isChampionship = ((CourseId&)courseId).isChampionship();
                    if (isChampionship) {
                        icon = 0x25;
                    } else {
                        bool isPresentHouse = ((CourseId&)courseId).isKinopioHousePresent();
                        if (isPresentHouse) {
                            icon = 0x3E;
                        } else {
                            bool isAlbumHouse = ((CourseId&)courseId).isKinopioHouseAlbum();
                            if (isAlbumHouse) {
                                icon = 0x5B;
                            } else {
                                bool isMysteryBox = ((CourseId&)courseId).isMysteryBox();
                                if (isMysteryBox) {
                                    icon = 0x7C;
                                } else {
                                    bool isDokan = ((CourseId&)courseId).isDokan();
                                    if (isDokan) {
                                        icon = 0x3D;
                                    } else {
                                        bool isDokanClosed = ((CourseId&)courseId).isDokanClosed();
                                        if (isDokanClosed) {
                                            icon = 0x5D;
                                        } else {
                                            icon = ((CourseId&)courseId).isEmpty();
                                            if (icon != 0) icon = 32;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        sead::appendWithFormat(&text, L"%s%d-%c", isUseSpace ? 0x1A566C : 0x1A5670, worldNo, icon);
    } else {
        sead::appendWithFormat(&text, L"%s%d-%d", isUseSpace ? 0x1A566C : 0x1A5670, worldNo, ((CourseId&)courseId).getCourseNumber());
    }
    return text.cstr();
}
