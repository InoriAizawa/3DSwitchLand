bool al::ByamlIter::tryGetBoolByKey(bool* out, const char* key)
{
    al::ByamlData byamlData;
    if (!getByamlDataByKey(&byamlData, key)) return false;
    if (byamlData.mType != 0xD1 && byamlData.mType != 0xD0) return false;
    *out = byamlData.mValue != 0;
    return true;
}
