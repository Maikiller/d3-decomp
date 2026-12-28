__int64 sub_14011fc20(void);
unsigned int sub_140189c10(void* p);
typedef void (*f4)(void*, void*);
void sub_1406c2490(char* o)
{
    if (!*(__int64*)(o + 0xf8))
        *(__int64*)(o + 0xf8) = sub_14011fc20();
    if (o[0x100] && !o[0x101] && *(__int64*)(o + 0xf8) <= sub_14011fc20()) {
        unsigned int r = sub_140189c10(o + 0xf0) % 5;
        *(__int64*)(o + 0xf8) = sub_14011fc20() + (__int64)(int)(r + 1) * 1000000000;
        (*(f4**)o)[4](o, o + 0x138);
    }
}
