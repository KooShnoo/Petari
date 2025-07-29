#include "Game/LiveActor/ModelObj.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "JSystem/JGeometry/TQuat.hpp"
#include "JSystem/JMath/JMATrigonometric.hpp"
#pragma sym on

#include "math_types.hpp"

#include "Game/Util/GravityUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "JSystem/JGeometry/TVec.hpp"
#include "revolution/types.h"

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/MapObj/SmallStone.hpp"

SmallStone::SmallStone(const char *pName)
    : LiveActor(pName), mStoneMembers(0), mStoneCount(0), mHeight(0.0f), mStoneType(0), mNoGravity(true) {}

SmallStone::~SmallStone() { delete[] mStoneMembers; }

// MapObj.a SmallStone.o
void SmallStone::initAfterPlacement() {
    //   BOOL mNoGravity; // r0
    double v3;             // fp21
    s32 v4;                // r30
    int v5;                // r26
    SmallStoneMember *v6;  // r28
    double v7;             // fp0
    double v8;             // fp20
    double v9;             // fp20
    u32 mStoneType;        // r0
    double v11;            // fp1
    double v12;            // fp0
    double v13;            // fp20
    s32 v14;               // r30
    int v15;               // r28
    SmallStoneMember *v16; // r24
    double v17;            // fp1
    f32 v19;               // [sp+8h] [-258h] BYREF
    f32 v20;               // [sp+Ch] [-254h] BYREF
    TVec3f v21;            // [sp+10h] [-250h] BYREF
    TVec3f v22;          // [sp+1Ch] [-244h] BYREF
    TVec3f v23;          // [sp+28h] [-238h] BYREF
    TVec3f v24;            // [sp+34h] [-22Ch] BYREF
    TVec3f v25;          // [sp+40h] [-220h] BYREF
    TVec3f v26;          // [sp+4Ch] [-214h] BYREF
    TVec3f v27;          // [sp+58h] [-208h] BYREF
    TVec3f v28;            // [sp+64h] [-1FCh] BYREF
    TVec3f v29;            // [sp+70h] [-1F0h] BYREF
    TVec3f v30;            // [sp+7Ch] [-1E4h] BYREF
    TVec3f v31;            // [sp+88h] [-1D8h] BYREF
    float v32;             // [sp+94h] [-1CCh]
    float v33;             // [sp+98h] [-1C8h]
    float v34;             // [sp+9Ch] [-1C4h]
    TVec3f v35;            // [sp+A0h] [-1C0h] BYREF
    TVec3f v36;            // [sp+ACh] [-1B4h] BYREF
    float v37[3];          // [sp+B8h] [-1A8h] BYREF
    TVec3f v38;            // [sp+C4h] [-19Ch] BYREF
    TVec3f v39;            // [sp+D0h] [-190h] BYREF
    TVec3f v40;            // [sp+DCh] [-184h] BYREF
    TVec3f v41;            // [sp+E8h] [-178h] BYREF
    TVec3f v42;            // [sp+F4h] [-16Ch] BYREF
    u8 v43[48];            // [sp+100h] [-160h] BYREF
    float v44;             // [sp+130h] [-130h] BYREF
    float v45;             // [sp+134h] [-12Ch]
    float v46;             // [sp+140h] [-120h]
    float v47;             // [sp+144h] [-11Ch]
    float v48;             // [sp+150h] [-110h]
    float v49;             // [sp+154h] [-10Ch]
    float v50;             // [sp+158h] [-108h]
    double v51;            // [sp+160h] [-100h]
    double v52;            // [sp+168h] [-F8h]
    int v54;               // [sp+174h] [-ECh]

    //   mNoGravity = this->mNoGravity;
    //   HIDWORD(v51) = 1127219200;
    //   HIDWORD(v52) = 1127219200;
    if (mNoGravity) {
        MR::calcGravityVector(this, mPosition, &v42, 0, 0);
    } else {
        // JGeometry::TVec3<f32>::set<f32>(&v42, mGravity);
        v42.set(mGravity);
    }
    v41.set<s32>(1, 0, 0);
    v40.set<s32>(0, 1, 0);
    MR::makeAxisCrossPlane(&v41, &v40, v42);
    getSensor("Range")->mRadius = 0.0f;
    // LODWORD(v51) = this->mStoneCount ^ 0x80000000;
    // v3 = (6.2831855 / (v51 - 4.503601774854144e15));
    v3 = TWO_PI / mStoneCount;
    v39.set<s32>(0, 0, 0);
    v38.set<s32>(0, 0, 0);
    // v4 = 0;
    // v5 = 0;
    // while (v4 < this->mStoneCount) {
    for (s32 i = 0; i < mStoneCount; i++) {
        SmallStoneMember *stoneMember = mStoneMembers[i];
        // JGeometry::TVec3<f32>::TVec3<f32>(v37, v41);
        TVec3f v37 = v41;
        // LODWORD(v52) = v4 ^ 0x80000000;
        // v7 = (v3 * (v52 - 4.503601774854144e15));
        v7 = v3 * v52 ;
        if (v7 < 0.0) { v7 = -v7; }
        v54 = (v7 * 2607.5945f);
        // JGeometry::TVec3<f32>::scale(v37, *(&sSinCosTable + ((8 * v54) & 0x1FFF8) + 4));
        v37.scale(JMath::sSinCosTable.sinShort(v54));
        // LODWORD(v51) = v4 ^ 0x80000000;
        // if ((v3 * (v51 - 4.503601774854144e15)) >= 0.0) {
        //     LODWORD(v51) = v4 ^ 0x80000000;
        //     v54 = ((v3 * (v51 - 4.503601774854144e15)) * 2607.5945);
        //     v8 = *(&sSinCosTable + ((8 * v54) & 0x1FFF8));
        // } else {
        //     LODWORD(v52) = v4 ^ 0x80000000;
        //     v54 = ((v3 * (v52 - 4.503601774854144e15)) * -2607.5945);
        //     v8 = -*(&sSinCosTable + ((8 * v54) & 0x1FFF8));
        // }

        // JGeometry::TVec3<f32>::TVec3<f32>(v27, v40);
        // JGeometry::TVec3<f32>::scale(v27, v8);
        // JGeometry::TVec3<f32>::add(v37, v27);
        // JGeometry::TVec3<f32>::scale(v37, 300.0);
        // JGeometry::TVec3<f32>::TVec3<f32>(v36, mPosition);
        // JGeometry::TVec3<f32>::add(v36, v37);
        // JGeometry::TVec3<f32>::subtract(v36, &v42);
        // JGeometry::TVec3<f32>::TVec3<f32>(v26, &v42);
        // JGeometry::TVec3<f32>::scale(v26, 1000.0);

        MR::getFirstPolyOnLineToMap(&stoneMember->mPosition, nullptr, v36, v26);
        if (this->mNoGravity) {
            MR::calcGravityVector(stoneMember, &stoneMember->mGravity, 0, 0);
        } else {
            // JGeometry::TVec3<f32>::set<f32>(&stoneMember->mGravity, &v42);
            stoneMember->mGravity.set(v42);
        }
        v9 = this->mHeight;
        // JGeometry::TVec3<f32>::__mi(v24, &stoneMember->mGravity);
        // JGeometry::TVec3<f32>::TVec3<f32>(v25, v24);
        // JGeometry::TVec3<f32>::scale(v25, v9);
        // JGeometry::TVec3<f32>::add(&stoneMember->mPosition, v25);
        // JGeometry::TVec3<f32>::set<s32>(&v35.x, 1, 0, 0);
        // if (MR::isSameDirection(&stoneMember->mGravity, &v35, 0.0099999998)) {
        //     JGeometry::TVec3<f32>::set<s32>(&v35.x, 0, 1, 0);
        // }
        // MR::calcMtxFromGravityAndZAxis(&v44, stoneMember, &stoneMember->mGravity, &v35);
        // mStoneType = this->mStoneType;
        // if (mStoneType == 1 || mStoneType == 2) {
        //     MR::makeMtxRotate(v43, &stoneMember->mRotation);
        //     JGeometry::TMatrix34<Q29JGeometry13SMatrix34C<f>>::concat(&v44, v43);
        // }
        // if ((v48 - 1.0) < -0.0000038146973) {
        //     if ((v48 + 1.0) > 0.0000038146973) {
        //         v32 = JMath::TAtanTable<1024, f>::atan2_(&sAtanTable, v49, v50);
        //         v34 = JMath::TAtanTable<1024, f>::atan2_(&sAtanTable, v46, v44);
        //         v33 = JGeometry::TUtil<f>::asin(-v48);
        //     } else {
        //         v32 = JMath::TAtanTable<1024, f>::atan2_(&sAtanTable, v45, v47);
        //         v33 = 1.5707964;
        //         v34 = 0.0;
        //     }
        // } else {
        //     v32 = JMath::TAtanTable<1024, f>::atan2_(&sAtanTable, -v45, v47);
        //     v33 = -1.5707964;
        //     v34 = 0.0;
        // }
        v11 = (57.29578 * v33);
        v12 = (57.29578 * v34);
        stoneMember->mRotation.x = 57.29578 * v32;
        stoneMember->mRotation.y = v11;
        stoneMember->mRotation.z = v12;
        stoneMember->calcAnim();
        // (stoneMember->liveactor0.calcAnim)(stoneMember);
        // JGeometry::TVec3<f32>::TVec3<f32>(&v31, &stoneMember->liveactor0.mPosition);
        // JGeometry::TVec3<f32>::TVec3<f32>(&v30, &stoneMember->liveactor0.mPosition);
        MR::calcModelBoundingRadius(&v20, stoneMember);
        // JGeometry::TVec3<f32>::TVec3<f32>(v23, v20, v20, v20);
        // JGeometry::TVec3<f32>::subtract(&v31, v23);
        // JGeometry::TVec3<f32>::TVec3<f32>(v22, v20, v20, v20);
        // JGeometry::TVec3<f32>::add(&v30, v22);
        if (v4) {
            if (v31.x < v39.x) { v39.x = v31.x; }
            if (v31.y < v39.y) { v39.y = v31.y; }
            if (v31.z < v39.z) { v39.z = v31.z; }
            if (v38.x < v30.x) { v38.x = v30.x; }
            if (v38.y < v30.y) { v38.y = v30.y; }
            if (v38.z < v30.z) { v38.z = v30.z; }
        } else {
            // JGeometry::TVec3<f32>::set<f32>(&v39, &v31);
            // JGeometry::TVec3<f32>::set<f32>(&v38, &v30);
        }
        // ++v4;
        // ++v5;
    }
    // JGeometry::TVec3<f32>::TVec3<f32>(v21, &v38);
    // JGeometry::TVec3<f32>::add(v21, &v39);
    // JGeometry::TVec3<f32>::TVec3<f32>(&v29, v21);
    // JGeometry::TVec3<f32>::scale(&v29.x, 0.5);
    // JGeometry::TVec3<f32>::set<f32>(mPosition, &v29);
    f32 v13_ = 0.0;
    // v14 = 0;
    // v15 = 0;
    // while (v14 < this->mStoneCount) {
    for (s32 i = 0; i < mStoneCount; i++) {

            // JGeometry::TVec3<f32>::TVec3<f32>(v28, &v16->liveactor0.mPosition);
            SmallStoneMember *stoneMember = mStoneMembers[i];
            TVec3f v28 = stoneMember->mPosition;
            // JGeometry::TVec3<f32>::subtract(v28, &v29);
            v28 -= v29;
            MR::calcModelBoundingRadius(&v19, stoneMember);
            // v17 = PSVECMag(v28);
            f32 length = v28.length();
            // max? min? clamp?
            if (v13 < (v19 + length)) { v13 = (v19 + length); }
    }
    //     v16 = this->mStoneMembers[v15];
    //     JGeometry::TVec3<f32>::TVec3<f32>(v28, &v16->liveactor0.mPosition);
    //     JGeometry::TVec3<f32>::subtract(v28, &v29);
    //     MR::calcModelBoundingRadius(&v19, &v16->liveactor0);
    //     v17 = PSVECMag(v28);
    //     if (v13 < (v19 + v17)) { v13 = (v19 + v17); }
    //     ++v14;
    //     ++v15;
    // }
    getSensor("Range")->mRadius = v13;
    return MR::setClippingTypeSphere(this, (2.0 * v13));
}

void SmallStone::control() {
    for (s32 i = 0; i < mStoneCount; i++) {
        mStoneMembers[i]->movementByHost(this);
    }
}

bool SmallStone::isAllMemberBreak() {
    bool isAllMemberBreak = true;
    for (s32 i = 0; i < mStoneCount; i++) {
        isAllMemberBreak &= MR::isHiddenModel(mStoneMembers[i]);
    }
    return isAllMemberBreak;
}

bool SmallStone::tryBreak() {
    TVec3f *pos = &mGravity;
    MR::calcGravityVector(this, mPosition, &mGravity, nullptr, 0);
    TVec3f down = mGravity;
    TVec3f up = -down;
    TVec3f toPlayer = up;
    toPlayer.scale(120.0f);
    toPlayer.add(mPosition);
    toPlayer.sub(*MR::getPlayerPos());

    if (toPlayer.squared() > (400.0f * 400.0f)) { return false; }

    for (s32 i = 0; i < mStoneCount; i++) {
        mStoneMembers[i]->_98 = 0;
    }

    if (SmallStone::isAllMemberBreak()) { kill(); }

    return true;
}

bool SmallStone::receiveOtherMsg(u32 msg, HitSensor *pSender, HitSensor *pReceiver) {
    if (msg == 51) {
        for (s32 i = 0; i < mStoneCount; i++) {
            mStoneMembers[i]->tryShake();
        }
        return true;
    } else {
        return false;
    }
}

bool SmallStone::receiveMsgPlayerAttack(u32 msg, HitSensor *pSender, HitSensor *pReceiver) {
    if (!MR::isMsgPlayerSpinAttack(msg)) { return false; }
    tryBreak();
    return false;
}

void SmallStone::attackSensor(HitSensor *pSender, HitSensor *pReceiver) {
    if (MR::isSensorPlayer(pReceiver) || MR::isSensorEnemy(pReceiver)) {
        for (s32 i = 0; i < mStoneCount; i++) {
            mStoneMembers[i]->tryPush(pSender, pReceiver);
        }
    }
}

void SmallStone::startClipped() {
    LiveActor::startClipped();
    for (s32 i = 0; i < mStoneCount; i++) {
        mStoneMembers[i]->startClipped();
    }
}

void SmallStone::endClipped() {
    LiveActor::endClipped();
    for (s32 i = 0; i < mStoneCount; i++) {
        mStoneMembers[i]->endClipped();
    }
}

// todo: put this somewhere
inline f32 vecDist(const TVec3f &a, const TVec3f &b) { return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z); }

bool SmallStoneMember::tryShake() {
    TVec3f foo = *MR::getPlayerPos();
    foo.sub(mPosition);
    MR::vecKillElement(foo, mGravity, &foo);
    TVec3f bar = gZeroVec;

    f32 dist = vecDist(foo, bar) / 800.0f;
    // cap dist at 1.0f
    // dist = MR::clamp_inline(dist, dist, 1.0f);
    if (dist > 1.0f) { dist = 1.0f; }
    dist = 1.0f - dist;
    if (dist == 0.0f) { return false; }
    _94 = true;
    f32 v6 = (0.2f + (3.8f * dist));
    MR::setBckRate(this, v6);
    _90 = v6;
    return true;
}

bool SmallStoneMember::tryPush(HitSensor *a2, HitSensor *a3) {

    TVec3f foo = a3->mPosition;
    foo.sub(mPosition);

    f32 twenty = 20.0f;
    f32 skrigak = mScale.y * twenty;
    skrigak = skrigak + a3->mRadius;
    skrigak *= skrigak;
    // inline f32 squared(f32 x) { return x * x; }
    // skrigak = squared(skrigak);

    if (foo.squared() < skrigak) {
        f32 moo = a2->mRadius;
        a2->mRadius = mScale.y * 20.0f;
        TVec3f oga = a2->mPosition;
        a2->mPosition.set_no_inline(mPosition);
        a3->receiveMessage(41, a2);
        a2->mPosition.set_no_inline(oga);
        a2->mRadius = moo;
        return true;
    }
    return false;
}

void SmallStoneMember::movementByHost(SmallStone *host) {
    SmallStoneMember::animControl();
    if (_98 > -1) {
        _98 -= 1;
        if (_98 == -1) { doBreak(host); }
    }
    if (MR::isValidCalcAnim(this)) { MR::updateModelAnimPlayer(this); }
}

SmallStoneMember::~SmallStoneMember() {}

// inline void oop(const TQuat4f &q, TVec3f &v) {
inline void quatRotateY(const TQuat4f &q, TVec3f &v) {
    // chatgpt says that this does the following:
    // Apply M * (0,1,0), where M is the 3×3 of q

    // there are definitely more inlines here ahhhhhhh

    // float x = 0.0f + 2.0f * (q.x * q.y - q.w * q.z);
    // float y = 1.0f - 2.0f * (q.x * q.x + q.z * q.z);
    // float z = 0.0f + 2.0f * (q.y * q.z + q.w * q.x);
    // float x = 2.0f * (q.x * q.y - q.w * q.z);
    // float y = 2.0f * (q.x * q.x + q.z * q.z);
    // float z = 2.0f * (q.y * q.z + q.w * q.x);
    //  x *= 2.0f;
    //  y *= 2.0f;
    //  z *= 2.0f;
    // x += 0.0f;// + 2.0f * (q.x * q.y - q.w * q.z);
    // y -= 1.0f;// - 2.0f * (q.x * q.x + q.z * q.z);
    // z += 0.0f;// + 2.0f * (q.y * q.z + q.w * q.x);
    // v.set(x, y, z);

    // TVec3f foo;
    // foo.x = ((q.x * q.y* 2.0f) - (q.w * q.z* 2.0f))+0.0f;
    // foo.y = ((q.x * q.x* 2.0f) + (q.z * q.z* 2.0f))-1.0f;
    // foo.z = ((q.y * q.z* 2.0f) + (q.w * q.x* 2.0f))+0.0f;

    f32 x = ((q.x * q.y * 2.0f) - (q.w * q.z * 2.0f)) + 0.0f;
    f32 y = ((q.x * q.x * 2.0f) + (q.z * q.z * 2.0f)) - 1.0f;
    f32 z = ((q.y * q.z * 2.0f) + (q.w * q.x * 2.0f)) + 0.0f;
    // foo.x =  foo.x+0.0f  ;
    // foo.y =  foo.y-1.0f  ;
    // foo.z =  foo.z+0.0f  ;

    // float x = (q.x * q.y - q.w * q.z);
    // float y = (q.x * q.x + q.z * q.z);
    // float z = (q.y * q.z + q.w * q.x);
    // x = 0.0f + x * 2.0f;
    // y = 1.0f - y * 2.0f;
    // z = 0.0f + z * 2.0f;
    v.set<f32>(x, y, z);
}

void SmallStone::init(const JMapInfoIter &rIter) {
    s32 v16;
    MR::connectToSceneMapObjMovement(this);
    MR::initDefaultPos(this, rIter);
    mStoneCount = 8;
    v16 = -1;
    MR::getJMapInfoArg0NoInit(rIter, &v16);
    if (v16 == -1) {
        mHeight = 0.0f;
    } else {
        mHeight = v16;
    }
    v16 = -1;
    MR::getJMapInfoArg1NoInit(rIter, &v16);
    if (v16 == -1) {
        mNoGravity = true;
    } else {
        mNoGravity = false;
        TQuat4f q;
        mRotation.mult(PI_180);
        // mRotation
        // mRotation.x = PI_180*mRotation.x;
        // mRotation.y = PI_180*mRotation.y;
        // mRotation.z = PI_180*mRotation.z;
        q.setEuler(mRotation);
        // mGravity.set(quatRotateY(rot));
        // quatRotateY(rot, mGravity);
        // TQuat4f q = rot;
        f32 x = ((q.x * q.y * 2.0f) - (q.w * q.z * 2.0f)) + 0.0f;
        f32 y = ((q.x * q.x * 2.0f) + (q.z * q.z * 2.0f)) - 1.0f;
        f32 z = ((q.y * q.z * 2.0f) + (q.w * q.x * 2.0f)) + 0.0f;
        mGravity.set<f32>(x, y, z);
        // mGravity.set(
        //   (       (2.0 * (rot.x * rot.y))  - (2.0 * (rot.w * rot.z))),
        //   ((1.0 - (2.0 * (rot.x * rot.x))) - (2.0 * (rot.z * rot.z))),
        //   (       (2.0 * (rot.y * rot.z))  + (2.0 * (rot.w * rot.x))));
        // JGeometry::TVec3<f32>::scale(&mGravity.x, -1.0);
        mGravity.scale(-1);
    }
    v16 = -1;
    MR::getJMapInfoArg2NoInit(rIter, &v16);
    if (v16 == -1) {
        mWet = false;
    } else {
        mWet = true;
    }
    const char *objName = nullptr;
    MR::getObjectName(&objName, rIter);
    if (MR::isEqualString(objName, "CircleShell")) {
        mStoneType = StoneType::Shell;
        initMember("CircleShell", mNoGravity);
    } else if (MR::isEqualString(objName, "CircleStrawberry")) {
        mStoneType = StoneType::Strawberry;
        initMember("CircleStrawberry", mNoGravity);
    } else {
        mStoneType = StoneType::Stone;
        initMember("SmallStone", mNoGravity);
    }
    initSound(4, 0);
    appear();
}

// todo: put this somewhere

/// not in-place
template <typename T> void swap(T &a, T &b) {
    T temp = a;
    a = b;
    b = temp;
}

// MapObj.a SmallStone.o
void SmallStone::initMember(const char *pName, bool bNoGravity) {
    mStoneMembers = new SmallStoneMember *[mStoneCount];
    MR::declareStarPiece(this, mStoneCount);

    for (s32 i = 0; i < mStoneCount; i++) {
        SmallStoneMember *member = new SmallStoneMember(pName);
        member->_90 = 1.0f;
        member->_94 = false;
        member->mNoGravity = bNoGravity;
        member->_95 = false;
        MR::onCalcAnim(member);
        MR::invalidateClipping(member);
        member->appear();
        if ((s32)mStoneType == StoneType::Shell) {
            // member->mRotation.x = 0.0f;
            // member->mRotation.y = MR::getRandom(-360.0f, 360.0f);
            // member->mRotation.z = 0.0f;
            f32 rand = MR::getRandom(-360.0f, 360.0f);
            member->mRotation.set(0.0f, rand, 0.0f);
            // member->mRotation.set(0.0f,MR::getRandom(-360.0f, 360.0f),0.0f);
            f32 v17 = MR::getRandom(0.75f, 1.25f);
            member->mScale.set(v17);
            // member->mScale.x = v17;
            // member->mScale.y = v17;
            // member->mScale.z = v17;
            MR::startBva(member, "Kind");
            MR::stopBva(member);
            //   HIDWORD(v36) = 1127219200;
            // s32  v19 = (BvaFrameMax + i) % BvaFrameMax;
            //   LODWORD(v36) = v19 ^ 0x80000000;
            // s32 v19;
            // f64 v36;
            // MR::setBvaFrameAndStop(member, (v36 - 4.503601774854144e15));
            // f32 BvaFrameMax = MR::getBvaFrameMax(member, "Kind");
            // s16 bvaFrameMax = BvaFrameMax;
            s32 bvaFrameMax = MR::getBvaFrameMax(member, "Kind");
            MR::setBvaFrameAndStop(member, bvaFrameMax);
            // if (bvaFrameMax == 2) {
            //     member->mAnimation = "Break3";
            // } else if (bvaFrameMax >= 2) {
            //     if (bvaFrameMax == 4) {
            //         member->mAnimation = "Break3";
            //     } else if (bvaFrameMax < 4) {
            //         member->mAnimation = "Break1";
            //     }
            // } else if (bvaFrameMax) {
            //     if (bvaFrameMax >= 0) { member->mAnimation = "Break1"; }
            // } else {
            //     member->mAnimation = "Break2";
            // }
            switch (bvaFrameMax) {
            case 4:
                member->mEffectName = "Break1";
                break;
            case 0:
                member->mEffectName = "Break3";
                break;
            case 2:
                member->mEffectName = "Break0";
                break;
            case 3:
                member->mEffectName = "Break2";
                break;
            default:
                member->mEffectName = "Break2";
                break;
            }
        } else {
            mRotation.set(0.0f);
            // mScale.set(1.0f);
            mScale.set(1.0f, 1.0f, 1.0f);
            // mRotation.x = 0.0f;
            // mRotation.y = 0.0f;
            // mRotation.z = 0.0f;
            // mScale.x = 1.0f;
            // mScale.y = 1.0f;
            // mScale.z = 1.0f;
            member->mEffectName = "Break";
        }
        mStoneMembers[i] = member;
    }
    // if (mStoneType - 1 <= 1) {
    if (mStoneType - 1 <= StoneType::Shell) {
        for (s32 i = 0; i < mStoneCount; i++) {
            s32 random = MR::getRandom(0, i + 1);
            SmallStoneMember *stone = mStoneMembers[i];
            SmallStoneMember *randStone = mStoneMembers[random];
            f32 stoneBvaFrame = MR::getBvaFrame(stone);
            f32 randStoneBvaFrame = MR::getBvaFrame(randStone);
            MR::setBvaFrame(stone, randStoneBvaFrame);
            MR::setBvaFrame(randStone, stoneBvaFrame);
            swap(stone->mEffectName, randStone->mEffectName);
        }
    }
    //   LiveActor::initHitSensor(this_, 1);
    initHitSensor(1);
    //   v29 = JGeometry::TVec3<f32>::TVec3<f32>(&v35, &gZeroVec);i
    //   v30 = MR::addHitSensorMapObjSimple(this_, "Range", 16, v29);
    MR::addHitSensorMapObjSimple(this, "Range", 16, 100.0f, gZeroVec);
    // return v30;
}

SmallStoneMember::SmallStoneMember(char const *pName)
    : ModelObj("SmallStoneMember", pName, nullptr, 10, -1, -2, false), _90(1.0f), _94(false), _95(false), _98(-1),
      mEffectName(nullptr), mNoGravity(true) {}

// MapObj.a SmallStone.o
void SmallStoneMember::animControl() {
    if (_94 == true) {
        if (!MR::isBckPlaying(this, "WindLoop")) {
            _95 = false;
            MR::onCalcAnim(this);
            MR::startBck(this, "WindLoop", 0);
        }
        _94 = false;
    } else if (MR::isBckPlaying(this, "WindLoop")) {
        _95 = false;
        MR::onCalcAnim(this);
        MR::startBck(this, "WindEnd", 0);
        MR::setBckRate(this, _90);
    } else if (!_95 && MR::isBckStopped(this)) {
        _95 = true;
        MR::offCalcAnim(this);
    }
}

void SmallStoneMember::doBreak(SmallStone *host) {
    MR::emitEffect(this, mEffectName);
    if ((s32)host->mStoneType == 2) {
        MR::startSound(this, "SE_OJ_STRAWBERRY_BREAK", -1, -1);
    } else {
        MR::startSound(this, "SE_OJ_SMALL_STONE_BREAK", -1, -1);
    }
    if (mNoGravity) {
        MR::appearStarPiece(host, mPosition, 1, 0.0, 40.0, host->mWet);
    } else {
        TVec3f pos;
        TVec3f grav;
        grav = mGravity;
        grav.scale(30.0f);
        pos = mPosition;
        pos.sub(grav);
        MR::appearStarPiece(host, pos, 1, 0.0f, 40.0f, host->mWet);
    }
    MR::startSound(this, "SE_OJ_STAR_PIECE_BURST", -1, -1);
    MR::offCalcAnim(this);
    MR::hideModel(this);
}
