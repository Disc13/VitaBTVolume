#include "volume.h"
#include "bar_policy.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    assert(bar_allowed(1,1,4,0x911));
    assert(!bar_allowed(0,1,4,0x911));
    assert(!bar_allowed(1,0,4,0x911));
    assert(!bar_allowed(1,1,4,-1));
    assert(!bar_allowed(1,1,4,0x101));
    assert(!bar_allowed(1,1,1,0x101));
    assert(!bar_allowed(1,1,2,0x911));
    for(unsigned i=0;i<=MAX_STEP;i++){
        assert(bar_step(i)==(i?i:1));
        assert(bar_step(i|MUTE)==0);
    }
    Keys k = {0};
    unsigned v = INITIAL;
    assert(update(&k, 1, 0, v) == v);
    assert(update(&k, 0, 20000, v) == v+1);
    assert(update(&k, 2, 30000, v) == v);
    assert(update(&k, 2, 90000, v) == v-1);
    assert(update(&k, 2, 400000, v) == v);
    assert(update(&k, 2, 450000, v) == v-1);
    assert(update(&k, 0, 460000, v) == v);
    assert(update(&k, 1, 500000, v) == v);
    assert(update(&k, 3, 520000, v) == (v|MUTE));
    assert(update(&k, 2, 540000, v|MUTE) == (v|MUTE));
    assert(update(&k, 0, 560000, v|MUTE) == (v|MUTE));
    assert(update(&k, 3, 580000, v|MUTE) == v);
    assert(update(&k, 0, 600000, v) == v);
    update(&k, 1, UINT32_MAX-50000, v);
    assert(update(&k, 1, 20000, v) == v+1);
    assert(update(&k, 1, 500000, MAX_STEP) == MAX_STEP);
    update(&k, 0, 600000, 0);
    update(&k, 2, 700000, 0);
    assert(update(&k, 0, 720000, 0) == MUTE);

    _Alignas(64) int16_t src[1024], dst[1024];
    assert(audio_block(src, 2048) && !audio_block(src, 240));
    assert(!audio_block(NULL, 2048) && !audio_block(src+1, 2048));
    for (int i=0;i<1024;i++) src[i] = (i&1) ? -10000 : 10000;
    scale_block(src,dst,target(v),target(v));
    assert(peak(dst)==2512 && dst[1]==-2512);
    printf("Default -12 dB: %u -> %u\n",peak(src),peak(dst));
    scale_block(src,dst,32768,0);
    for (int i=2;i<1024;i+=2) assert(dst[i]<=dst[i-2]);
    assert(dst[1022]==0 && dst[1023]==0);
    for (unsigned i=0;i<64;i++) {
        unsigned data[2]={pack_config(i),~pack_config(i)}, readback=0;
        assert(decode(data,&readback)==valid_level(i));
        if (!valid_level(i)) continue;
        assert(readback==i);
        data[1]^=1;
        assert(!decode(data,&readback));
        unsigned g=target(i);
        assert(g<=32768 && (!(i&MUTE) || g==0));
        for (int base=-32768;base<32768;base+=1024) {
            for(int n=0;n<1024;n++) src[n]=base+n;
            scale_block(src,dst,g,g);
            for(int n=0;n<1024;n++) {
                assert(src[n]<0 ? (dst[n]>=src[n] && dst[n]<=0) :
                                  (dst[n]<=src[n] && dst[n]>=0));
                if(i==MAX_STEP) assert(dst[n]==src[n]);
                if(i&MUTE) assert(dst[n]==0);
            }
        }
    }
    puts("PASS: keys, config, format, ramp, 62 states x 65536 PCM values");
}
