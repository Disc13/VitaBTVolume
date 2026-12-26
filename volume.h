#pragma once
#include <stdint.h>

enum { FRAMES = 512, BYTES = 2048, MAX_STEP = 30, INITIAL = 24, MUTE = 32 };
/* Gain in Q15, from -60 dB to unity in 2 dB steps. */
static const unsigned gain[] = {
    33, 41, 52, 65, 82, 104, 130, 164, 207, 260, 328, 413, 519, 654, 823, 1036, 1305, 1642, 2068, 2603, 3277, 4125, 5193, 6538, 8231, 10362, 13045, 16423, 20675, 26029, 32768
};

static inline int valid_level(unsigned x) {
    return x < 64 && (x & 31) <= MAX_STEP;
}
static inline unsigned target(unsigned x) {
    return (x & MUTE) ? 0 : gain[x & 31];
}
static inline unsigned pack_config(unsigned level) {
    return 0x56420100u | level;
}
static inline int decode(const unsigned data[2], unsigned *level) {
    unsigned v = data[0] & 255;
    if (!valid_level(v) || data[0] != pack_config(v) || data[1] != ~data[0]) return 0;
    *level = v;
    return 1;
}

/* Delay single presses slightly so a chord does not move the saved level. */
typedef struct { unsigned key, since, last, fired, chord; } Keys;
static inline unsigned update(Keys *k, unsigned key, unsigned now, unsigned level) {
    if (!key) {
        unsigned tap = k->fired || k->chord ? 0 : k->key;
        *k = (Keys){0};
        if (!tap) return level;
        key = tap;
    } else if (k->chord) {
        return level;
    } else if (key == 3) {
        k->chord = 1;
        return level ^ MUTE;
    } else if (key != k->key) {
        *k = (Keys){ .key = key, .since = now };
        return level;
    } else {
        unsigned held = now - k->since;
        if (held < 60000 || (k->fired && (held < 420000 || now - k->last < 120000)))
            return level;
        k->fired = 1;
        k->last = now;
    }
    if (level & MUTE) return key == 1 ? level & 31 : level;
    if (key == 1) return level < MAX_STEP ? level + 1 : level;
    return level ? level - 1 : MUTE;
}

static inline int audio_block(const void *buf, unsigned size) {
    return buf && !((uintptr_t)buf & 3u) && size == BYTES;
}

/* Ramp over one block. Each stereo pair shares the same gain. */
static inline void scale_block(const int16_t *src, int16_t *dst, int from, int to) {
    int ramp = from * FRAMES;
    for (int i = 0; i < FRAMES * 2; i += 2) {
        ramp += to - from;
        int factor = ramp >> 9;
        dst[i] = (int16_t)((src[i] * factor + 16384) >> 15);
        dst[i+1] = (int16_t)((src[i+1] * factor + 16384) >> 15);
    }
}
#ifndef __vita__
static inline unsigned peak(const int16_t *pcm) {
    unsigned max = 0;
    for (int i = 0; i < FRAMES * 2; ++i) {
        int x = pcm[i];
        unsigned a = x < 0 ? -x : x;
        if (a > max) max = a;
    }
    return max;
}

#endif
