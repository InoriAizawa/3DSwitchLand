void glUniform2i(s32 location, s32 x, s32 y)
{
    s32 values[2];
    values[0] = x;
    values[1] = y;
    nngx::setUniformInts(location, values, 2, 1);
}
