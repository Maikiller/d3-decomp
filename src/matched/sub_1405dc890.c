void sub_1405dc7c0(void *);
void cleanup(void *);

extern "C" void sub_1405dc890(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405dc7c0(p);
}
