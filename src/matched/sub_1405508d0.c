typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_1401ba430(void *out, void *a, void *b);
int sub_14019cd20(void *p);
void *sub_140197c40(void *p);
struct X { void m(int a); };
static __forceinline __declspec(code_seg(".text$zz")) void W(int a, void *p) { ((X *)p)->m(a); }
void sub_1401ff980(void *p);
void sub_14017db80(void *p);
extern char g_141060d38;
struct __declspec(code_seg(".text$zz")) S { char x[0x18]; __forceinline ~S() { sub_14017db80(this); } };
struct __declspec(code_seg(".text$zz")) L { char x[0x18]; __forceinline ~L() { sub_1401ff980(this); } };
struct __declspec(code_seg(".text$zz")) M { char p[8]; S s1; S s2; L l; };
struct __declspec(code_seg(".text$zz")) Obj {
    char name[0x208];
    M m;
    virtual __declspec(code_seg(".text$mn")) ~Obj();
};
__declspec(code_seg(".text$mn")) Obj::~Obj()
{
    char buf[0x210];
    sub_1401ba430(buf, name, &g_141060d38);
    if (sub_14019cd20(buf)) W(0, sub_140197c40(buf));
}
