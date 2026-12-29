typedef struct { __int64 fields[3]; } Data;
extern char *sub_140175460(__int64);
char *sub_1402e3b60(void *unused, Data *src) {
    char *p = sub_140175460(0x30);
    *(__int64 *)(p + 0) = 0;
    *(int *)(p + 0x10) = 1;
    *(Data *)(p + 0x18) = *src;
    return p;
}
