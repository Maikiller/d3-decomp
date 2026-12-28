void sub_1405e21d0(void *);
void cleanup(void *);

extern "C" void sub_1405e2850(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e21d0(p);
}
