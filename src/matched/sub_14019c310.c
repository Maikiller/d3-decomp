void *sub_140197e40(void);
void sub_140195980(void*);
void **sub_14036fb10(void);
void sub_1403740d0(void*);
void sub_1403727e0(void*);
void sub_1402f7020(void);
int sub_1406ed110(void);
void sub_140365170(void);
void sub_1401e1a80(int);
void sub_140291fe0(void);
void *sub_1401da580(void);
void sub_1401db370(void*, unsigned char);
static __forceinline void W(int z) { sub_1401db370(sub_1401da580(), z); }
void sub_14019c310(unsigned char a)
{
    void *x;
    sub_140195980(sub_140197e40());
    x = *sub_14036fb10();
    if (a) sub_1403740d0(x); else sub_1403727e0(x);
    sub_1402f7020();
    if (!sub_1406ed110()) {
        sub_140365170();
        sub_1401e1a80(-1);
        sub_140291fe0();
        W(0);
    }
}
