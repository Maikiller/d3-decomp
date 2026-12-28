void sub_140650b10(void *);
void cleanup(void *);

extern "C" void sub_140650f30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140650b10(p);
}
