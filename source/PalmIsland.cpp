#include "PalmIsland.h"

namespace NrvPalmIsland {
    FULL_NERVE(PalmIslandNrvWait, PalmIsland, Wait);
    FULL_NERVE(PalmIslandNrvFloat, PalmIsland, Float);
};  // namespace NrvPalmIsland

PalmIsland::~PalmIsland() {
}

PalmIsland::PalmIsland(const char* pName) : LiveActor(pName) {
    _8C = 0;
    _90.x = 0.0f;
    _90.y = 0.0f;
    _90.z = 0.0f;
    _9C = 0;
}

void PalmIsland::init(const JMapInfoIter& rIter) {
    HitSensor* sensor;
    MR::initDefaultPos(this, rIter);
    MR::processInitFunction(this, rIter, false); //initModelManagerWithAnm("PalmIsland", nullptr, false);
    MR::connectToSceneMapObj(this);
    initHitSensor(1);
    MR::addBodyMessageSensorMapObj(this);
    sensor = getSensor("body");
    MR::initCollisionParts(this, "PalmIsland", sensor, nullptr);
    initEffectKeeper(0, nullptr, false);
    initSound(2, false, false, false);
    MR::setClippingTypeSphereContainsModelBoundingBox(this, 100.0f);
    _8C = MR::getRandom(0l, 60);
    //initNerve(GET_NERVE(PalmIsland, PalmIslandNrvWait));
    initNerve(&NrvPalmIsland::PalmIslandNrvWait::sInstance, 0);
    makeActorAppeared();
}

inline void PalmIsland::exeWait() {
    if (MR::isStep(this, _8C)) {
        //setNerve(GET_NERVE(PalmIsland, PalmIslandNrvFloat));
        setNerve(&NrvPalmIsland::PalmIslandNrvFloat::sInstance);
    }
}

// required to match
// TODO remove
#pragma push
#pragma opt_propagation off
void PalmIsland::exeFloat() {
    if (MR::isFirstStep(this)) {
        _90 = mTranslation;
        MR::emitEffect(this, "Ripple");
        MR::setEffectHostSRT(this, "Ripple", &_90, nullptr, nullptr);
    }

    f32 value = MR::sinDegree(90.0f + 1.44f * getNerveStep()) * 1.5f;
    bool temp = false;

    if (value > 0.0f) {
        temp = true;
    }

    if (temp != _9C) {
        MR::startSound(this, "SE_OJ_PALM_ISLAND_WAVE");
    }

    _9C = temp;
    mVelocity.scale(value, *fetchGravity());
}
#pragma pop