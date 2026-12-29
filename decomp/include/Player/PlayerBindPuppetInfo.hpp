#pragma once


class PlayerBindEndParam;

// 0x4 bytes, as far as is known
class PlayerBindPuppetInfo
{
public:
    virtual bool isBindEndNormal(); // 0032E738 v00
    virtual bool isBindEndSquat(); // 0032E720 v04
    virtual bool isTouchDamageFloor(); // 0032E744 v08
    virtual PlayerBindEndParam* getBindEndParam(); // 0032E72C v0C

};
