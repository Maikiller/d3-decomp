void sub_1401ffa90(void *);
void cleanup(void *);

extern "C" void sub_1401ff8c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401ffa90(p);
}
