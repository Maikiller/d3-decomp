typedef void (*Convert)(char *, char **, char *, char **, char *);
extern int sub_140e97260(char *, const char *);
extern int sub_140e93150(char *);
extern void *g_14120a478[];

void *sub_140e92fb0(char *self, char *start, char *end) {
    char buffer[128];
    char *out = buffer;
    (*(Convert *)(self + 0x78))(self, &start, end, &out, buffer + 127);
    if (start != end) return 0;
    *out = 0;
    if (sub_140e97260(buffer, "UTF-16") != 0 && *(int *)(self + 0x88) == 2)
        return self;
    int index = sub_140e93150(buffer);
    if (index != -1) return g_14120a478[index];
    return 0;
}
