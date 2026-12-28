struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413edeb0[];

int sub_14025da00(int key)
{
    for (unsigned i = 0; i < 7; ++i) {
        if (key == g_1413edeb0[i].key)
            return g_1413edeb0[(int)i].value;
    }
    return -1;
}
