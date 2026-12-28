typedef struct G { char p0[0x20]; unsigned int n; } G;
extern G *g_1416f5250;
void *sub_1401da580(void); void **sub_140197f30(void); void sub_1401dba20(void*, int); void sub_1401db370(void*, int);
void sub_140361bb0(char *o) {
    int i;
    if (*(unsigned char*)(o + 0xa60) & 2) {
        void *x = sub_1401da580();
        if (*sub_140197f30() == *(void**)(o + 0x30)) sub_1401dba20(x, *(int*)(o + 0x4d0) & 1);
        else sub_1401db370(x, 0);
    }
    i = *(int*)(o + 0x12104);
    if (i != -1 && g_1416f5250->n > (unsigned)(i + 1)) *(long long*)(o + 0x12100) = -1;
}
