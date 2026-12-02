// FLAGS: /O2 /Ob1 /G5
#define AL(x) (((x) + 0xf) & ~0xf)
static __inline void SetSz(int *s, int n, int e) { *s = AL(n * e); }
int f_addr(int n, int m) { int a, b, c, d, e; SetSz(&a, n, 4); SetSz(&b, n, 4); SetSz(&c, n, 4); SetSz(&d, m, 4); SetSz(&e, n, 4);
  return a + b + c + d + e; }
typedef struct { int v; } One;
int f_one(int n, int m) { One a, b, c, d, e; a.v = AL(n*4); b.v = AL(n*4); c.v = AL(n*4); d.v = AL(m*4); e.v = AL(n*4);
  return a.v + b.v + c.v + d.v + e.v; }
