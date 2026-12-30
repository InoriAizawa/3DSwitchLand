ExceptionGlobals* __cxa_get_globals()
{
    ExceptionGlobals** address = getExceptionGlobalsAddress();
    ExceptionGlobals* globals = *address;
    if (!globals) {
        globals = (ExceptionGlobals*)malloc(sizeof(ExceptionGlobals));
        if (!globals) abort();
        *address = globals;
        globals->mUncaughtNum = 0;
        globals->mUnexpectedHandler = NULL;
        globals->mTerminateHandler = (void*)abortProgram;
        globals->mIsTerminateCalled = false;
        globals->mCallHook = NULL;
        globals->mCaughtExceptions = NULL;
        globals->mPropagatingExceptions = NULL;
        globals->mEmergencyBuffer = NULL;                                // nothing in the program asks for one
    }
    return globals;
}
