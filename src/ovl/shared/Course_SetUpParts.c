/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    s32 unk18, unk1C; /* offsets from this part, made pointers */
    s32 obj[6];       /* 0x20: model numbers from 1 (0 = none), made pointers */
} CoursePart; /* 0x38 */
typedef struct {
    u32 attribute;
    void *coord2;
    void *tmd;
    u32 id;
} CourseObject; /* a GsDOBJ2 */
typedef struct {
    s32 flg;
    u8 pad4[0x14];
    s32 x, y, z; /* 0x18 */
    u8 pad24[0x2C];
} CourseCoord; /* 0x50, a GsCOORDINATE2 */
extern void *g_CourseObjects;
extern void *g_CourseCoords;
extern void GsMapModelingData();
extern void GsLinkObject4();
extern void Rails_SetUp();
extern void RespawnSpots_Mirror();
extern void Course_Mirror();
#if defined(OVL_HP) || defined(OVL_OMT)
#define PARTS_FILE g_CourseFile2
#else
#define PARTS_FILE g_CourseFile
#endif
extern u8 *PARTS_FILE;

#ifdef NON_MATCHING
/* Set up the moving course parts: n coordinate systems at their places, the
   models of file `tmd` linked to them. On a mirrored course the course data
   is mirrored first, and the places read again. */
void Course_SetUpParts(u8 *tmd, CoursePart *parts, s32 n) {
    CourseCoord *c;
    CoursePart *p;
    CourseObject *o;
    s32 i, j, count;

    for (i = 0; i < n; i++) {
        p = &parts[i];
        c = (CourseCoord *)g_CourseCoords + i;
        GsInitCoordinate2(NULL, c);
        c->x = p->x;
        c->flg = 0;
        c->y = p->y;
        c->z = p->z;
        p->unk18 += TO32(p);
        p->unk1C += TO32(p);
    }
    GsMapModelingData(tmd + 4);
    count = *(s32 *)(tmd + 8);
    for (i = 0; i < count; i++) {
        GsLinkObject4(tmd + 0xC + i * 0x1C, (CourseObject *)g_CourseObjects + i, 0);
    }
    for (i = 0; i < n; i++) {
        p = &parts[i];
        for (j = 0; j < 6; j++) {
            o = (CourseObject *)g_CourseObjects + (p->obj[j] - 1);
            if (p->obj[j] != 0) {
                o->coord2 = (CourseCoord *)g_CourseCoords + i;
                o->attribute = 0;
                p->obj[j] = TO32(o);
            } else if (j == 0) {
                p->obj[0] = TO32(o); /* as the original, though it has no model */
            }
        }
    }
    if (g_Mirrored == -1) {
        Rails_SetUp(g_Race->course, -1);
        RespawnSpots_Mirror();
        Course_Mirror(PARTS_FILE);
        for (i = 0; i < n; i++) {
            p = &parts[i];
            c = (CourseCoord *)g_CourseCoords + i;
            c->x = p->x;
            c->y = p->y;
            c->flg = 0;
            c->z = p->z;
        }
    } else {
        Rails_SetUp(g_Race->course, 0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_SetUpParts);
#endif
#undef PARTS_FILE
