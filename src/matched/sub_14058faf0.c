typedef struct U U;
typedef struct { void *q; void *a; void (*rel)(void*); } Vt;
typedef struct { Vt *vt; } Obj;
extern char byte_1416dcc9e, byte_1416dcb20;
extern void *qword_1416dcc80, *qword_1416dcc90, *qword_1416dd998;
extern Obj *qword_1416dcb18;
void sub_1405902f0(void);
void sub_140db980c(void *a, void *b);
__declspec(dllimport) int __stdcall FreeThing(void *h);
__declspec(dllimport) void __stdcall CoUninit(void);
void sub_14058faf0(void)
{
    if (byte_1416dcc9e) {
        sub_1405902f0();
        if (qword_1416dcc80) sub_140db980c(qword_1416dcc80, qword_1416dcc90);
        qword_1416dcc80 = 0;
        qword_1416dcc90 = 0;
        if (qword_1416dd998) { FreeThing(qword_1416dd998); qword_1416dd998 = 0; }
        if (qword_1416dcb18) { qword_1416dcb18->vt->rel(qword_1416dcb18); qword_1416dcb18 = 0; }
        if (byte_1416dcb20) CoUninit();
        byte_1416dcb20 = 0;
        byte_1416dcc9e = 0;
    }
}
