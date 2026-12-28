void sub_1405e1f10(void *);
void cleanup(void *);

extern "C" void sub_1405e27d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e1f10(p);
}
