void al::MessageHolder::init(const char* archivePath, const char* name)
{
    al::Resource* resource = al::findOrCreateResource(sead::SafeString(archivePath));
    sead::FormatFixedSafeString<128> string("%s.msbt", name);
    void* file = resource->getFile(string);
    mMessageSet->init(file, NULL);
}
