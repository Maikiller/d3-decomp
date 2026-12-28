void sub_140780eb0(void *);
void cleanup(void *);

extern "C" void sub_140780e90(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140780eb0(p);
}
