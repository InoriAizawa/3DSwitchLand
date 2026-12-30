void glUniform3i(s32 location, s32 x, s32 y, s32 z)
{
    s32 values[3];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    nngx::setUniformInts(location, values, 3, 1);
}
