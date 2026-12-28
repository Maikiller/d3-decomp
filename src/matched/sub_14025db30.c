struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413ee858[];

int sub_14025db30(int key)
{
    for (unsigned i = 0; i < 2; ++i) {
        if (key == g_1413ee858[i].key)
            return 1;
    }
    return 0;
}
