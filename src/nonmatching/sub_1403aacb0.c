typedef struct { float x, y, z; } V;
typedef struct { float qx, qy, qz, qw; V p; float s; } In;
typedef struct { float qx, qy, qz, qw; V p; float s; } Out;
extern V *sub_14018c7b0(Out *, V *, V *);
Out *sub_1403aacb0(In *in, Out *o)
{
    V n, t;
    V *r;
    float inv = 1.0f / in->s;
    o->s = inv;
    o->qx = -in->qx;
    o->qy = -in->qy;
    o->qz = -in->qz;
    o->qw = in->qw;
    n.x = -in->p.x;
    n.y = -in->p.y;
    n.z = -in->p.z;
    r = sub_14018c7b0(o, &t, &n);
    o->p.x = r->x * inv;
    o->p.y = r->y * inv;
    o->p.z = r->z * inv;
    return o;
}
