struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413ee150[];

int sub_14025db60(int key)
{
    for (unsigned i = 0; i < 0xf; ++i) {
        if (key == g_1413ee150[i].key)
            return 1;
    }
    return 0;
}
