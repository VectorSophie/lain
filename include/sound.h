#ifndef SOUND_H
#define SOUND_H

/* SND.BIN VAB programs, named for their cues, not the underlying VAG samples.
 * Programs 2, 3 and 22 are unused; 24 and 25 are the grid music pair. */
typedef enum {
    SFX_SELECT = 0,
    SFX_CURSOR_MOVE = 1,
    SFX_LEVEL_UP = 4,
    SFX_LEVEL_DOWN = 5,
    SFX_COLUMN_TURN_START = 6,
    SFX_SYSTEM_MENU_OPEN = 7,
    SFX_LEVEL_TRAVEL_START = 8,
    SFX_LEVEL_TRAVEL_STEP = 9,
    SFX_RING_SETTLE = 10,
    SFX_COLUMN_TURN_STEP = 11,
    SFX_CELL_OPEN = 12,
    SFX_CELL_SPIN_START = 13,
    SFX_CELL_SPIN_AWAY = 14,
    SFX_CELL_SPLIT = 15,
    SFX_CELL_SCATTER = 16,
    SFX_REFUSE_SPARK = 17,
    SFX_REFUSE_PULSE = 18,
    SFX_REFUSE_VANISH = 19,
    SFX_IDLE_CLIP_36 = 20,
    SFX_IDLE_CLIP_42 = 21,
    SFX_PIECE_BURST = 23,
    SFX_CONFIRM = 26,
    SFX_CANCEL = 27,
    SFX_ALERT = 28,
    SFX_GRID_TILT = 29,
    SFX_PROCEED = 30,
    SFX_CELL_APPEAR = 31
} SoundEffectId;

void InitSound(int reset);
void SoundVSync(void);
void PlaySound(SoundEffectId program);
void StartSound(SoundEffectId program);
void StopSound(void);
void PlayMusic(void);
void FadeOutMusic(void);
void FadeInMusic(void);
void SelectMusic(int index);
void StopGridMusic(void);

#endif
