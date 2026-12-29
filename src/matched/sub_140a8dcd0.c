extern unsigned sub_140aa0520(void*);
extern void sub_140c15900(void*);

void sub_140a8dcd0(char *p)
{
    if (sub_140aa0520(p) == *(__int64 *)((char *)p + 0x10)) { *(__int64 *)((char *)p + 0x10) = 0;
    sub_140c15900(p+0x8);
    };
}
