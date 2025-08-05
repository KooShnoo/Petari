#include "Game/System/GalaxyCometState.hpp"

struct GalaxyCometTimePaper {
    const char *galaxyName;
    /// @todo this is porbably an enum
    u32 category;
};

struct GalaxyCometSerializeInfo {
    u16 packedPaperPosAndState;
    u16 pastSecond;
};

class GalaxyCometTimeTable {
public:
    GalaxyCometTimeTable(const GalaxyCometTimePaper *paper);
    void update();
    bool checkIsReady();
    void serializeStateToGameData(GalaxyCometSerializeInfo *);
    void deserializeStateFromGameData(const GalaxyCometSerializeInfo *);
    inline const GalaxyCometTimePaper *currentPaper() const { return &mPaper[mPaperPos]; }
    inline bool isHide(const GalaxyCometTimeTable &table) const { return !table.mIsCometLanded_qq; }
    bool isLand() const;
    bool isIncluded(const char *) const;
    u32 getCometCategory() const;
    void updateTimePaperPos();
    bool findSuitableTimePaperPos(long *, long) const;
    s32 calcTimePaperLength() const;

    GalaxyCometState *mState;
    const GalaxyCometTimePaper *mPaper;
    s32 mPaperPos;
    bool mIsCometLanded_qq;
    bool _0D;
};

class GalaxyCometScheduler {
public:
    GalaxyCometScheduler();
    void update();
    void activate();
    void deactivate();
    void forceToNextState();
    void syncWithFlags();
    void updateStateToGameData();
    void restoreStateFromGameData();
    void setScheduleFirstContact();
    void setScheduleMostForwardCometAppear();
    bool isCometLand(const char *) const;
    s32 getEncounterCometPowerStarId(const char *) const;
    const char *getEncounterCometName(const char *) const;
    const GalaxyCometTimeTable *findFromGalaxy(const char *) const;
    bool isHideAll() const;
    s32 getStateValueIncluded(const char *);

    GalaxyCometTimeTable **mTimeTables;
    s32 mTableCount;
    bool mActivate;
};
