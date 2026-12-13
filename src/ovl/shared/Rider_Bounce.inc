/* by kind of wall (row) and speed (column): speed lost per 5 degrees */
static const s16 s_WallSpeedLoss[5][3] = {
    { 175, 325, 525 }, { 150, 300, 500 }, { 125, 275, 475 }, { 125, 275, 475 }, { 60, 125, 250 },
};
/* by kind of wall: how hard a hit must be to stagger, fall, fall badly */
static const s16 s_WallHardness[5][3] = {
    { 6500, 8500, 10101 }, { 6850, 8900, 10475 }, { 7225, 9275, 10850 }, { 7225, 10850, 20000 }, { 7000, 9000, 10500 },
};

/* A fall begins (how: the kind of fall) */
static void Rider_FallFromWall(Rider *r, s32 len, s32 how) {
    if (r->fall == 0) {
        r->fall = len;
        r->fallKind = how;
        r->fallSpeed = r->speed;
        if (r->countFalls != 0 && r->camera->view != 3) {
            ++*(u16 *)&r->record.falls; /* falls in this race */
        }
    }
}

/* Bounce off a wall: the rider going in direction dir hits one that runs
   along nrm. Turns and slows the rider, and, by speed, angle and kind of
   wall, makes it stagger or fall. */
static void Rider_BounceCommon(Rider *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    s16 state = r->camera->view;
    u8 voice = r->sound;
    s32 num = (s8)(u8)r->who;
    s32 back, fast, wall, ang, side, out, x, z, kmh, deg, adeg, type, snd, yell = -1;
    s32 i, what, score, col, keep, turn, v;

    if (r->switched == 0) {
        ang = ratan2(-dir->vx, -dir->vz);
    } else {
        ang = ratan2(dir->vx, dir->vz);
    }
    ang = ((ang - r->turn.vy) << 20) >> 20;
    back = ang < -0x400 || ang > 0x400;
    fast = SquareRoot0(dir->vx * dir->vx + dir->vz * dir->vz) * 480;
    wall = ratan2(nrm->vx, nrm->vz);
    ang = ratan2(dir->vx, dir->vz);
    x = r->velocity[0] >> 6;
    z = r->velocity[2] >> 6;
    v = SquareRoot12(x * x + z * z);
    ang = ((ang - wall) << 20) >> 20;
    out = wall - ang;
    side = ang < 0 ? -ang : ang;
    ang = side > 0x400 ? 0x800 - side : side;

    switch (kind) {
    case 5:
    case 7:
    case 0x1D:
    case 0x22:
    case 0x23:
        type = 1;
        snd = HIT_SOUND5;
        break;
    case 3:
    case 9:
    case 0xA:
    case 0x1B:
        type = 1;
        snd = HIT_SOUND3;
        break;
    case 0x1E:
        type = 1;
        snd = 0xB;
        break;
    case 4:
        type = 2;
        snd = 0x1E;
        break;
    case 0xB:
    case 0xC:
    case 0x1C:
    case 0x1F:
    case 0x21:
    case 0x39:
    case 0x3A:
    case 0x3B:
        type = 3;
        snd = 0x1E;
        break;
    case 0x46: /* another rider */
        type = 4;
        snd = 0xC;
        break;
    default:
        type = 0;
        snd = 0xA;
        break;
    }
    if (HIT_WAIT == 0) {
        if (num == 0 && state != 3) {
            SoundQueue_AddEffect(snd, voice);
            HIT_WAIT = 15;
        }
        snd = -1;
    }
    kmh = fast * 36 / 10 * 17 / 45056;
    deg = ang * 90 / 1024;
    adeg = g_HitAngle != 0 ? g_HitAngle : deg;
    score = (kmh - 40) * 75 + (adeg - 15) * 100;
    for (i = 0; i < 3 && score >= s_WallHardness[type][i]; i++) {
    }
    /* what: 0 = nothing, 1 and 2 = stagger, 3..5 = fall */
    what = i;
    if (i == 2 || (i == 3 && kind == 0x46)) {
        what = 3;
        snd = 8;
    } else if (i == 3) {
        what = 4;
        snd = 7;
    }
    if (kmh > 40 && deg >= 76 && kind != 0x46) {
        snd = 9;
        what = 5;
    }
    if (adeg < 16 || kmh < 40) {
        what = 0;
    }
    col = kmh / 40;
    if (col > 2) {
        col = 2;
    }
    keep = 9000 - deg / 5 * s_WallSpeedLoss[type][col]; /* of 10000 */
    if (keep < 100) {
        keep = 100;
    }
    /* turn: slow and shallow hits leave the rider's direction alone */
    if (deg < (col == 2 ? 45 : 60)) {
        turn = col == 0 ? r->turn.vy : out;
    } else {
        r->backwards = 90;
        turn = out - 0x800;
        col = 2;
    }
    if (col != 0) {
        if (r->switched == 0) {
            turn -= 0x800;
        }
        if (back) {
            turn -= 0x800;
        }
    }
    if (r->lastHit == 0) {
        r->turn.vy = (turn << 20) >> 20;
    }
    switch (what) {
    case 1:
        r->wobbleFrom = side <= 0x400 ? 30 : -30;
        r->wobble = r->wobbleFrom;
        yell = HIT_YELL;
        break;
    case 2:
        r->wobbleFrom = side <= 0x400 ? 15 : -15;
        r->wobble = r->wobbleFrom;
        yell = HIT_YELL;
        break;
    case 3:
        Rider_FallFromWall(r, 1, side <= 0x400 ? 2 : 1);
        if (voice != 0) {
            SoundQueue_AddEffect(7, voice);
        }
        yell = HIT_YELL;
        break;
    case 4:
    case 5:
        Rider_FallFromWall(r, 2, what == 4 ? 3 : 4);
        if (voice != 0) {
            SoundQueue_AddEffect(8, voice);
        }
        break;
    }
    if (num == 0 && voice != 0 && state != 3 && yell >= 0) {
        HIT_CRY(yell, ((u8 *)r->start)[3]);
    }
    r->spin = 0;
    r->flip = 0;
    if (r->lastHit == 0) {
        r->crouched = 0;
    }
    v = v * keep / 10000;
    if (v < 0x3983) {
        v = 0x3983;
    }
    v >>= 6;
    r->velocity[0] = v * (rsin(out) >> 6);
    r->velocity[2] = v * (rcos(out) >> 6);
    x = r->velocity[0] >> 6;
    z = r->velocity[2] >> 6;
    r->speed = SquareRoot12(x * x + z * z);
    if (snd >= 0 && HIT_WAIT == 0 && num == 0 && state != 3) {
        SoundQueue_AddEffect(snd, voice);
        HIT_WAIT = 15;
    }
    if (num <= 0) {
        g_WallsMissed = 0;
    }
    r->hit = -1;
}
