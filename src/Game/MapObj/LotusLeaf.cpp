#pragma sym on

#include "Game/MapObj/LotusLeaf.hpp"
#include "JSystem/JMath/JMATrigonometric.hpp"

LotusLeaf::LotusLeaf(const char *pName) : LiveActor(pName) {
    mInitialPos.setPSZeroVec();
    _98 = 0.0f;
    _9C = 0.0f;
}

LotusLeaf::~LotusLeaf() {}

void LotusLeaf::init(const JMapInfoIter &rIter) {
    MR::initDefaultPos(this, rIter);
    mInitialPos.set(mPosition);
    initModelManagerWithAnm("LotusLeaf", nullptr, false);
    MR::connectToSceneMapObj(this);
    initHitSensor(1);
    HitSensor *sensor = MR::addBodyMessageSensorMapObj(this);
    MR::initCollisionParts(this, "LotusLeaf", sensor, nullptr);
    initSound(4, false);
    initNerve(&NrvLotusLeaf::HostTypeWait::sInstance);
    initEffectKeeper(0, nullptr, false);
    MR::setEffectHostSRT(this, "LotusLeafRipple", &mInitialPos, nullptr, nullptr);
    MR::initShadowVolumeCylinder(this, 300.0f);
    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::syncStageSwitchAppear(this);
        makeActorDead();
    } else {
        makeActorAppeared();
    }
}

void LotusLeaf::exeWait() {
    LotusLeaf::convergeToInitPos();
    if (MR::isFirstStep(this)) { MR::deleteEffect(this, "LotusLeafRipple"); }
    if (MR::isOnPlayer(this)) { setNerve(&NrvLotusLeaf::HostTypeShakeOnPlayer::sInstance); }
}

void LotusLeaf::exeWaitPlayerOn() {
    // if (mPosition.y > mInitialPos.y) { convergeToInitPos(); }
    if (mInitialPos.y < mPosition.y) { convergeToInitPos(); }
    if (!MR::isOnPlayer(this)) { setNerve(&NrvLotusLeaf::HostTypeWait::sInstance); }
}

// Todo: Match. Decomp.me: https://decomp.me/scratch/zsY3a
void LotusLeaf::exeShake() {
    if (MR::isFirstStep(this)) {
        _98 = 1.5f;
        _9C = 17.0f;
        MR::startSound(this, "SE_OJ_LOTUS_LEAF_WAVE", -1, -1);
        MR::emitEffect(this, "LotusLeafRipple");
    }
    f32 v1 = TWO_PI / _9C;

    f32 value = JMath::sSinCosTable.cosLapRad(v1 * getNerveStep());
    //* 0.95f + -mPosition.y
    _9C = -_98 * 0.65f;
    _98 = v1;
    mVelocity.y = _9C - mPosition.y;
    if (value <= mInitialPos.y) { mInitialPos.zero(); }
    if (isNerve(&NrvLotusLeaf::HostTypeShake::sInstance)) {
        if (MR::isOnPlayer(this)) { LiveActor::setNerve(&NrvLotusLeaf::HostTypeShakeOnPlayer::sInstance); }
    } else if (!MR::isOnPlayer(this)) {
        setNerve(&NrvLotusLeaf::HostTypeShake::sInstance);
        return;
    }
    f32 f_a = value - mVelocity.y;
    if (MR::isNearZero(f_a, 0.000099999997f) && MR::isNearZero(f_a, 0.000099999997f)) {
        mVelocity.zero();
        if (isNerve(&NrvLotusLeaf::HostTypeShakeOnPlayer::sInstance)) {
            setNerve(&NrvLotusLeaf::HostTypeWaitPlayerOn::sInstance);
        } else {
            setNerve(&NrvLotusLeaf::HostTypeWait::sInstance);
        }
    }
}

void LotusLeaf::convergeToInitPos() {
    // #define MIN(a, b) (a )
    if (mPosition.y < mInitialPos.y) {
        mVelocity.y += 0.04f;
        mVelocity.y = (mVelocity.y >= -0.1f) ? -0.1f : mVelocity.y;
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
