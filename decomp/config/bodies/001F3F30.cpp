static void checkResult(s32 result)
{
    if (result < 0) {
        nn::dbg::callResultPanicHandler(result, "", 0, "");
        nn::dbg::Break(0);
    }
}

// What the console measured at the factory: the raw speed of each axis when it stands still, and when it turns to both sides.
void nn::hid::GyroscopeReader::ReadCalibration()
{
    const f64 cCalibratedDegrees = 936.0;                                   // from one side to the other, in a second

    nn::hid::GyroscopeLowCalibrateParam param;
    checkResult(nn::hid::Ipc::GetGyroscopeLowCalibrateParam(&param));
    const f64 rawPerDegreeX = (param.mPlusX - param.mMinusX) * (1.0 / cCalibratedDegrees);
    const f64 rawPerDegreeY = (param.mPlusY - param.mMinusY) * (1.0 / cCalibratedDegrees);
    const f64 rawPerDegreeZ = (param.mPlusZ - param.mMinusZ) * (1.0 / cCalibratedDegrees);

    f32 rawToDegrees;
    checkResult(nn::hid::Ipc::GetGyroscopeLowRawToDpsCoefficient(&rawToDegrees));
    const f64 coefficient = rawToDegrees;
    mSpeedScale.x = mSpeedScale.y = mSpeedScale.z = 1.0f / ((f32)coefficient * 360.0f);
    mRawScale[0] = coefficient / rawPerDegreeX;
    mRawScale[1] = coefficient / rawPerDegreeY;
    mRawScale[2] = coefficient / rawPerDegreeZ;
    mZeroOffset.x = param.mZeroX;
    mZeroOffset.y = param.mZeroY;
    mZeroOffset.z = param.mZeroZ;
}
