#ifndef CLIP_H
#define CLIP_H

struct ClipFrameInfo {
    int width;
    int height;
    int x;
    int y;
    int soundCue;
};

/* CountVSync advances the word. Movie unpack timing keeps only the low 16 bits. */
typedef union {
    volatile int ticks;
    volatile short low;
} VSyncCounter;

extern VSyncCounter gVSyncCount;

int DecodeClipFrame(struct ClipFrameInfo *info);
void InitClipDecoder(int x, int y);
int OpenClip(unsigned char *data);
int AdvanceClipFrame(void);
int CountVSync(void);

#endif
