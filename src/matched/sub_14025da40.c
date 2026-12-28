struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413ede00[];

int sub_14025da40(int key)
{
    for (unsigned i = 0; i < 7; ++i) {
        if (key == g_1413ede00[i].key)
            return g_1413ede00[(int)i].value;
    }
    return -1;
}
