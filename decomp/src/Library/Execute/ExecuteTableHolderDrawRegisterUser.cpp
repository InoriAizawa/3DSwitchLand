#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"

#include "Library/Execute/ExecutorListIUseExecutorDraw.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

bool al::ExecuteTableHolderDraw::tryRegisterUser(void* user, const char* listName)
{
    s32 isRegistered = 0;
    s32 i = isRegistered;
    if (mDrawListNum > 0) {
        do {
            al::ExecutorListIUseExecutorDraw* list = mDrawLists[i];
            if (al::isEqualString(list->mName, listName)) {
                list->registerUser(user);
                isRegistered = 1;
            }
            i++;
        } while (mDrawListNum > i);
    }
    return isRegistered;
}
