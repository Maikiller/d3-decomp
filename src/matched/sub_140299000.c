struct Element { char data[56]; };
extern void sub_140298670(struct Element *, struct Element *, __int64, struct Element *);

void sub_140299000(struct Element *first, struct Element *last, struct Element *out)
{
    sub_140298670(first, last, last - first, out);
}
