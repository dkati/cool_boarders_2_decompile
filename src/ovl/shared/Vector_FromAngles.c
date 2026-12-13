/* Vector of length len pointing along angles ang (x: pitch, y: yaw) */
void Vector_FromAngles(s32 len, SVECTOR *ang, SVECTOR *out) {
    s32 t = (len * rcos(ang->vx)) >> 12;

    out->vx = (t * rsin(ang->vy)) >> 12;
    out->vy = (len * rsin(ang->vx)) >> 12;
    out->vz = (t * rcos(ang->vy)) >> 12;
}
