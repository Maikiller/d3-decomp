typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
int sub_140120230(void *p);
void sub_140175470(void *p);
struct Ref { char p0[8]; void (*fn)(void *); char p1[8]; char data[1]; };
void sub_140371160(void *p);
void sub_140173530(void *p);
void sub_14017fa50(void *p, int n);
void sub_140172f30(void *p);
struct __declspec(code_seg(".text$zz")) F { void *p; i64 pad; __forceinline ~F() { p = 0; } };
struct __declspec(code_seg(".text$zz")) E { char x[0x28]; __forceinline ~E() { sub_140172f30(this); } };
struct __declspec(code_seg(".text$zz")) C : F { E e; __forceinline ~C() { sub_14017fa50(this, 0); } };
struct __declspec(code_seg(".text$zz")) D { char x[8]; __forceinline ~D() { sub_140173530(this); } };
struct __declspec(code_seg(".text$zz")) B0 { char p0[0x10]; C c; D d; };
struct __declspec(code_seg(".text$zz")) B : B0 { __forceinline ~B() { sub_140371160(this); } };
struct __declspec(code_seg(".text$zz")) Obj {
    B b;
    char pad[0x2a0 - 8 - sizeof(B)];
    Ref *ref;
    virtual __declspec(code_seg(".text$mn")) ~Obj();
};
__declspec(code_seg(".text$mn")) Obj::~Obj()
{
    if (ref) {
        if (!sub_140120230((char *)ref + 0x10)) {
            Ref *r = ref;
            r->fn(r->data);
            sub_140175470(r);
        }
        ref = 0;
    }
}
