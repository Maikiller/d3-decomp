void sub_1405e2130(void *);
void cleanup(void *);

extern "C" void sub_1405e2830(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e2130(p);
}
