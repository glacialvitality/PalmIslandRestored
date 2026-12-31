#pragma once

#include "Syati.h" 
#include "Game/LiveActor/LiveActor.h"

class PalmIsland: public LiveActor {
    public:
        PalmIsland(const char*);

        virtual ~PalmIsland();
        virtual void init(const JMapInfoIter&);

        void exeFloat();
        void exeWait();

        /* 0x8C */ s32 _8C;
        /* 0x90 */ TVec3f _90;
        /* 0x9C */ s32 _9C;

        const TVec3f* fetchGravity() const {
            return &mGravity;
        };
};