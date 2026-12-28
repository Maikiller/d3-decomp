struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413ee3d0[];

int sub_14025db90(int key)
{
    for (unsigned i = 0; i < 0xf; ++i) {
        if (key == g_1413ee3d0[i].key)
            return 1;
    }
    return 0;
}
