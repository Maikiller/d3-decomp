void sub_1403156a0(void *);
void cleanup(void *);

extern "C" void sub_140315830(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1403156a0(p);
}
