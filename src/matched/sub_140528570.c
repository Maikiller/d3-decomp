void sub_1405282b0(void *);
void cleanup(void *);

extern "C" void sub_140528570(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405282b0(p);
}
