struct Q { char pad[0x30]; unsigned int flags; };
extern "C" void sub_14072f1d0(void **);
extern "C" void sub_14072f140(void **);
extern "C" void sub_140732ba0(void *a, void *b, void **p, Q *q)
{
    if (q->flags & 0x20) { if (*p) sub_14072f1d0(p); }
    else { if (*p) sub_14072f140(p); }
}
