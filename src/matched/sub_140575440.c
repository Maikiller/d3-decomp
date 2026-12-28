void sub_140de33f0(void* p);
char* sub_140116000(void* p);
void sub_1406043b0(void* p);
void* sub_140115e50(void* p);
void sub_1405f3150(void* p);
void* sub_14056df00(void* p);
void sub_14067a9a0(void* p);
void* sub_14056df10(void* p);
typedef void (*f6)(void*);
void sub_140574d80(void* p);
void sub_140575170(void* p);
void sub_140575270(void* p);
void sub_140574ed0(void* p);
void sub_1405dce90(void* p);
void sub_1405ddad0(void* p);
void sub_140575440(char* o)
{
    void* v;
    sub_140de33f0(*(void**)(o + 0x430));
    sub_1406043b0(sub_140116000(o) + 0x408);
    sub_1405f3150(sub_140115e50(o));
    sub_14067a9a0(sub_14056df00(o));
    v = sub_14056df10(o);
    (*(f6**)v)[0x88/8](v);
    sub_140574d80(o);
    sub_140575170(o);
    sub_140575270(o);
    sub_140574ed0(o);
    sub_1405dce90(o + 0xd60);
    sub_1405ddad0(o + 0xd90);
}
