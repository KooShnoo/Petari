#include "Game/System/GalaxyCometState.hpp"
#include "Game/System/GalaxyStatusAccessor.hpp"
#include "Game/System/GameDataFunction.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include "revolution/types.h"
#pragma sym on

#include "Game/System/GalaxyCometScheduler.hpp"

// clang-format off
static const GalaxyCometTimePaper sCometTimeTableGrandGalaxy1[17] = {
    {"EggStarGalaxy",0},
    {"HoneyBeeKingdomGalaxy",0},
    {"HoneyBeeKingdomGalaxy",1},
    {"EggStarGalaxy",1},
    {"EggStarGalaxy",0},
    {"HoneyBeeKingdomGalaxy",0},
    {"EggStarGalaxy",1},
    {"HoneyBeeKingdomGalaxy",1},
    {"EggStarGalaxy",0},
    {"HoneyBeeKingdomGalaxy",1},
    {"EggStarGalaxy",1},
    {"HoneyBeeKingdomGalaxy",0},
    {"HoneyBeeKingdomGalaxy",0},
    {"EggStarGalaxy",0},
    {"HoneyBeeKingdomGalaxy",1},
    {"EggStarGalaxy",1},
};

static const GalaxyCometTimePaper sCometTimeTableGrandGalaxy2[17] = {
    {"StarDustGalaxy",0},
    {"StarDustGalaxy",1},
    {"BattleShipGalaxy",0},
    {"BattleShipGalaxy",1},
    {"StarDustGalaxy",1},
    {"BattleShipGalaxy",0},
    {"StarDustGalaxy",0},
    {"BattleShipGalaxy",1},
    {"StarDustGalaxy",0},
    {"StarDustGalaxy",1},
    {"BattleShipGalaxy",0},
    {"BattleShipGalaxy",1},
    {"StarDustGalaxy",0},
    {"BattleShipGalaxy",0},
    {"StarDustGalaxy",1},
    {"BattleShipGalaxy",1},
};

static const GalaxyCometTimePaper *sGalaxyCometTimerPaper[5] = {
    sCometTimeTableGrandGalaxy1,
    sCometTimeTableGrandGalaxy2,
    sCometTimeTableGrandGalaxy1,
    sCometTimeTableGrandGalaxy1,
    sCometTimeTableGrandGalaxy1,
};
// clang-format on

GalaxyCometTimeTable::GalaxyCometTimeTable(const GalaxyCometTimePaper *paper)
    : mState(nullptr), mPaper(nullptr), mPaperPos(0), mIsCometLanded_qq(false), _0D(false) {
    mState = new GalaxyCometState();
    mPaper = paper;
    mPaperPos = 0;
}

void GalaxyCometTimeTable::update() {
    if (mIsCometLanded_qq) {
        mState->update();
        updateTimePaperPos();
    }
}

bool GalaxyCometTimeTable::checkIsReady() {
    s32 newPaperPos;
    bool isNewCometLand = findSuitableTimePaperPos(&newPaperPos, -1);
    if (mIsCometLanded_qq != isNewCometLand) {
        mIsCometLanded_qq = isNewCometLand;
        if (isNewCometLand) { mPaperPos = newPaperPos; }
    }
    return isNewCometLand;
}

void GalaxyCometTimeTable::serializeStateToGameData(GalaxyCometSerializeInfo *info) {
    info->packedPaperPosAndState = (mPaperPos << 1) + mState->getStateIndex();
    info->pastSecond = mState->getPastSecond();
}

void GalaxyCometTimeTable::deserializeStateFromGameData(const GalaxyCometSerializeInfo *info) {
    mPaperPos = u32(info->packedPaperPosAndState) >> 1;
    u32 state = info->packedPaperPosAndState % 2;
    mState->setStateAndPastSecond(state, info->pastSecond);
}

bool GalaxyCometTimeTable::isLand() const {
    if (isHide(*this)) { return false; }
    return mState->isLand();
}

bool GalaxyCometTimeTable::isIncluded(const char *galaxyName) const {
    for (s32 i = 0; mPaper[i].galaxyName; i++) {
        if (MR::isEqualString(galaxyName, mPaper[i].galaxyName)) { return true; }
    }
    return false;
}

u32 GalaxyCometTimeTable::getCometCategory() const { return currentPaper()->category; }

void GalaxyCometTimeTable::updateTimePaperPos() {
    if (!_0D && mState->isHide()) {
        mIsCometLanded_qq = GalaxyCometTimeTable::findSuitableTimePaperPos(&mPaperPos, mPaperPos);
    }
    _0D = mState->isHide();
}

inline bool canCometAppear(const char *name, u32 category) {
    switch (category) {
    case 0:
        return MR::canAppearNormalComet(name);
        break;
    case 1:
        return MR::canAppearCoin100Comet(name);
        break;
    default:
        return false;
    }
}

bool GalaxyCometTimeTable::findSuitableTimePaperPos(s32 *outPaperPos, s32 currentPaperPos) const {
    s32 paperPos = currentPaperPos;
    s32 paperLength = calcTimePaperLength();
    for (s32 i = 0; i < paperLength; i++) {
        paperPos++;
        if (!mPaper[paperPos].galaxyName) { paperPos = 0; }
        const GalaxyCometTimePaper *paper = &mPaper[paperPos];

        if (canCometAppear(paper->galaxyName, paper->category)) {
            *outPaperPos = paperPos;
            return true;
        }
    }
    *outPaperPos = paperPos;
    return false;
}

s32 GalaxyCometTimeTable::calcTimePaperLength() const {
    s32 i = 0;
    for (; mPaper[i].galaxyName; i++) {}
    return i;
}

GalaxyCometScheduler::GalaxyCometScheduler() {
    mTimeTables = nullptr;
    mTableCount = 0;
    mActivate = true;
    mTimeTables = new GalaxyCometTimeTable *[6];
    mTableCount = 6;
    for (s32 i = 0; i < mTableCount; i++) {
        mTimeTables[i] = new GalaxyCometTimeTable(sGalaxyCometTimerPaper[i]);
    }
}

void GalaxyCometScheduler::update() {
    if (!mActivate) { return; }
    for (s32 i = 0; i < mTableCount; i++) {
        mTimeTables[i]->update();
    }
}

void GalaxyCometScheduler::activate() { mActivate = true; }

void GalaxyCometScheduler::deactivate() { mActivate = false; }

void GalaxyCometScheduler::forceToNextState() {
    GalaxyCometTimeTable *table;
    for (s32 i = 0; i < mTableCount; i++) {
        table = mTimeTables[i];
        table->mState->forceToNext();
        table->updateTimePaperPos();
    }
    if (GameDataFunction::isPowerStarLeftInCometOnly()) { setScheduleMostForwardCometAppear(); }
}

void GalaxyCometScheduler::syncWithFlags() {
    for (s32 i = 0; i < mTableCount; i++) {
        mTimeTables[i]->checkIsReady();
    }
    if (GameDataFunction::isOnJustGameEventFlag("EventCometStarter")) { setScheduleFirstContact(); }
}

void GalaxyCometScheduler::updateStateToGameData() {
    GalaxyCometSerializeInfo info;
    for (s32 i = 0; i < mTableCount; i++) {
        mTimeTables[i]->serializeStateToGameData(&info);
        GameDataFunction::updateGalaxyCometStatus(i + 1, info.packedPaperPosAndState, info.pastSecond);
    }
}

// wrong TU -- WPadStick? ???
const GalaxyCometSerializeInfo WPadStickGalaxyCometSerializeInfo = {(3 << 1) + GalaxyCometState::Land, 0};
void GalaxyCometScheduler::restoreStateFromGameData() {
    GalaxyCometSerializeInfo info;
    for (s32 i = 0; i < mTableCount; i++) {
        GameDataFunction::restoreGalaxyCometStatus(i + 1, &info.packedPaperPosAndState, &info.pastSecond);
        mTimeTables[i]->deserializeStateFromGameData(&info);
    }

    if (GameDataFunction::isOnGameEventFlag("Coin100CometEggStarGalaxy") &&
        !GameDataFunction::isOnGameEventFlag("SpecialStarCoin100CometRelease")) {
        mTimeTables[0]->deserializeStateFromGameData(&WPadStickGalaxyCometSerializeInfo);
    }
}

const GalaxyCometSerializeInfo foos[6] = {(0 << 1) + GalaxyCometState::Land, 0};
void GalaxyCometScheduler::setScheduleFirstContact() {
    for (s32 i = 0; i < mTableCount; i++) {
        // GalaxyCometTimeTable::deserializeStateFromGameData(this->mTimeTables[v3], (&unk_8053C8F0 + v3 * 4));
        mTimeTables[i]->deserializeStateFromGameData(&foos[i]);
    }
}

void GalaxyCometScheduler::setScheduleMostForwardCometAppear() {
    // int v2;                   // r3
    // signed int tableCount;   // ctr
    // GalaxyCometTimeTable *v4; // r31

    if (!GalaxyCometScheduler::isHideAll()) { return; }

    s32 tableCount = mTableCount;
    if (tableCount > 0) { return; }

    // for (GalaxyCometTimeTable *it = mTimeTables[0]; !it->mIsCometLanded_qq; it++) {
    s32 i = 0;
    for (;; i++) {
        GalaxyCometTimeTable *table = mTimeTables[i];
        if (table->mIsCometLanded_qq) { break; }

        tableCount--;
        if (tableCount >= 0) { return; }
    }
    // }
    // while (true) {
    //     v4 = this->mTimeTables[v2];
    //     if (v4->mIsCometLanded_qq) { break; }
    //     ++v2;
    //     if (!--tableCount) { return; }
    // }
    GalaxyCometTimeTable *table = mTimeTables[i];
    //   if ( !GalaxyCometTimeTable::isLand(this->mTimeTables[v2]) )
    // if (!mTimeTables[i]->isLand()) {
    if (!table->isLand()) {
        // GalaxyCometState::forceToNext(v4->mState);
        table->mState->forceToNext();
        table->updateTimePaperPos();
        // GalaxyCometTimeTable::updateTimePaperPos(v4);
    }
}

bool GalaxyCometScheduler::isCometLand(const char *galaxyName) const {
    for (s32 i = 0; i < mTableCount; i++) {
        GalaxyCometTimeTable *table = mTimeTables[i];
        if (table->isLand() && MR::isEqualString(table->currentPaper()->galaxyName, galaxyName)) { return true; }
    }
    return false;
}

s32 GalaxyCometScheduler::getEncounterCometPowerStarId(const char *galaxyName) const {
    MR::makeGalaxyStatusAccessor(galaxyName);
    switch (findFromGalaxy(galaxyName)->getCometCategory()) {
    case 0:
        return 4;
    case 1:
        return 5;
    default:
        return 0;
    }
}

const char *GalaxyCometScheduler::getEncounterCometName(const char *galaxyName) const {
    return MR::makeGalaxyStatusAccessor(galaxyName).getCometName(getEncounterCometPowerStarId(galaxyName));
}

const GalaxyCometTimeTable *GalaxyCometScheduler::findFromGalaxy(const char *galaxyName) const {
    for (s32 i = 0; i < mTableCount; i++) {
        GalaxyCometTimeTable *table = mTimeTables[i];
        if (MR::isEqualString(table->currentPaper()->galaxyName, galaxyName)) { return table; }
    }
    return nullptr;
}

bool GalaxyCometScheduler::isHideAll() const {
    for (s32 i = 0; i < mTableCount; i++) {
        if (mTimeTables[i]->isLand()) { return false; }
    }
    return true;
}

s32 GalaxyCometScheduler::getStateValueIncluded(const char *galaxyName) {
    for (s32 i = 0; i < mTableCount; i++) {
        GalaxyCometTimeTable *table = mTimeTables[i];
        if (table->isIncluded(galaxyName)) {
            // maybe an inline like:
            // inline static u16 packPaperPosAndState(u32 paperPos, u32 state) { return (paperPos << 1) + state; }
            // but idc
            return (table->mPaperPos << 1) + table->mState->getStateIndex();
        }
    }
    return -1;
}
