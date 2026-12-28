void sub_140175be0(void* p);
struct Tmp {
    void** data; __int64 n; unsigned __int64 cap;
    __forceinline ~Tmp() { if (!(cap & 0x8000000000000000ULL)) { sub_140175be0(data); *(void* volatile*)&data = 0; } }
};
struct Obj { Tmp get(int b); };
Obj* sub_140634880(void* p);
__int64 sub_140635b00(void* a, void* b, void* c);
extern "C" int sub_14063a410(char* o)
{
    Tmp t = sub_140634880(*(void**)(o + 0x558))->get(0);
    return (int)sub_140635b00(t.data, t.data + t.n, o);
}
