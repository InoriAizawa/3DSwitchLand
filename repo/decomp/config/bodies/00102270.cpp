void sead::GameFrameworkCtrStereo::initializeGraphicsSystem(sead::Heap* heap, const sead::Vector2f& upperSize, const sead::Vector2f& lowerSize)
{
    sead::Vector2f vector;
    sead::Heap* previousHeap;
    f32 y;
    void* gfxMemoryMgr2;
    if (!heap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(heap);
    }
    sead::GfxMemoryMgrCtr* gfxMemoryMgr = mCreateArg.mGfxMemoryMgr;
    if (!gfxMemoryMgr) {
        u32 gfxHeapSize = mCreateArg.mGfxHeapSize;
        vector.x = 0.0f;
        sead::Heap* gfxHeap = create(gfxHeapSize, "sead::DefaultGfxMemoryMgrCtr", heap, 1, bits(vector.x));
        void* p = newFromHeap(0x24, gfxHeap, 4);
        if (!p) {
            gfxMemoryMgr2 = NULL;
        } else {
            new (p) sead::DefaultGfxMemoryMgrCtr(gfxHeap);
            gfxMemoryMgr2 = p;
        }
        field<u8>(gfxMemoryMgr2, 0x4) = 1;
        sGfxMemoryMgr = (sead::GfxMemoryMgrCtr*)gfxMemoryMgr2;
        nngxInitialize((void*)&allocGraphicsMemory, (void*)&freeGraphicsMemory);
        field<u8>(gfxMemoryMgr2, 0x4) = 0;
    } else {
        gfxMemoryMgr->mIsInitializing = true;
        sGfxMemoryMgr = mCreateArg.mGfxMemoryMgr;
        nngxInitialize((void*)&allocGraphicsMemory, (void*)&freeGraphicsMemory);
        mCreateArg.mGfxMemoryMgr->mIsInitializing = false;
    }
    s32 i = 0;
    do {
        s32 commandBufferSize = mCreateArg.mCommandBufferSize;
        s32 commandRequestNum = mCreateArg.mCommandRequestNum;
        nngxGenCmdlists(1, (s32*)&vector);
        nngxBindCmdlist(bits(vector.x));
        nngxCmdlistStorage(commandBufferSize, commandRequestNum);
        s32 v14 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v14, 0xE4) = bits(vector.x);
    } while (i < 2);
    for (s32 j = 0; j < 2; j++) {
        nngxBindCmdlist(mCommandLists[j]);
        nngxSetCmdlistCallback((void*)&onCmdlistDone);
        nngxEnableCmdlistCallback(-1);
    }
    nngxBindCmdlist(mCommandLists[0]);
    vector.x = flt(mCreateArg.mDisplayBufferFormat);
    vector.y = flt(mCreateArg.mUpperWidth);
    s32 displayHeight = mCreateArg.mUpperHeight;
    nngxGenDisplaybuffers(3, &mUpperLeftDisplayBuffers[0]);
    nngxActiveDisplay(0x400);
    for (s32 k = 0; (u32)k < 3; k++) {
        nngxBindDisplaybuffer(mUpperLeftDisplayBuffers[k]);
        nngxDisplaybufferStorage(bits(vector.x), bits(vector.y), displayHeight, 0x10000);
    }
    vector.x = flt(mCreateArg.mDisplayBufferFormat);
    vector.y = flt(mCreateArg.mLowerWidth);
    s32 displayHeight2 = mCreateArg.mLowerHeight;
    nngxGenDisplaybuffers(3, &mLowerDisplayBuffers[0]);
    nngxActiveDisplay(0x401);
    for (s32 m = 0; (u32)m < 3; m++) {
        nngxBindDisplaybuffer(mLowerDisplayBuffers[m]);
        nngxDisplaybufferStorage(bits(vector.x), bits(vector.y), displayHeight2, 0x10000);
    }
    nngxActiveDisplay(0x401);
    s32 n = 0;
    do {
        s32 v42 = (s32)((u8*)this + n * 4);
        nngxBindDisplaybuffer(field<s32>(v42, 0x104));
        nngxGetDisplaybufferParameteri(0x600, (s32*)&vector);
        n++;
        field<s32>(v42, 0x28) = bits(vector.x);
    } while (n < 3);
    s32 lowerWidth = mCreateArg.mLowerWidth;
    s32 upperWidth = mCreateArg.mUpperWidth;
    s32 upperHeight = mCreateArg.mUpperHeight;
    if (upperWidth <= lowerWidth) upperWidth = lowerWidth;
    s32 lowerHeight = mCreateArg.mLowerHeight;
    s32 rowSize = upperWidth << 2;
    if (upperHeight <= lowerHeight) upperHeight = lowerHeight;
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr2 = sGfxMemoryMgr;
    mRenderBuffer.mColorAddress = vcall<s32>(sGfxMemoryMgr2, 0x4, 0x20000, 0x103, 0, rowSize * upperHeight);
    mRenderBuffer.mColorFormat = 0;
    mRenderBuffer.mIsBlock32 = false;
    mRenderBuffer.mColorWidth = upperWidth;
    mRenderBuffer.mColorHeight = upperHeight;
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr3 = sGfxMemoryMgr;
    mRenderBuffer.mDepthAddress = vcall<s32>(sGfxMemoryMgr3, 0x4, 0x30000, 0x103, 0, rowSize * upperHeight);
    mRenderBuffer.mDepthFormat = 3;
    mRenderBuffer.mDepthWidth = upperWidth;
    mRenderBuffer.mDepthHeight = upperHeight;
    mRenderBuffer.mWidth = upperWidth;
    mRenderBuffer.mHeight = upperHeight;
    void* upperFrameBuffer = newFromHeap(0x64, heap, 4);
    void* p5 = upperFrameBuffer;
    if (p5) {
        y = upperSize.y;
        vector.y = upperSize.x;
        vector.x = y;
        new (p5) sead::FrameBufferCtr(&mRenderBuffer, &vector, p5, (f32)mCreateArg.mUpperX, (f32)mCreateArg.mUpperY, 240.0f, 400.0f);
        upperFrameBuffer = p5;
    }
    mUpperFrameBuffer = (sead::FrameBufferCtr*)upperFrameBuffer;
    void* lowerFrameBuffer = newFromHeap(0x64, heap, 4);
    if (lowerFrameBuffer) {
        void* y2 = (void*)bits(lowerSize.y);
        vector.y = lowerSize.x;
        vector.x = flt((s32)y2);
        new (lowerFrameBuffer) sead::FrameBufferCtr(&mRenderBuffer, &vector, y2, (f32)mCreateArg.mLowerX, (f32)mCreateArg.mLowerY, 240.0f, 320.0f);
    }
    mLowerFrameBuffer = (sead::FrameBufferCtr*)lowerFrameBuffer;
    sead::bindFrameBuffer(mUpperFrameBuffer);
    void* graphics = newFromHeap(0x100, heap, 4);
    if (graphics) new (graphics) sead::GraphicsCtr();
    sGraphics = (sead::GraphicsCtr*)graphics;
    ((sead::GraphicsCtr*)graphics)->initialize();
    (s32&)vector.x = 0x10000;
    s32 upperWidth2 = mCreateArg.mUpperWidth;
    s32 upperHeight2 = mCreateArg.mUpperHeight;
    s32 displayBufferFormat = mCreateArg.mDisplayBufferFormat;
    nngxGenDisplaybuffers(3, &mUpperRightDisplayBuffers[0]);
    nngxActiveDisplay(0x410);
    for (s32 v63 = 0; (u32)v63 < 3; v63++) {
        nngxBindDisplaybuffer(mUpperRightDisplayBuffers[v63]);
        nngxDisplaybufferStorage(displayBufferFormat, upperWidth2, upperHeight2, bits(vector.x));
    }
    nngxSetDisplayMode(0x702);
    sead::Heap* heap4 = previousHeap;
    if ((u32)(s32)previousHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap4);
}
