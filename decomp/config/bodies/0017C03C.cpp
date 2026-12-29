void CourseSelectLayout::setActive(bool isActive)
{
    mMap->setActive(isActive);
    mWorldButton->validateButtons(isActive);

    mLuigiButton->mIsActive = isActive;
    if (isActive && mLuigiButton->mButtonId != -1) {
        mLuigiButton->mButtonGroup->validateButtons();
    } else {
        mLuigiButton->mButtonGroup->invalidateButtons();
    }
}
