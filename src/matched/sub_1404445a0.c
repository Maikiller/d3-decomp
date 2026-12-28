void sub_1404444e0(void *);
void cleanup(void *);

extern "C" void sub_1404445a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1404444e0(p);
}
