/* for: bp hp omt sbc1 sbc2 tm */

void Rider_RefreshParts2(Rider *p) {
    FigurePart *e = p->figure.list.items;
    s32 n = p->figure.list.count;
    s32 i;

    p->coord.flag = 0;
    p->boardCoord.flag = 0;
    for (i = 0; i < n; i++) {
        FROM32(Coord2 *, e->coord)->flag = 0;
        e++;
    }
}
