#include <assert.h>
#include "runtime/runtime.h"

static void test_parallel_waits(void) {
    SB3Block blocks[] = {
        {.block_id = "first", .kind = SB3_BLOCK_KIND_EVENT_BROADCASTANDWAIT,
         .broadcast_name = "a", .next = "after"},
        {.block_id = "second", .kind = SB3_BLOCK_KIND_EVENT_BROADCASTANDWAIT,
         .broadcast_name = "b"},
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "a", .next = "end"},
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "a", .next = "end"},
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "b", .next = "end"},
        {.block_id = "end", .kind = SB3_BLOCK_KIND_EVENT_BROADCAST, .broadcast_name = "unused"},
        {.block_id = "after", .kind = SB3_BLOCK_KIND_EVENT_BROADCAST, .broadcast_name = "a"},
    };
    SB3Target target = {.blocks = blocks, .block_count = sizeof(blocks) / sizeof(blocks[0])};
    SB3Project project = {.targets = &target, .target_count = 1};
    SB3Runtime runtime;
    assert(sb3_runtime_init(&runtime, &project));
    SB3Thread *threads = runtime.threads;
    runtime.thread_count = 2;
    for (size_t i = 0; i < 2; ++i) {
        threads[i] = (SB3Thread){.runtime = &runtime, .target = &target,
                                 .current_block = &blocks[i], .running = 1};
        sb3_thread_step(&threads[i]);
    }
    assert(runtime.thread_count == 5);
    assert(threads[0].current_block == &blocks[0]);
    assert(threads[1].running);

    sb3_thread_step(&threads[2]);
    sb3_thread_step(&threads[0]);
    assert(threads[0].current_block == &blocks[0]);
    sb3_thread_step(&threads[3]);
    sb3_thread_step(&threads[0]);
    assert(threads[0].current_block == &blocks[6]);
    assert(threads[4].running);

    // A plain broadcast continues immediately, even with two receivers.
    sb3_thread_step(&threads[0]);
    assert(!threads[0].running && runtime.thread_count == 7);
    sb3_thread_step(&threads[4]);
    sb3_thread_step(&threads[1]);
    assert(!threads[1].running && threads[5].running);
    sb3_runtime_free(&runtime);
}

static void test_nested_waits(void) {
    SB3Block blocks[] = {
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "start", .next = "outer"},
        {.block_id = "outer", .kind = SB3_BLOCK_KIND_EVENT_BROADCASTANDWAIT, .broadcast_name = "a"},
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "a", .next = "inner"},
        {.block_id = "inner", .kind = SB3_BLOCK_KIND_EVENT_BROADCASTANDWAIT, .broadcast_name = "b"},
        {.kind = SB3_BLOCK_KIND_EVENT_WHENBROADCASTRECEIVED, .broadcast_name = "b", .next = "end"},
        {.block_id = "end", .kind = SB3_BLOCK_KIND_EVENT_BROADCASTANDWAIT, .broadcast_name = "unused"},
    };
    SB3Target target = {.blocks = blocks, .block_count = sizeof(blocks) / sizeof(blocks[0])};
    SB3Project project = {.targets = &target, .target_count = 1};
    SB3Runtime runtime;
    assert(sb3_runtime_init(&runtime, &project));
    sb3_runtime_broadcast(&runtime, "start");
    assert(sb3_runtime_step(&runtime));
    assert(runtime.thread_count == 3);
    assert(runtime.threads[0].running && runtime.threads[1].running);
    assert(!runtime.threads[2].running); // No listeners for "unused".
    assert(sb3_runtime_step(&runtime));
    assert(runtime.threads[0].running && !runtime.threads[1].running);
    assert(!sb3_runtime_step(&runtime));
    assert(runtime.thread_count == 3);
    sb3_runtime_free(&runtime);
}

int main(void) {
    test_parallel_waits();
    test_nested_waits();
    return 0;
}
