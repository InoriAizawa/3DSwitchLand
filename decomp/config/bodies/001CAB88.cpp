void MiiIconDrawer::drawDefault(s32 index, MiiTexture* texture)
{
    MiiIconDefault icon(index);
    icon.MiiIcon::load();
    draw(&icon, texture);
}
