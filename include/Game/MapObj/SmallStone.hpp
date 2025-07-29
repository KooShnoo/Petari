#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/MapObj/MapObjActor.hpp"
#include "revolution/types.h"

class SmallStoneMember;

scoped_enum(StoneType) 
    Stone = 0,
    Shell = 1,
    Strawberry = 2,
scoped_enum_end()

/// @brief A circle of stones that spawns Star Bits when the player shakes the Wii Remote nearby.
/// @details A circle of eight smaller objects that can be released from the ground by using a Spin Attack while inside the
/// circle. Each chunk will spawn a Star Bit when released. The chunks attach to the nearest collision below them. If no
/// collision is available, the individual plant may be placed at the origin of the galaxy.
class SmallStone : public LiveActor {
public:
    SmallStone(char const *);
    ~SmallStone();

    void initAfterPlacement();
    void control();
    bool isAllMemberBreak();
    bool tryBreak();

    bool receiveOtherMsg(u32 msg, HitSensor *pSender, HitSensor *pReceiver);
    bool receiveMsgPlayerAttack(u32 msg, HitSensor *pSender, HitSensor *pReceiver);

    void attackSensor(HitSensor *pSender, HitSensor *pReceiver);
    void startClipped();
    void endClipped();

    void init(JMapInfoIter const &);
    void initMember(const char*, bool);

    SmallStoneMember **mStoneMembers;
    s32 mStoneCount;
    f32 mHeight; ///< arg0
    u32 mStoneType;
    bool mNoGravity; ///< arg1
    bool mWet; ///< arg2
};

class SmallStoneMember : public ModelObj {
public:
    bool tryShake();
    bool tryPush(HitSensor *, HitSensor *);
    void movementByHost(SmallStone *);
    ~SmallStoneMember();
    SmallStoneMember(char const *);
    void animControl();
    void doBreak(SmallStone *);

    f32 _90;
    bool _94;
    bool _95;
    s32 _98;
    char *mEffectName;
    bool mNoGravity;
};
