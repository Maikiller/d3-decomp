typedef unsigned long long u64;
typedef struct { char *r; u64 x[3]; } It;
void sub_1403e3d70(void *, It *, void *);
void sub_14017dba0(void *, void *);
int sub_14066fa10(char *a, u64 *k, char *out)
{
    if (*k) {
        It it;
        char *r;
        sub_1403e3d70(a + 0x378, &it, k);
        r = it.r;
        if (r) {
            *(u64 *)out = *(u64 *)(r + 0x10);
            sub_14017dba0(out + 8, r + 0x18);
            sub_14017dba0(out + 0x20, r + 0x30);
            *(int *)(out + 0x38) = *(int *)(r + 0x48);
            return 1;
        }
    }
    return 0;
}
