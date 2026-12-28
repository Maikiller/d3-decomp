void sub_1405e22a0(void *);
void cleanup(void *);

extern "C" void sub_1405e2870(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e22a0(p);
}
