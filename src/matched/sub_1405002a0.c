typedef unsigned long long u64;
extern int g_141426370, g_141426390;
void sub_1401ecd20(void*, int);
void sub_1405002a0(char* o, int v)
{
    if (o[0xc58] & 1) {
        void (*fn)(char*) = *(void(**)(char*))(o + 0xf10);
        *(int*)(o + 0xe98) = v;
        if (fn) { fn(o); return; }
        switch (v) {
        case 1:
            *(int*)(o + 0xc08) = g_141426370;
            sub_1401ecd20(o, *(int*)(o + 0xec0));
            if (*(int*)(o + 0xe9c) == 1) *(u64*)(o + 0x4c4) = *(u64*)(o + 0xef0);
            else *(u64*)(o + 0x4c4) = *(u64*)(o + 0xed4);
            break;
        default:
        case 0:
            *(int*)(o + 0xc08) = g_141426390;
            sub_1401ecd20(o, *(int*)(o + 0xea4));
            if (*(int*)(o + 0xe9c) == 1) *(u64*)(o + 0x4c4) = *(u64*)(o + 0xef0);
            else *(u64*)(o + 0x4c4) = *(u64*)(o + 0xeb8);
        }
    }
}
