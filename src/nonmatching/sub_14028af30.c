extern char g_14165b058[];
extern char g_14166ec48[];

char * sub_14028af30(int *key)
{
    if (key) {
        char *p = g_14165b058;
        do {
            if (*(int *)(p + 0x208) == *key)
                return p;
            p += 0x3f30;
        } while (p < g_14166ec48);
    }
    return 0;
}
