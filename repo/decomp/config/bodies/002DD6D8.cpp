sead::MainFileDevice::~MainFileDevice()
{
    if (mFileDevice) {
        delete mFileDevice;
        mFileDevice = NULL;
    }
}
