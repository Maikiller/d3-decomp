void sub_1407ec200(void *);
void cleanup(void *);

extern "C" void sub_1407ec380(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1407ec200(p);
}
