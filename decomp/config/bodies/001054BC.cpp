enum { cResult_OutOfMemory = 0xD8604659 };

// One byte, whatever it holds.
struct EmptyPath
{
    EmptyPath() : mData(this), mSize(1) {}

    const void* mData;
    u32 mSize;
};

static nn::fs::RomFsArchive* makeRomFsArchive()
{
    nn::fs::RomFsArchive* memory = nn::fs::RomFsArchive::allocate();
    if (memory == NULL) return NULL;
    __aeabi_memclr(memory, sizeof(nn::fs::RomFsArchive));
    return new (memory) nn::fs::RomFsArchive();
}

static nn::fs::ServerFile* makeServerFile(s32 handle)
{
    nn::fs::ServerFile* file = new (sServerFileHeap.alloc()) nn::fs::ServerFile;
    if (file != NULL) {
        file->mHandle = handle;
    } else {
        s32 unused;
        ::svc<0x23, 0x1>(unused, handle);                                      // CloseHandle
    }
    return file;
}

// Opens the game's own files.
static s32 initializeFromRom(nn::fs::RomFsArchive* archive, s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache)
{
    enum { cArchive_Rom = 3 };
    enum { cPath_Empty = 1, cPath_Binary = 2 };
    enum { cOpenMode_Read = 1 };

    EmptyPath archivePath;
    const s32 filePath[3] = { 0, 0, 0 };
    s32 session = sFsSession;
    s32 handle = 0;
    s32 result = nn::fs::ipcOpenFileDirectly(&session, &handle, 0, cArchive_Rom, cPath_Empty, archivePath.mData, archivePath.mSize, cPath_Binary, filePath, sizeof(filePath), cOpenMode_Read, 0);
    if (result < 0) return result;

    nn::fs::ServerFile* file = makeServerFile(handle);
    if (file == NULL) return cResult_OutOfMemory;
    result = archive->initialize(file, maxFile, maxDirectory, buffer, bufferSize, usesCache);
    if (result < 0) {
        file->destroy();
        return result;
    }
    return 0;
}

s32 nn::fs::openRomArchive(nn::fs::RomFsArchive** outArchive, s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache)
{
    nn::fs::RomFsArchive* archive = makeRomFsArchive();
    if (archive == NULL) return cResult_OutOfMemory;
    s32 result = initializeFromRom(archive, maxFile, maxDirectory, buffer, bufferSize, usesCache);
    if (result < 0) {
        archive->destroy();
        return result;
    }
    *outArchive = archive;
    return 0;
}
