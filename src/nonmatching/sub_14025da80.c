struct Record { int prefix[4]; int key; int fields[3]; };
extern struct Record g_1413ee2b0[];

int sub_14025da80(int key, int *out)
{
    for (unsigned i = 0; i < 6; ++i) {
        if (key == g_1413ee2b0[i].key) {
            if (out)
                *out = g_1413ee2b0[i].fields[1];
            return g_1413ee2b0[i].fields[0];
        }
    }
    if (out)
        *out = 0;
    return 0;
}
