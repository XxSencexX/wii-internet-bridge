#include <gccore.h>
#include <network.h>
#include <ogc/lwp_watchdog.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *xfb[2];
static GXRModeObj *video_mode;

static void wait_for_exit(void) {
    printf("\nPress HOME to exit.\n");
    while (1) {
        VIDEO_WaitVSync();
        u32 pressed = PAD_ScanPads();
        if (pressed & PAD_BUTTON_START) return;
    }
}

static int network_test(void) {
    s32 result = net_init();
    if (result < 0) {
        printf("Network initialization failed: %ld\n", (long)result);
        return -1;
    }

    printf("Network initialized.\n");
    printf("IP address: %s\n", net_getip());
    printf("Gateway:    %s\n", net_getgw());
    printf("DNS:        %s\n", net_getdns());
    printf("\nThe Wii is online at the network layer.\n");
    printf("HTTP client features can be added on this foundation.\n");
    return 0;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    VIDEO_Init();
    PAD_Init();
    video_mode = VIDEO_GetPreferredMode(NULL);
    xfb[0] = MEM_K0_TO_K1(SYS_AllocateFramebuffer(video_mode));
    xfb[1] = MEM_K0_TO_K1(SYS_AllocateFramebuffer(video_mode));
    console_init(xfb[0], 20, 20, video_mode->fbWidth,
                 video_mode->xfbHeight, video_mode->fbWidth * VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(video_mode);
    VIDEO_SetNextFramebuffer(xfb[0]);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (video_mode->viTVMode & VI_NON_INTERLACE) VIDEO_WaitVSync();

    printf("Wii Internet Bridge 0.1.0\n");
    printf("=========================\n\n");
    printf("Initializing network...\n");
    network_test();
    wait_for_exit();
    return 0;
}

