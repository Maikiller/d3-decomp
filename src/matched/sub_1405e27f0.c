void sub_1405e1fe0(void *);
void cleanup(void *);

extern "C" void sub_1405e27f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e1fe0(p);
}
