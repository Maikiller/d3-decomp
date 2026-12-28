void sub_1401bbf00(void* p);
void sub_140175470(void* p, unsigned __int64 n);
extern void* vt_140fe5c58[];
extern void* vt_140fe5c18[];
char* sub_1401bc630(char* t, unsigned int f)
{
    sub_1401bbf00(t - 0x10);
    *(void**)t = vt_140fe5c58;
    *(void**)t = vt_140fe5c18;
    if (f & 1) sub_140175470(t - 0x80, 0xa0);
    return t - 0x80;
}
