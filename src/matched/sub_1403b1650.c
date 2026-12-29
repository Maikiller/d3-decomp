struct Object { void sub_1403bba40(unsigned); };
extern "C" void sub_1403b1650(Object *p, unsigned n)
{
    if (n != *(unsigned *)((char *)p + 0x41c)) {
        p->sub_1403bba40(n);
        *(unsigned *)((char *)p + 0x41c) = n;
    }
}
