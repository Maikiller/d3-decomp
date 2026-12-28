typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
extern "C" void sub_140175be0(void *p);
struct Elem { char x[32]; };
struct Tag {};
void sub_14027eb70(Elem *a, Elem *b, Tag t);
struct __declspec(code_seg(".text$zz")) Arr {
    Elem *p; u64 n; i64 cap;
    __forceinline ~Arr() { Tag t; sub_14027eb70(p, p + n, t); if (cap >= 0) { sub_140175be0(p); p = 0; } }
};
struct Base { virtual ~Base(); };
struct __declspec(code_seg(".text$zz")) Obj : Base {
    char pad[0x1138];
    Arr a; char pad2[8]; Arr b;
    virtual __declspec(code_seg(".text$mn")) ~Obj();
};
__declspec(code_seg(".text$mn")) Obj::~Obj() {}
