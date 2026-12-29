void rp::updateItemMove(al::LiveActor* actor, ItemMoveParam* param)
{
    sead::Vector3f prevVelocity;
    sead::Vector3f moveDir;
    sead::Vector3f velocity;
    s32 y;
    s32 moveParam = (s32)param;
    if (al::isInWater(al::getTrans(actor))) moveParam += 16;
    rp::addVelocityFrontAndFall(actor, field<f32>(moveParam, 0x0), field<f32>(moveParam, 0x4), field<f32>(moveParam, 0x8), field<f32>(moveParam, 0xC));
    if (al::isCollidedWall(actor)) {
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        s32 x15 = bits(vector3f->x);
        y = bits(vector3f->y);
        prevVelocity.z = vector3f->z;
        prevVelocity.x = flt(x15);
        prevVelocity.y = flt(y);
        velocity = prevVelocity;
        al::reboundVecRestrict(&velocity, *al::getCollidedWallNormal(actor), 1.0f, 0.0f);
        if (!al::isParallelDirection(prevVelocity, al::getGravity(actor), 0.01f)) al::setVelocity(actor, velocity);
    }
    sead::Vector3f* vector3f2 = &al::getVelocity(actor);
    f32 x35 = vector3f2->x;
    f32 y2 = vector3f2->y;
    moveDir.z = vector3f2->z;
    moveDir.x = x35;
    moveDir.y = y2;
    if (!al::normalizeOrZero(&moveDir)) al::turnFrontToDirDegreeH(actor, al::getFrontPtr(actor), moveDir, 15.0f);
}
