void sub_140591300(void *);
void cleanup(void *);

extern "C" void sub_1405912c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140591300(p);
}
