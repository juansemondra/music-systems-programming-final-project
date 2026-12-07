#ifndef AUXILIARY_H
#define AUXILIARY_H

typedef struct AUDIO_FILE {
    char* filename;
    char line[256];
    float start_time;
    float gain;
    float pan;
} AUDIO_FILE;

#endif