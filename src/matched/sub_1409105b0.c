void sub_14090ffb0(void *);
void cleanup(void *);

extern "C" void sub_1409105b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090ffb0(p);
}
