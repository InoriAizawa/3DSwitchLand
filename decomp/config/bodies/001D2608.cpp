static const char16 cSlash[] = {'/', 0};

void al::BufferedWideString::copyBaseName(const sead::SafeString& path)
{
    s32 b70[19];
    s32 v9;
    field<s32>(b70, 0x8) = ((sead::WSafeString*)&path)->calcLength() + 1;
    field<s32>(b70, 0x4) = (s32)&path;
    field<s32>(b70, 0x0) = (s32)data_003D9C50;
    field<s32>(b70, 0xC) = (s32)data_003D9C60;
    field<s32>(b70, 0x10) = (s32)cSlash;
    s32 v = field<s32>(b70, 0x8);
    s32 v2 = ((sead::WSafeString*)field<s32>(b70, 0x4))->calcLength();
    if (v != 0) {
        if (v == 1) {
            field<s32>(b70, 0x8) = 0;
        } else if (v >= 0 && v2 + 1 >= v) {
            s32 v3 = v - 2;
            do {
                s32 v4 = field<s32>(field<s32>(b70, 0x4), 0x4) + (v3 << 1);
                if (field<u16>(v4, 0x0) == 0 || ((sead::WSafeString*)((s32)b70 + 0xC))->include(field<u16>(v4, 0x0))) break;
                v3--;
            } while ((u32)(v3 + 1) >= 1);
            field<s32>(b70, 0x8) = v3 + 1;
        }
    }
    s32 v5 = field<s32>(b70, 0x4);
    field<s32>(b70, 0x24) = (s32)data_003D9C50;
    field<s32>(b70, 0x28) = v5;
    field<s32>(b70, 0x2C) = field<s32>(b70, 0x8);
    field<s32>(b70, 0x30) = (s32)data_003D9C60;
    sead::WSafeString* wSafeString = (sead::WSafeString*)field<s32>(b70, 0x28);
    s32 v6 = field<s32>(b70, 0x2C);
    field<s32>(b70, 0x34) = field<s32>(b70, 0x10);
    s32 v7 = wSafeString->calcLength();
    if (v6 >= 0 && v7 >= v6) {
        for (;;) {
            s32 v8 = field<s32>(field<s32>(b70, 0x28), 0x4) + (v6 << 1);
            if (field<u16>(v8, 0x0) == 0 || ((sead::WSafeString*)((s32)b70 + 0x30))->include(field<u16>(v8, 0x0))) break;
            v6++;
        }
        v9 = v6 + 1;
        field<s32>(b70, 0x2C) = v9;
    } else {
        v9 = field<s32>(b70, 0x2C);
    }
    s32 v10 = field<s32>(b70, 0x8);
    sead::WSafeString* wSafeString2 = (sead::WSafeString*)field<s32>(b70, 0x4);
    s32 v11 = v9 - v10 - 1;
    const char16* stringTop = (const char16*)wSafeString2->calcLength();
    const char16* p = (const char16*)v10;
    s32 v12 = 0;
    if ((s32)p >= v12) {
        p = stringTop;
        v12 = v10;
        if ((s32)p >= v12) stringTop = wSafeString2->mStringTop;
    }
    field<s32>(b70, 0x38) = (s32)data_003D9C60;
    field<s32>(b70, 0x3C) = (s32)((s32)p < v12 ? sEmptyWideString.mStringTop : &stringTop[v10]);
    ((sead::WBufferedSafeString*)this)->copy(*(sead::WSafeString*)((s32)b70 + 0x38), v11);
}
