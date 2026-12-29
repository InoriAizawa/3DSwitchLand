s32 nw::gfx::setGeometryShaderCommand(bool isUse)
{
    sGeometryShaderCommands[44] = isUse ? 2 : 0;
    sCommandPointer = nw::gfx::copyCommands78(sCommandPointer, &sGeometryShaderCommands[0]);
    return 0x138;
}
