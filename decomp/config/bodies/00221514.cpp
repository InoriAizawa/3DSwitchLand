// The GPU's own floats: a sign, seven bits of exponent and sixteen of the number.
static u32 toFloat24(f32 value)
{
    const u32 word = bits(value);
    const u32 sign = word >> 31 << 23;
    s32 exponent = word & 0x7FFFFFFF;
    if (exponent != 0) exponent = (word << 1 >> 24) - 64;
    if (exponent < 0) return sign;
    return sign | exponent << 16 | word << 9 >> 16;
}

// Makes the commands for all attributes of a vertex: first those that come from streams, then those that are the same for all vertices.
u32* nn::gr::Vertex::makeEnableCommand(u32* command)
{
    enum {
        cCommand_InputNum = 0,
        cCommand_AttributeNum = 2,
        cCommand_Registers = 4,                                             // eight attributes in the first word, the others two words on
        cCommand_Base = 8,
        cCommand_StreamHeader = 9,
        cCommand_Formats = 10,
        cCommand_FormatsHigh = 11,
        cCommand_Streams = 12,
    };

    s32 attributeNum = 0;
    command[1] = 0x000B02B9;
    command[3] = 0x00010242;
    command[cCommand_Registers] = 0;
    command[5] = 0x000F02BB;
    command[cCommand_Registers + 2] = 0;
    command[7] = 0x000F02BC;
    const u32 base = sVertexBufferBase;
    command[cCommand_Base] = base;
    command[cCommand_Formats] = 0;                                          // the second word stays: what is added has to find it empty

    u32* out = &command[cCommand_Streams];
    s32 streamNum = 0;
    for (s32 i = 0; i < 12; i++) {
        const nn::gr::VertexStream& stream = mStreams[i];
        if (stream.mAddress == 0) continue;

        streamNum++;
        u32 components[2] = { 0, 0 };
        s32 stride = 0;
        s32 elementNum = 0;
        for (; elementNum < 12 && stream.mSizes[elementNum] != 0; elementNum++) {
            const s32 size = stream.mSizes[elementNum];
            const s32 elementShift = elementNum % 8 * 4;
            stride += size;
            if (stream.mRegisters[elementNum] < 0) {                        // a gap of so many words
                components[elementNum / 8] |= ((u32)size / 4 + 11) << elementShift;
                continue;
            }
            components[elementNum / 8] |= attributeNum << elementShift;
            const s32 shift = attributeNum % 8 * 4;
            command[cCommand_Formats + attributeNum / 8] |= stream.mFormats[elementNum] << shift;
            u32& registers = command[cCommand_Registers + attributeNum / 8 * 2];
            registers = registers & ~(0xF << shift) | stream.mRegisters[elementNum] << shift;
            attributeNum++;
        }
        *out++ = stream.mAddress - base * 8;
        *out++ = components[0];
        *out++ = components[1] | stride << 16 | elementNum << 28;
    }
    command[cCommand_StreamHeader] = 0x800F0200 | (streamNum * 3 + 2) << 20;
    if (streamNum % 2 != 0) *out++ = 0;

    for (s32 i = 11; i >= 0; i--) {
        const nn::gr::VertexConstant& constant = mConstants[i];
        if (!constant.mIsEnabled) continue;

        *out++ = attributeNum;
        *out++ = 0x803F0232;
        *out++ = toFloat24(constant.mValues[3]) << 8 | toFloat24(constant.mValues[2]) >> 16;
        *out++ = toFloat24(constant.mValues[2]) << 16 | toFloat24(constant.mValues[1]) >> 8;
        *out++ = toFloat24(constant.mValues[1]) << 24 | toFloat24(constant.mValues[0]);
        *out++ = 0;

        const s32 shift = attributeNum % 8 * 4;
        u32& registers = command[cCommand_Registers + attributeNum / 8 * 2];
        registers = registers & ~(0xF << shift) | i << shift;
        command[cCommand_FormatsHigh] |= 1 << (attributeNum + 16);
        attributeNum++;
    }

    command[cCommand_InputNum] = 0xA0000000 | attributeNum - 1;
    command[cCommand_AttributeNum] = attributeNum - 1;
    command[cCommand_FormatsHigh] |= attributeNum - 1 << 28;
    return out;
}
