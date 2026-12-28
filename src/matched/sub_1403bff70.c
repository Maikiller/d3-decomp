void sub_1403c38f0(void); int sub_1403c2f70(void*, void*); void sub_14051d280(void*, int); int sub_1401fa0e0(void*, int*, void*);
int sub_1403bff70(char *o, int *a, void *c) {
    switch (*a) {
    case 0: sub_1403c38f0(); break;
    case 1: { int r = sub_1403c2f70(o, c); if (r) return r; break; }
    case 3: sub_14051d280(o + 0xc7c, *(int*)(o + 0xc78)); break;
    }
    return sub_1401fa0e0(o, a, c);
}
