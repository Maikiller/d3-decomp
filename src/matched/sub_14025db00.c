struct Record { int key; int fields[5]; };
extern struct Record g_1413ee890[];

int sub_14025db00(int key)
{
    for (unsigned i = 0; i < 5; ++i) {
        if (key == g_1413ee890[i].key) {
            return 1;
        }
    }
    return 0;
}
