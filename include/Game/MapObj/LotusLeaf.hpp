#pragma once
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"

class LotusLeaf : public LiveActor {
public:
    LotusLeaf(const char *pName);
    virtual void init(const JMapInfoIter &rIter);
    void exeWait();
    void exeWaitPlayerOn();
    void exeShake();
    void convergeToInitPos();

    TVec3f mInitialPos;
    f32 _98;
    f32 _9C;
};

namespace NrvLotusLeaf {
    NERVE_DECL(HostTypeWait, LotusLeaf, LotusLeaf::exeWait);
    NERVE_DECL(HostTypeShakeOnPlayer, LotusLeaf, LotusLeaf::exeShake);
    NERVE_DECL(HostTypeShake, LotusLeaf, LotusLeaf::exeShake);
    NERVE_DECL(HostTypeWaitPlayerOn, LotusLeaf, LotusLeaf::exeWaitPlayerOn);
} // namespace NrvLotusLeaf
// namespace NrvLavaSteam {
//     NERVE(HostTypeSteamEnd);
//     NERVE_DECL(HostTypeSteam, LavaSteam, LavaSteam::exeSteam);
//     NERVE_DECL(HostTypeWait, LavaSteam, LavaSteam::exeWait);
//     NERVE_DECL_NULL(HostTypeWaitForSwitchOn);
// };
