#include "volume.h"
#include <psp2kern/kernel/modulemgr.h>
#include <psp2kern/kernel/threadmgr.h>
#include <psp2kern/kernel/threadmgr/misc.h>
#include <psp2kern/io/fcntl.h>
#include <psp2kern/io/stat.h>
#include <psp2kern/ctrl.h>
#include <taihen.h>

#define DIR "ur0:data/VitaBTVolume"
#define CFG DIR "/config.bin"
#define getv(x) __atomic_load_n(&(x), __ATOMIC_ACQUIRE)
#define putv(x,v) __atomic_store_n(&(x),(v),__ATOMIC_RELEASE)

static tai_hook_ref_t ref;
static unsigned level = INITIAL, blocks, busy;
static unsigned previous;
static int16_t output[FRAMES * 2] __attribute__((aligned(64)));

/* SceAVConfig -> SceBtForDriver.ksceBtSendAudio. Only A2DP stereo PCM. */
static int send_audio(unsigned lo, unsigned hi, const void *buf, unsigned bytes) {
    tai_hook_ref_t link = 0;
    for (unsigned n = 0; n < 200000 && !link; ++n) link = getv(ref);
    if (!link) return (int)0x802f0d07;
    if (!audio_block(buf, bytes)) {
        return TAI_CONTINUE(int, link, lo, hi, buf, bytes);
    }
    /* Never race another sender for scratch storage or leak full volume. */
    if (__atomic_exchange_n(&busy, 1, __ATOMIC_ACQUIRE)) {
        return (int)0x802f0d07;
    }
    unsigned v = getv(level), goal = target(v);
    unsigned count = getv(blocks);
    scale_block(buf, output, previous, goal);
    previous = goal;
    int rc = TAI_CONTINUE(int, link, lo, hi, output, bytes);
    putv(blocks, count + 1);
    putv(busy, 0);
    return rc;
}

static int load_level(unsigned *value) {
    unsigned data[2];
    int fd = ksceIoOpen(CFG, SCE_O_RDONLY, 0);
    if (fd < 0) return 0;
    int n = ksceIoRead(fd, data, sizeof(data));
    ksceIoClose(fd);
    return n == sizeof(data) && decode(data, value);
}
static int save_level(unsigned v) {
    unsigned data[2] = {pack_config(v), ~pack_config(v)};
    int fd = ksceIoOpen(CFG, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd < 0) return fd;
    int n = ksceIoWrite(fd, data, sizeof(data));
    int rc = ksceIoClose(fd);
    return n == sizeof(data) ? rc : -1;
}

#include "native_bar.h"
static int worker(SceSize size, void *arg) {
    (void)size; (void)arg;
    ksceIoMkdir("ur0:data", 0777);
    ksceIoMkdir(DIR, 0777);
    unsigned v = INITIAL;
    int loaded = load_level(&v);
    putv(level, v);
    previous = target(v);
    int hook = -1;
    for (unsigned i = 0; i < 60 && hook < 0; ++i) {
        hook = taiHookFunctionImportForKernel(KERNEL_PID, &ref, "SceAVConfig",
                                             0xD48CA62D, 0x47F19727, send_audio);
        if (hook < 0) ksceKernelDelayThread(500000);
    }
    if (hook < 0) return 0;
    bar_install();
    Keys keys = {0};
    unsigned seen = 0, live = 0, quiet = 0, since = 0, dirty = !loaded;
    for (;;) {
        ksceKernelDelayThread(live ? 20000 : 80000);
        unsigned now = ksceKernelGetSystemTimeLow(), count = getv(blocks);
        if (count != seen) {
            seen = count;
            quiet = now;
            live = 1;
        } else if (live && now - quiet > 250000) {
            live = 0;
            keys = (Keys){0};
        }
        bar_poll(now,live);
        if (live) {
            SceCtrlData pad;
            int rc = ksceCtrlPeekBufferPositive(0, &pad, 1);
            unsigned key = 0;
            if (rc > 0) {
                if (pad.buttons & SCE_CTRL_VOLUP) key |= 1;
                if (pad.buttons & SCE_CTRL_VOLDOWN) key |= 2;
                unsigned next = update(&keys, key, now, v);
                if (next != v) {
                    v = next;
                    putv(level, v);
                    dirty = 1;
                    since = now;
                }
            }
        }
        if (dirty && now - since >= 1200000) {
            save_level(v);
            dirty = 0;
        }
    }
}

int _start() __attribute__((weak, alias("module_start")));
int module_start(SceSize argc, const void *argv) {
    (void)argc; (void)argv;
    SceUID tid = ksceKernelCreateThread("VitaBTVolume", worker, 0x10000100, 0x4000, 0, 0, NULL);
    if (tid < 0) return SCE_KERNEL_START_FAILED;
    if (ksceKernelStartThread(tid, 0, NULL) < 0) {
        ksceKernelDeleteThread(tid);
        return SCE_KERNEL_START_FAILED;
    }
    return SCE_KERNEL_START_SUCCESS;
}
/* Boot plugin: never unload code underneath a live sender or worker. */
int module_stop(SceSize argc, const void *argv) {
    (void)argc; (void)argv;
    return SCE_KERNEL_STOP_FAIL;
}
