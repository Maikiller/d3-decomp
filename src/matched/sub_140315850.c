void sub_140315740(void *);
void cleanup(void *);

extern "C" void sub_140315850(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140315740(p);
}
