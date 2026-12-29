#include "Library/Layout/SimpleLayoutAppear.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

void al::SimpleLayoutAppear::appear()
{
    al::startLayoutAnim(this, "Appear");
    al::LayoutActor::appear();
}

al::SimpleLayoutAppear::SimpleLayoutAppear(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix)
    : al::LayoutActor(name)
{
    al::initLayoutActor(this, info, archiveName, suffix);
}
