const char16* al::MessageHolder::getText(const char* label)
{
    static const char16 cNoText[] = {'N', 'U', 'L', 'L', 0};

    const char* text = LMS_GetTextByLabel(mMessageSet->mBinary, label);
    if (!text) return cNoText;
    return (const char16*)text;
}
