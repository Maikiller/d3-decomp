void sub_1401d3940(void *);
void cleanup(void *);

extern "C" void sub_1401e7d00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401d3940(p);
}
