extern s32 data_003F39D8[];
extern s32 data_00431058[];

void clearBss()
{
    for (s32* word = data_003F39D8; word < data_00431058; ++word) *word = 0;
}
