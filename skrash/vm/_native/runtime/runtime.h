#ifndef SKRASH_RUNTIME_H
#define SKRASH_RUNTIME_H
#define SB3_MAX_THREADS 1024
#define SB3_MAX_CLONES 1024

#include <stddef.h>

#include "../project/sb3.h"
#include "thread.h"

typedef struct SB3Runtime {
    SB3Project *project;
    SB3Thread *threads;
    size_t thread_count;
    size_t step_thread_count; // Nombre de threads au debut du step

    int keys[512];
    int mouse_down;
    int mouse_x;
    int mouse_y;
    double timer_start;
    int greater_than_state[64]; // Pour stocker l'etat precedent par bloc
    SB3Target *clones;
    size_t clone_count;
    
} SB3Runtime;

int sb3_runtime_init(SB3Runtime *runtime, SB3Project *project);
void sb3_runtime_free(SB3Runtime *runtime);

int sb3_runtime_start(SB3Runtime *runtime);
int sb3_runtime_step(SB3Runtime *runtime);

void sb3_runtime_set_key(SB3Runtime *runtime, int scancode, int is_down);
void sb3_runtime_set_mouse(SB3Runtime *runtime, int x, int y, int down);
int sb3_runtime_is_key_pressed(SB3Runtime *runtime, const char *key_name);
void sb3_runtime_trigger_key_hats(SB3Runtime *runtime, int scancode);
void sb3_runtime_broadcast(SB3Runtime *runtime, const char *message);
void sb3_runtime_broadcast_and_wait(SB3Runtime *runtime, SB3Thread *calling_thread, const char *message);
void sb3_runtime_trigger_clicks(SB3Runtime *runtime, int x, int y, SB3Target *clicked_target);

void sb3_runtime_create_clone(SB3Runtime *runtime, SB3Target *original);

#endif /* SKRASH_RUNTIME_H */