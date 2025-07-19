#pragma sym on
#include "Game/MapObj/LotusLeaf.hpp"

LotusLeaf::LotusLeaf(const char *pName) : LiveActor(pName) {
    mInitialPos.setPSZeroVec();
    _98 = 0.0f;
    _9C = 0.0f;
}

void LotusLeaf::exeWait() {
    LotusLeaf::convergeToInitPos();
    if (MR::isFirstStep(this)) { MR::deleteEffect(this, "LotusLeafRipple"); }
    if (MR::isOnPlayer(this)) { setNerve(&NrvLotusLeaf::HostTypeShakeOnPlayer::sInstance); }
}

void LotusLeaf::exeWaitPlayerOn() {
    if (this->mInitialPos.y < mPosition.y) { LotusLeaf::convergeToInitPos(); }
    if (!MR::isOnPlayer(this)) { LiveActor::setNerve(&NrvLotusLeaf::HostTypeWait::sInstance); }
}

void LotusLeaf::exeShake() { LotusLeaf::convergeToInitPos(); }

void LotusLeaf::convergeToInitPos() {
    // #define MIN(a, b) (a )
    if (mPosition.y < this->mInitialPos.y) {
        mVelocity.y += 0.04f;
        mVelocity.y = (mVelocity.y >= -0.1f) ? -0.1f : mVelocity.y;
        // mVelocity.y = (mVelocity.y >= -0.1f) ? -0.1f : mVelocity.y;
        if (mInitialPos.y <= (mPosition.y + mVelocity.y)) {
            mPosition.y = mInitialPos.y;
            mVelocity.zero();
        }
    } else {
        mVelocity.y -= 0.04f;
        mVelocity.y = (mVelocity.y >= 0.1f) ? mVelocity.y : 0.01f;
        if ((mPosition.y + mVelocity.y) <= mInitialPos.y) {
            mPosition.y = mInitialPos.y;
            mVelocity.zero();
        }
    }
}

namespace NrvLotusLeaf {
HostTypeWait(HostTypeWait::sInstance);
HostTypeShakeOnPlayer(HostTypeShakeOnPlayer::sInstance);
HostTypeShake(HostTypeShake::sInstance);
HostTypeWaitPlayerOn(HostTypeWaitPlayerOn::sInstance);
} // namespace NrvLotusLeaf

//   virtual void init(const JMapInfoIter &rIter);
//   void exeWait();
//   void exeWaitPlayerOn();
//   void exeShake();
//   void convergeToInitPos();
