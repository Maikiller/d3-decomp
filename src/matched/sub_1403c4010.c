typedef unsigned long long u64;
u64* sub_1401ba3b0(void);
void* sub_140197fc0(void*);
char* sub_140197fb0(void*);
void sub_140412e30(void*, int, int, int, int);
void sub_140412f20(void*, int, int);
void sub_1403c4010(char* o)
{
    if (*(u64*)(o + 0xc70) != *sub_1401ba3b0()) {
        if (*(u64*)(o + 0xa68) != *sub_1401ba3b0()) {
            float a = *(float*)(o + 0x508);
            char* p = (char*)sub_140197fc0(o + 0xa68);
            float h = *(float*)(p + 0x508);
            char* q = sub_140197fb0(o + 0xc70);
            float d = h - a;
            if (!(d >= 1e-6f)) sub_140412e30(q, 0, 0, 0, 1);
            else {
                sub_140412e30(q, 0, (int)d, *(int*)(q + 0xa68), 1);
                sub_140412f20(q, 0xa, (int)a);
            }
        }
    }
}
