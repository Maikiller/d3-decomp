void sub_140eb7630(void *);
void cleanup(void *);

extern "C" void sub_140eb7670(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eb7630(p);
}
