bool al::isInPane(al::LayoutActor* actor, const char* paneName, const sead::Vector2f& position)
{
    return al::isInPane(al::getPane(actor, sead::SafeString(paneName)), position);
}
