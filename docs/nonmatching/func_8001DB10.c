/* Near-match draft (step 62). Needs POLY_F3/setPolyF3 (include/psyq.h) and the Mesh2D
   types (src/game.c). The original loads count, then first, after computing the group
   pointer, and walks the triangles with ONE pointer (offsets 0/2/4). GCC here makes a
   second pointer for tri->c. Also tried: an indexed tri[first + i], first in a local,
   and if + do-while. */

/* Draw triangle group `group` of a flat mesh at (x, y), scaled by scale/4096,
   semi-transparent in colour rgb (or the default), then set texture page 0x20 */
DR_TPAGE *func_8001DB10(u_long *ot, POLY_F3 *p, Mesh2D *mesh, s32 x, s32 y, s32 group, s32 scale, u8 *rgb) {
    Rgb4 def;
    MeshGroup *g;
    MeshTri *tri;
    MeshVert *verts;
    POLY_F3 *poly;
    s32 i;

    def = D_80011258;
    if (rgb == NULL) {
        rgb = def.c;
    }
    g = &mesh->groups[group];
    tri = (MeshTri *)((u8 *)mesh + mesh->tris);
    verts = (MeshVert *)((u8 *)mesh + mesh->verts);
    for (i = 0, tri += g->first; i < g->count; i++, tri++) {
        poly = p++;
        setPolyF3(poly);
        poly->x0 = x + ((verts[tri->a].x * scale) >> 12);
        poly->y0 = y + ((verts[tri->a].y * scale) >> 12);
        poly->x1 = x + ((verts[tri->b].x * scale) >> 12);
        poly->y1 = y + ((verts[tri->b].y * scale) >> 12);
        poly->x2 = x + ((verts[tri->c].x * scale) >> 12);
        poly->y2 = y + ((verts[tri->c].y * scale) >> 12);
        setRGB0(poly, rgb[0], rgb[1], rgb[2]);
        setSemiTrans(poly, 1);
        addPrim(ot, poly);
    }
    return func_80012B6C(ot, (DR_TPAGE *)p, 0x20);
}
