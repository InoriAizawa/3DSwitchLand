void nn::applet::prepareToCloseApplicationThread()
{
    nn::applet::ipcPrepareToCloseApplication(sCancelsPreload);
}
