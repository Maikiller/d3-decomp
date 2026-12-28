void sub_1401d39b0(void *);
void cleanup(void *);

extern "C" void sub_1405913d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401d39b0(p);
}
