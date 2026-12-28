typedef struct O O;
void sub_140113190(int a);
int sub_1404ef840(void);
int sub_1403c0530(O *o);
void sub_1404ef660(void);
void sub_1403c0060(O *o);
void sub_1403bf890(O *o);
void sub_1403c0540(O *o);
void sub_14058ebb0(int a);
void sub_1404ef6a0(void);
void sub_1403c11a0(O *o);
#define I(off) (*(int*)((char*)o+(off)))
void sub_1403c0a20(O *o)
{
    void (*cb)(void*);
    if (*((unsigned char*)o+0xc58) & 4) sub_140113190(0);
    if (sub_1404ef840() && !sub_1403c0530(o)) {
        if (I(0xca8)) {
            sub_1404ef660();
            sub_1403c0060(o);
            sub_1403bf890(o);
            sub_1403c0540(o);
            I(0xca8) = 0;
        } else {
            sub_1403c0060(o);
            sub_14058ebb0(0);
        }
        sub_1404ef6a0();
        sub_1403c11a0(o);
    }
    cb = *(void (**)(void*))((char*)o+0xcc8);
    if (cb) cb((char*)o+0x30);
}
