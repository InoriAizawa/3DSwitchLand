#include "Library/Sound/SeEmitterSourceFactory.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/C_003F3870.hpp"
#include "Library/Sound/SoundEmitter.hpp"
#include "Library/Sound/SoundEmitter3DLine.hpp"
#include "Library/Sound/SoundEmitter3DPoint.hpp"
#include "Library/Sound/SoundEmitter3DRect.hpp"
#include "Library/Sound/SoundEmitter3DRing.hpp"
#include "Library/Sound/SoundEmitter3DSphere.hpp"
#include "Library/Sound/SoundEmitterAmbient.hpp"
#include "Library/Sound/SoundPosition.hpp"
#include "Library/Sound/SoundPosition3D.hpp"
#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Library/Sound/SoundSourceBox2f.hpp"
#include "Library/Sound/SoundSourceRadius.hpp"
#include "Library/Sound/SoundSourceVector3f.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SeEmitterSourceFactory::SeEmitterSourceFactory()
{
    mDefaultSourceName = NULL;
}

al::SoundEmitter* al::SeEmitterSourceFactory::createEmitter(al::SoundPosition* position, al::SoundSource* source)
{
    void* newEmitter;
    al::SoundPosition* soundPosition = position;
    al::SoundSource* soundSource = source;
    const char* name = getDefaultSourceName();
    if (soundSource) name = soundSource->mName;
    void* emitter = NULL;
    if (!al::isEqualString(name, "\212\302\213\253\211\271\214\271" /* 環境音源 */)) {
        if (!al::isEqualString(name, "\202\122\202\143\223\137\211\271\214\271" /* ３Ｄ点音源 */)) {
            if (!al::isEqualString(name, "\202\122\202\143\213\205\211\271\214\271" /* ３Ｄ球音源 */)) {
                if (!al::isEqualString(name, "\202\122\202\143\220\374\211\271\214\271" /* ３Ｄ線音源 */)) {
                    if (!al::isEqualString(name, "\202\122\202\143\225\275\226\312\222\267\225\373\214\140\211\271\214\271" /* ３Ｄ平面長方形音源 */)) {
                        if (!al::isEqualString(name, "\202\122\202\143\203\212\203\223\203\117\211\271\214\271" /* ３Ｄリング音源 */)) return (al::SoundEmitter*)emitter;
                        if (!sead::IsDerivedFrom<al::SoundSourceRadius>((C_003F3870*)soundSource)) soundSource = NULL;
                        if (!sead::IsDerivedFrom<al::SoundPosition3DMtx>(soundPosition)) soundPosition = NULL;
                        if (!soundPosition || !soundSource) return (al::SoundEmitter*)emitter;
                        void* p2 = operator new(0x5C);
                        if (!p2) return (al::SoundEmitter*)emitter;
                        new (p2) al::SoundEmitter3DRing((al::SoundPosition3DMtx*)soundPosition, (f32*)((u8*)soundSource + 0x8));
                        newEmitter = p2;
                    } else {
                        if (!sead::IsDerivedFrom<al::SoundSourceBox2f>((C_003F3870*)soundSource)) soundSource = NULL;
                        if (!sead::IsDerivedFrom<al::SoundPosition3DMtx>(soundPosition)) soundPosition = NULL;
                        if (!soundPosition || !soundSource) return (al::SoundEmitter*)emitter;
                        void* p5 = operator new(0x5C);
                        if (!p5) return (al::SoundEmitter*)emitter;
                        new (p5) al::SoundEmitter3DRect((al::SoundPosition3DMtx*)soundPosition, (al::SoundRect*)((u8*)soundSource + 0x8));
                        newEmitter = p5;
                    }
                } else {
                    if (!sead::IsDerivedFrom<al::SoundSourceVector3f>((C_003F3870*)soundSource)) soundSource = NULL;
                    if (!sead::IsDerivedFrom<al::SoundPosition3DMtx>(soundPosition)) soundPosition = NULL;
                    if (!soundPosition || !soundSource) return (al::SoundEmitter*)emitter;
                    newEmitter = operator new(0x48);
                    if (!newEmitter) return (al::SoundEmitter*)emitter;
                    new (newEmitter) al::SoundEmitter3DLine((al::SoundPosition3DMtx*)soundPosition, (sead::Vector3f*)((u8*)soundSource + 0x8));
                }
            } else {
                if (!sead::IsDerivedFrom<al::SoundSourceRadius>((C_003F3870*)soundSource)) soundSource = NULL;
                void* p7 = operator new(0x28);
                if (!p7) goto L17A;
                if (!sead::IsDerivedFrom<al::SoundPosition3D>(soundPosition)) soundPosition = NULL;
                new (p7) al::SoundEmitter3DSphere((al::SoundPosition3D*)soundPosition, (f32*)((u8*)soundSource + 0x8));
                newEmitter = p7;
            }
        } else {
            void* p9 = operator new(0x18);
            if (!p9) goto L17A;
            if (!sead::IsDerivedFrom<al::SoundPosition3D>(soundPosition)) soundPosition = NULL;
            newEmitter = p9;
            new (newEmitter) al::SoundEmitter3DPoint((al::SoundPosition3D*)soundPosition);
        }
    } else {
        void* p10 = operator new(16);
        if (!p10) return (al::SoundEmitter*)emitter;
        new (p10) al::SoundEmitterAmbient();
        newEmitter = p10;
    }
    emitter = newEmitter;
L17A:;
    if (emitter) {
        vcall<void>(emitter, 0x0);
        return (al::SoundEmitter*)emitter;
    }
    return (al::SoundEmitter*)emitter;
}

const char* al::SeEmitterSourceFactory::getDefaultSourceName()
{
    return mDefaultSourceName;
}
