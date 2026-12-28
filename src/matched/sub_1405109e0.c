typedef unsigned long long u64;
int sub_14019cd20(void*);
void* sub_140197cf0(void*);
int sub_14022a130(char*, int*, int*);
u64* sub_140229690(void*);
void sub_1401959b0(void);
int sub_1405109e0(char* o, int* k, int* out)
{
    if (sub_14019cd20(o + 0xf60)) {
        void* h = sub_140197cf0(o + 0xf60);
        int t;
        *out = 1;
        t = *k;
        if (t != 7) {
            if (((t - 16) & 0xfffffffd) == 0) *out = 0;
        } else {
            int v;
            *out = 0;
            v = 1;
            if (sub_14022a130(o, &v, k)) {
                if (*(int*)(o + 0xf58)) {
                    u64* p = sub_140229690(h);
                    if (*p != *(u64*)(o + 0x30)) sub_1401959b0();
                }
                return 1;
            }
        }
    }
    return 0;
}
