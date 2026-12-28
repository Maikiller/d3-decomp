struct O { char pad[8]; volatile int f8; unsigned fc; char pad2[0x254]; unsigned char b264; };
extern "C" void sub_140113190(void *, O *);
extern "C" void sub_1401b3510(O *);
extern "C" void sub_1401b3370(void *a, O *o)
{
    sub_140113190(a, o);
    if (!(o->f8 & 0x20)) sub_1401b3510(o);
    o->fc = (o->b264 & 0x10) ? (o->fc | 2) : (o->fc & ~2);
}
