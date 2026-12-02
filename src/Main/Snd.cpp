#include "Main/Snd.h"

void sndHandleReset(CSNDHandle *handle) {
    handle->mActive = FALSE;
    handle->mPaused = FALSE;
    handle->mPausingDisabled = FALSE;
    handle->mPreserved = FALSE;
    handle->mPreserveID = 0;
    handle->mVolume = 127;
    handle->mTrackPitch = 0;
    handle->mTrackPan = 0;
    handle->mTrackPanRange = 127;
    handle->mSpeed = INT_TO_FIXED(1.0);
    handle->mTrackBitMask = 0;
    handle->mTrackVolume = 127;
    handle->mModTempo = NULL;
    handle->mModPitch = 0;
}

void sndHandleOptimize(void) {

}

CSNDHandle *sndHandleGetFree(void) {

}

CSNDHandle *sndHandleGet(void) {
    CSNDHandle *handle;

    handle = sndHandleGetFree();
    if (handle != NULL) {
        return handle;
    }

    sndHandleOptimize();
    return sndHandleGetFree();
}

void sndHandleInit(void) {

}

s32 sndHandleGetPitchMod(s32 speedMod) {

}

s24_8 sndHandleGetSpeedMod(CSNDHandle *handle) {
    if (handle->mModTempo == NULL) {
        return INT_TO_FIXED(1.0);
    }

    s32 modTempo = *handle->mModTempo;
    s32 tempo = sndHandleGetTempo(handle);
    if (!modTempo || !tempo) {
        return INT_TO_FIXED(1.0);
    }
    return INT_TO_FIXED(modTempo) / tempo;
}

void sndHandleUpdate(void) {
    
}

CSNDHandle *sndHandleGetPreserved(u32 id) {
    CSNDHandle *handle;

    handle = sndHandleGet();
    if (handle != NULL) {
        handle->mPreserved = TRUE;
        handle->mPreserveID = id;
        return handle;
    }
    return NULL;
}

void sndHandleUnpreserve(CSNDHandle *handle) {

}

void sndHandleUnpreserveByID(u32 id) {

}

void sndHandleStartSeq(CSNDHandle *handle, s32 seq) {
    if (handle == NULL) {
        return;
    }

    sndHandleStopSeq(handle, 0);
    NNS_SndArcPlayerStartSeq(&handle->mHandle, seq);
    handle->mActive = TRUE;
}

void sndHandleStartSeqArc(CSNDHandle *handle, s32 seqArc, s32 seq) {
    if (handle == NULL) {
        return;
    }

    sndHandleStopSeq(handle, 0);
    NNS_SndArcPlayerStartSeqArc(&handle->mHandle, seqArc, seq);
    handle->mActive = TRUE;
}

void sndHandleStartSeqArcEx(CSNDHandle *handle, s32 player, s32 seqArc, s32 seq) {
    if (handle == NULL) {
        return;
    }

    sndHandleStopSeq(handle, 0);
    NNS_SndArcPlayerStartSeqArcEx(&handle->mHandle, player, -1, -1, seqArc, seq);
    handle->mActive = TRUE;
}

CSNDHandle *sndHandlePlaySeq(s32 seqArc, s32 seq) {
    CSNDHandle *handle = sndHandleGet();
    
    sndHandleStartSeqArc(handle, seqArc, seq);
    return handle;
}

CSNDHandle *sndHandlePlaySeqEx(s32 player, s32 seqArc, s32 seq) {
    CSNDHandle *handle = sndHandleGet();
    
    sndHandleStartSeqArcEx(handle, player, seqArc, seq);
    return handle;
}

void sndHandleStopSeq(CSNDHandle *handle, s32 fadeFrame) {
    if (handle == NULL) {
        return;
    }

    if (handle->mActive) {
        NNS_SndPlayerStopSeq(&handle->mHandle, fadeFrame);
    }
}

void sndHandleStopSeqPreserved(u32 id, s32 fadeFrame) {

}

void sndStopSeqIdx(s32 seqArc, s32 seq, s32 fadeFrame) {
    NNS_SndPlayerStopSeqBySeqArcIdx(seqArc, seq, fadeFrame);
}

void sndStopSeqAll(s32 fadeFrame) {
    NNS_SndPlayerStopSeqAll(fadeFrame);
}

BOOL sndHandleAttached(CSNDHandle *handle) {
    if (handle == NULL) {
        return FALSE;
    }

    BOOL valid = NNS_SndHandleIsValid(&handle->mHandle);
    handle->mActive = valid;
    return valid;
}

void sndHandlePause(CSNDHandle *handle, BOOL pause) {
    if (handle == NULL) {
        return;
    }

    if (handle->mPaused != pause) {
        handle->mPaused = pause;
        if (!handle->mPausingDisabled) {
            NNS_SndPlayerPause(&handle->mHandle, pause);
        }
    }
}

void sndHandlePauseAll(BOOL pause) {

}

s32 sndHandleGetTick(CSNDHandle *handle) {
    if (handle == NULL) {
        return 0;
    }

    return NNS_SndPlayerGetTick(&handle->mHandle);
}

void sndHandleSetSpeed(CSNDHandle *handle, s32 speed) {
    if (handle == NULL) {
        return;
    }

    handle->mSpeed = speed;
}

void sndHandleSetVolume(CSNDHandle *handle, s32 volume) {
    if (handle == NULL) {
        return;
    }

    handle->mVolume = volume;
}

void sndHandleSetTrackVolume(CSNDHandle *handle, u32 track, s32 volume) {
    if (handle == NULL) {
        return;
    }

    handle->mTrackBitMask = track;
    handle->mTrackVolume = MATH_CLAMP(volume, 0, 127);
}

void sndHandleSetTrackPitch(CSNDHandle *handle, s32 pitch) {
    if (handle == NULL) {
        return;
    }

    handle->mTrackPitch = pitch;
}

void sndHandleSetTrackPan(CSNDHandle *handle, s32 pan) {
    if (handle == NULL) {
        return;
    }

    handle->mTrackPan = pan;
}

void sndHandleSetPausingDisabled(CSNDHandle *handle, BOOL pauseDisabled) {
    if (handle == NULL) {
        return;
    }

    handle->mPausingDisabled = pauseDisabled;
}

void sndHandleSetUnkModTempo(CSNDHandle *handle) {
    if (handle == NULL) {
        return;
    }

    if (handle->mModTempo == NULL) {
        return;
    }

    handle->unk34 = *handle->mModTempo;
    handle->mModTempo = &handle->unk34;
}

void sndHandleSetUnkModTempoAll(void) {

}

s32 sndHandleGetTempo(CSNDHandle *handle) {

}

s32 sndHandleGetRealTempo(CSNDHandle *handle) {
    s24_8 tempoAdj = sndHandleGetTempo(handle);

    tempoAdj *= handle->mSpeed;
    if (handle->mModTempo != NULL) {
        tempoAdj = FIXED_TO_INT(tempoAdj * *handle->mModTempo);
    }
    return FIXED_TO_INT(tempoAdj + INT_TO_FIXED(0.5));
}

void sndHandleSetMod(CSNDHandle *handle, s32 *modTempo, s32 modPitch) {
    if (handle == NULL) {
        return;
    }

    handle->mModTempo = modTempo;
    handle->mModPitch = modPitch;
}


void sndInit(void) {
    NNS_SndInit();
    sndHandleInit();
}

void sndArcInit(char *file, NNSSndArc *arc, NNSSndHeapHandle *heap, u8 *startAddr, u32 size, BOOL initStrm) {

}

void sndUpdate(void) {
    NNS_SndUpdateDriverInfo();
    sndHandleUpdate();
    NNS_SndMain();
}

void sndLoadSeq(s32 seq, NNSSndHeapHandle heap) {
    NNS_SndArcLoadSeq(seq, heap);
}

void sndLoadSeqArc(s32 seqArc, NNSSndHeapHandle heap) {
    NNS_SndArcLoadSeqArc(seqArc, heap);
}

void sndLoadBank(s32 bank, NNSSndHeapHandle heap) {
    NNS_SndArcLoadBank(bank, heap);
}

void sndLoadGroup(s32 group, NNSSndHeapHandle heap) {
    NNS_SndArcLoadGroup(group, heap);
}

s32 sndGetCurrentLevel(NNSSndHeapHandle heap) {
    return NNS_SndHeapGetCurrentLevel(heap);
}

s32 sndSaveState(NNSSndHeapHandle heap) {
    s32 unused = NNS_SndHeapGetCurrentLevel(heap);
    s32 level = NNS_SndHeapSaveState(heap);
    if (level < 0) {
        OS_Panic("");
    }
    return level;
}

void sndLoadState(s32 level, NNSSndHeapHandle heap) {
    NNS_SndHeapLoadState(heap, level);
}

// TODO: Add NPDivLoadSound
