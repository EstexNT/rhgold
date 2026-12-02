#ifndef _MAIN_SND_H_
#define _MAIN_SND_H_

#include "global.h"

struct CSNDHandle {
    NNSSndHandle mHandle;
    BOOL mActive;
    BOOL mPaused;
    BOOL mPausingDisabled;
    BOOL mPreserved;
    u32 mPreserveID;
    s32 mVolume;
    s32 mTrackPitch;
    s32 mTrackPan;
    s32 mTrackPanRange;
    s32 mSpeed;
    u16 mTrackBitMask;
    u16 mTrackVolume;
    s32 *mModTempo;
    s32 unk34;
    s32 mModPitch;
};


CSNDHandle *sndHandleGet(void);
CSNDHandle *sndHandleGetPreserved(u32 id);
void sndHandleUnpreserve(CSNDHandle *handle);
void sndHandleUnpreserveByID(u32 id);
void sndHandleStartSeq(CSNDHandle *handle, s32 seq);
void sndHandleStartSeqArc(CSNDHandle *handle, s32 seqArc, s32 seq);
void sndHandleStartSeqArcEx(CSNDHandle *handle, s32 player, s32 seqArc, s32 seq);
CSNDHandle *sndHandlePlaySeq(s32 seqArc, s32 seq);
CSNDHandle *sndHandlePlaySeqEx(s32 player, s32 seqArc, s32 seq);
void sndHandleStopSeq(CSNDHandle *handle, s32 fadeFrame);
void sndHandleStopSeqPreserved(u32 id, s32 fadeFrame);
void sndStopSeqIdx(s32 seqArc, s32 seq, s32 fadeFrame);
void sndStopSeqAll(s32 fadeFrame);
BOOL sndHandleAttached(CSNDHandle *handle);
void sndHandlePause(CSNDHandle *handle, BOOL pause);
void sndHandlePauseAll(BOOL pause);
s32 sndHandleGetTick(CSNDHandle *handle);
void sndHandleSetSpeed(CSNDHandle *handle, s32 speed);
void sndHandleSetVolume(CSNDHandle *handle, s32 volume);
void sndHandleSetTrackVolume(CSNDHandle *handle, u32 track, s32 volume);
void sndHandleSetTrackPitch(CSNDHandle *handle, s32 pitch);
void sndHandleSetTrackPan(CSNDHandle *handle, s32 pan);
void sndHandleSetPausingDisabled(CSNDHandle *handle, BOOL pauseDisabled);
void sndHandleSetUnkModTempo(CSNDHandle *handle);
void sndHandleSetUnkModTempoAll(void);
s32 sndHandleGetTempo(CSNDHandle *handle);
s32 sndHandleGetRealTempo(CSNDHandle *handle);
void sndHandleSetMod(CSNDHandle *handle, s32 *modTempo, s32 modPitch);

void sndInit(void);
void sndArcInit(char *file, NNSSndArc *arc, NNSSndHeapHandle *heap, u8 *startAddr, u32 size, BOOL initStrm);
void sndUpdate(void);
void sndLoadSeq(s32 seq, NNSSndHeapHandle heap);
void sndLoadSeqArc(s32 seqArc, NNSSndHeapHandle heap);
void sndLoadBank(s32 bank, NNSSndHeapHandle heap);
void sndLoadGroup(s32 group, NNSSndHeapHandle heap);
s32 sndGetCurrentLevel(NNSSndHeapHandle heap);
s32 sndSaveState(NNSSndHeapHandle heap);
void sndLoadState(s32 level, NNSSndHeapHandle heap);

// TODO: Add NPDivLoadSound

#endif
