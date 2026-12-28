void sub_1401798d0(void *);
void cleanup(void *);

extern "C" void sub_140df2910(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401798d0(p);
}
