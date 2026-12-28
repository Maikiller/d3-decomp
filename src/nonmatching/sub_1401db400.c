extern void sub_1401dfdf0(void *, int);
extern __int64 g_1413e1fe0;
extern int sub_140701fe0(int);
extern void sub_1401db550(void *, void *, void *, int);

void sub_1401db400(void *p)
{
    sub_1401dfdf0(p, 14);
    __int64 key = g_1413e1fe0;
    *(int *)&key = sub_140701fe0(0x24f);
    sub_1401db550(p, &key, &g_1413e1fe0, 1);
}
