struct E;
struct S;
struct L;
struct O {
    virtual void v0();
    virtual void v1();
    virtual int size();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void m(S*, int*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
extern "C" const char* sub_14017dce0(void*);
extern "C" void sub_1401102a0(char*, int, const char*, const char*, int);
extern "C" int sub_140115440(const char*, unsigned __int64, int);
extern "C" const char unk_14107bc10[];
#include <string.h>
#pragma intrinsic(strlen)
extern "C" void sub_1406f7970(void* name, S* s, int* crc)
{
    char buf[0x100];
    int n = s->count;
    sub_1401102a0(buf, 0x100, unk_14107bc10, sub_14017dce0(name), n);
    *crc = sub_140115440(buf, strlen(buf), *crc);
    s->obj->m(s, crc);
}
