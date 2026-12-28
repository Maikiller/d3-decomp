void sub_140650c50(void *);
void cleanup(void *);

extern "C" void sub_140650f70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140650c50(p);
}
