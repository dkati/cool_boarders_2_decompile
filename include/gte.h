#ifndef GTE_H
#define GTE_H
/* The PS1's 3D maths chip (GTE), as named steps for the C code. The PC build
   has the registers and commands in port/gte.c. Names follow Sony's inline
   macros. */
extern void _gte_ld(int reg, u32 v); /* set a data register */
extern u32 _gte_st(int reg);         /* read a data register */
extern s32 _gte_flag(void);          /* what went wrong in the last command, < 0: an error */
extern void _gte_ldc(int reg, u32 v); /* set a control register */
extern void _gte_cmd(u32 op);

#define gte_ldv(n, v) (_gte_ld((n) * 2, ((u32 *)(v))[0]), _gte_ld((n) * 2 + 1, ((u32 *)(v))[1]))
#define gte_ldv3(a, b, c) (gte_ldv(0, a), gte_ldv(1, b), gte_ldv(2, c))
#define gte_ldrgb(p) _gte_ld(6, *(u32 *)(p))
#define gte_ldsxy3(a, b, c) (_gte_ld(12, a), _gte_ld(14, c), _gte_ld(13, b))
#define gte_ldtr(x, y, z) (_gte_ldc(5, x), _gte_ldc(6, y), _gte_ldc(7, z)) /* where the model is */

#define gte_rtps() _gte_cmd(0x180001)   /* turn and project one point */
#define gte_rtpt() _gte_cmd(0x280030)   /* turn and project three points */
#define gte_avsz3() _gte_cmd(0x158002D) /* their average depth */
#define gte_nclip() _gte_cmd(0x1400006) /* which way a triangle faces */
#define gte_nccs() _gte_cmd(0x108041B)  /* light one corner */
#define gte_ncct() _gte_cmd(0x118043F)  /* light three corners */

#define gte_stotz() ((s32)_gte_st(7))
#define gte_stopz() ((s32)_gte_st(24))
#define gte_stsxy3(a, b, c) (*(u32 *)(a) = _gte_st(12), *(u32 *)(b) = _gte_st(13), *(u32 *)(c) = _gte_st(14))
#define gte_stsz(n) _gte_st(16 + (n)) /* n: 1 to 3 */
#define gte_strgb(p) (*(u32 *)(p) = _gte_st(22))
#define gte_strgb3(a, b, c) (*(u32 *)(a) = _gte_st(20), *(u32 *)(b) = _gte_st(21), *(u32 *)(c) = _gte_st(22))
#endif
