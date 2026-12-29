void start()
{
    clearBss();
    nninitLocale();
    nninitSystem();
    nninitStartUp();
    __cpp_initialize__aeabi_();
    nninitCallStaticInitializers();
    nninitSetup();
    nnMain();
    nn::svc::ExitProcess();
}
