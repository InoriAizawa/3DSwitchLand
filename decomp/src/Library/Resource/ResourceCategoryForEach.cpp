#include "Library/Resource/ResourceCategoryForEach.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "System/SafeString.hpp"

// Nothing is left to do for a node: the map gets all of them back at once.
void sead::StrTreeMap::eraseNodeForClear_(sead::StrTreeMapNode* node)
{

}

void al::ResourceShaderSetter::setup(sead::StrTreeMapNode* node)
{
    nw::gfx::ResGraphicsFile** shaderFile = mShaderFile;
    void* value = node->mValue;
    sead::FormatFixedSafeString<256> string("%s.bcmdl", al::getBaseName(node->mKey.cstr()));
    if (((al::Resource*)value)->isExistFile(string)) al::setupResourceGraphicsFile((al::Resource*)value, string, *shaderFile, false);
}
