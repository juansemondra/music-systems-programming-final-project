#include <sndfile.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "auxiliary.h"

#define PI 3.141592654

int main (int argc, char *argv[])
{
    if (argc < 2) { 
        fprintf(stderr, "Usage: %s <file>\n", argv[0]); 
        return 1; 
    }

    int file_array_capacity     = 1;
    int file_array_size         = 1;

    AUDIO_FILE  *audioIO_array  = malloc(file_array_capacity * sizeof(AUDIO_FILE));
    if (!audioIO_array) { 
        perror("malloc"); 
        return 1; 
    }

    FILE *file = fopen(argv[1], "r");
    
    if(!file) {
        printf("Error opening file.\n");
        free(audioIO_array);
        return 1;
    }

    char buf[1024];
    char name[256];

    // READ FIRST THE IO FILE AND STORE IT DYNAMICALLY IN AUDIOIO_ARRAY

    while (fgets(buf, sizeof buf, file)) {
        char *p = buf + strspn(buf, " \t");              // skip leading whitespace
        if (*p == '#' || *p == '\n' || *p == '\r' || *p == '\0')
            continue;                                    // comment or blank line

        AUDIO_FILE e = { .pan = 0.0f };                  // pan defaults to 0
        int got = sscanf(p, "%255s %f %f %f", name, &e.start_time, &e.gain, &e.pan);
        if (got < 3) {                                   // need at least file, start, gain
            fprintf(stderr, "Skipping bad line: %s", buf);
            continue;
        }

        e.filename = strdup(name);                       // filename is a char*, so copy it
        if (!e.filename) { 
            perror("strdup"); 
            break; 
        }

        // store the raw line (without the trailing newline) in e.line
        snprintf(e.line, sizeof e.line, "%s", p);
        e.line[strcspn(e.line, "\r\n")] = '\0';

        if (file_array_size == file_array_capacity) {
            int new_cap = file_array_capacity * 2;
            AUDIO_FILE *tmp = realloc(audioIO_array, new_cap * sizeof *audioIO_array);
            if (!tmp) { perror("realloc"); free(e.filename); break; }
            audioIO_array = tmp;
            file_array_capacity = new_cap;
        }
        audioIO_array[file_array_size++] = e;
    }
    fclose(file);


    // Array declaration for info (per audio file) and SND file for audio stream.
    // By having an array according the data in the AudioIO_file array we can verify
    // matching sample rate, and get our biggest frame so that the mixing is done accordingly.

    SF_INFO     *info_array     = malloc(file_array_capacity * sizeof(SF_INFO));
    SNDFILE     **file_array    = malloc(file_array_capacity * sizeof(SNDFILE *));

    // Create the audio stream per array element.

    for(int i = 0; i < file_array_size; i++){
        memset(&info_array[i], 0, sizeof(SF_INFO));
        file_array[i] = sf_open(audioIO_array[i].filename, SFM_READ, &info_array[i]);
        if (!file_array[i]) {
            fprintf(stderr, "Error opening audio file: %s\n", audioIO_array[i].filename);
            free(audioIO_array[i].filename);
            continue;
        }
    }

    // Check for audio sample rate

    float entrant_sample_rate = info_array[0].samplerate;
    for(int i = 0; i < file_array_size; i++){
        if(entrant_sample_rate != info_array[i].samplerate){
            fprintf(stderr, "Sample rates of entrant files do not match.\n");
            free(audioIO_array);
            free(info_array);
            free(file_array);
            return 1;
        }
    }

    float max_frames = 0;

    // Check for the max frames so the output file is as long as the longest input file.
    for(int i = 0; i < file_array_size; i++){
        if(max_frames < info_array[i].frames) max_frames = info_array[i].frames;
    }

    // Create read buffer on for stereo.
    float *read_buffer = malloc(max_frames * 2 * sizeof(float));
    if (!read_buffer) { 
        for(int i = 0; i < file_array_size; i++){
            sf_close(file_array[i]);
        }
        free(audioIO_array);
        free(info_array);
        free(file_array);
        return 1; 
    }

    // Create output mixed file

    // Open output file
    SF_INFO out_info = {0};
    out_info.samplerate = entrant_sample_rate;
    out_info.channels = 2;
    out_info.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE *out_file = sf_open("mixfile.wav", SFM_WRITE, &out_info);
    if (!out_file) {
        for(int i = 0; i < file_array_size; i++){
            sf_close(file_array[i]);
        }
    
        free(audioIO_array);
        free(info_array);
        free(file_array);
        free(read_buffer);
        return 1;
    }

    float *write_buffer = malloc(max_frames * 2 * sizeof(float));
    if (!write_buffer){
        for(int i = 0; i < file_array_size; i++){
            sf_close(file_array[i]);
        }
        sf_close(out_file);
        free(audioIO_array);
        free(info_array);
        free(file_array);
        free(read_buffer);
    }

    /* TODO */
    // Sum loop 

    // Close files and free memory
    for(int i = 0; i < file_array_size; i++){
        sf_close(file_array[i]);
    }
    sf_close(out_file);
    free(audioIO_array);
    free(info_array);
    free(file_array);
    free(read_buffer);
    free(write_buffer);
    return 0;
}