typedef void (*Method)(void *, void *);
void sub_140189820(void **self)
{
    void *obj = self[1];
    (*(Method **)obj)[35](obj, self);
}
