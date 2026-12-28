void sub_1405e2350(void *);
void cleanup(void *);

extern "C" void sub_1405e2890(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e2350(p);
}
