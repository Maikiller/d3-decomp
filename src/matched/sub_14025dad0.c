struct Entry { int key, value; __int64 data[2]; };
extern struct Entry g_1413ee908[];

int sub_14025dad0(int key)
{
    for (unsigned i = 0; i < 2; ++i) {
        if (key == g_1413ee908[i].key)
            return 1;
    }
    return 0;
}
