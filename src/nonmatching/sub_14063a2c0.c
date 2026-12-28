void sub_140175be0(void* p);
struct Tmp {
    void* data; int len; int pad; unsigned __int64 cap;
    __forceinline ~Tmp() { if (!(cap & 0x8000000000000000ULL)) { sub_140175be0(data); *(void* volatile*)&data = 0; } }
};
struct Obj { Tmp get(int b); };
Obj* sub_140634880(void* p);
extern "C" int sub_14063a2c0(char* o)
{
    return sub_140634880(*(void**)(o + 0x558))->get(0).len;
}
