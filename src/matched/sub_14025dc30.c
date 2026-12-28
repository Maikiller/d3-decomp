struct Record { int key; int fields[5]; };
extern struct Record g_1413ee938[];

int sub_14025dc30(int key)
{
    for (unsigned i = 0; i < 1; ++i) {
        if (key == g_1413ee938[i].key) {
            return 1;
        }
    }
    return 0;
}
