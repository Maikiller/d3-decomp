typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
bool sub_140113ef0(void*); extern "C" void* sub_140175c00(u64, int, const char*, int);
extern char g_140fce128[]; extern char g_141072550[]; extern char g_140fea350[]; void sub_14062fcd0();
struct Q{ u64 x, y; }; struct B{ void* a; Q q; };
struct R{ void* f; void* vt; B* p; };
R* sub_1406084b0(R* o, B* s){ if(sub_140113ef0(s)){ o->f=0; o->vt=g_140fce128; } else { o->f=(void*)sub_14062fcd0; o->vt=g_141072550; B* n=(B*)sub_140175c00(0x18,0x8,g_140fea350,0x3b); n->a=s->a; n->q=s->q; o->p=n; } return o; }
