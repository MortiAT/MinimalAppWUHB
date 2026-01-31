

#include "screen.h"
#include "logger.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <malloc.h>

/* Buffers and sizes are file-scope so other functions can reference them */
static void *tvBuffer = NULL;
static void *drcBuffer = NULL;
static size_t tvBufferSize = 0;
static size_t drcBufferSize = 0;
static BOOL sConsoleHasForeground = TRUE;

static uint32_t ProcCallbackAcquired(void *context) {
    DEBUG_FUNCTION_LINE_INFO("Entered ProcCallbackAcquired");
    /*  OSScreen needs buffers for each display - get the size of those now.
     "DRC" is Nintendo's acronym for the Gamepad. */
    size_t tvBufferSize = OSScreenGetBufferSizeEx(SCREEN_TV);
    size_t drcBufferSize = OSScreenGetBufferSizeEx(SCREEN_DRC);
    DEBUG_FUNCTION_LINE_INFO("Will allocate 0x%X bytes for the TV, "
                             "and 0x%X bytes for the DRC.",
                             tvBufferSize, drcBufferSize);

    /*  Try to allocate an area for the buffers. According to OSScreenSetBufferEx's
        documentation, these need to be 0x100 aligned. */
    void *tvBuffer = memalign(0x100, tvBufferSize);
    void *drcBuffer = memalign(0x100, drcBufferSize);

    /*  Make sure the allocation actually succeeded! */
    if (!tvBuffer || !drcBuffer)
    {
        DEBUG_FUNCTION_LINE_INFO("Buffer allocation failed!");
    }

    /*  Buffers are all good, set them */
    OSScreenSetBufferEx(SCREEN_TV, tvBuffer);
    OSScreenSetBufferEx(SCREEN_DRC, drcBuffer);
    return 0;
}

static uint32_t ProcCallbackReleased(void *context) {
    DEBUG_FUNCTION_LINE_INFO("Entered ProcCallbackReleased");
    if (tvBuffer) free(tvBuffer);
    if (drcBuffer) free(drcBuffer);
    DEBUG_FUNCTION_LINE_INFO("Freed buffers");
    sConsoleHasForeground = FALSE;
    return 0;
}

void initScreens() {
    DEBUG_FUNCTION_LINE_INFO("Entered initScreens");
    /*  Init OSScreen. This is the really simple graphics API we'll be using to
     draw some text! */
    OSScreenInit();

    /*  Finally, enable OSScreen for each display! */
    ProcCallbackAcquired(NULL);
    OSScreenEnableEx(SCREEN_TV, true);
    OSScreenEnableEx(SCREEN_DRC, true);

    ProcUIRegisterCallback(PROCUI_CALLBACK_ACQUIRE, ProcCallbackAcquired, NULL, 100);
    ProcUIRegisterCallback(PROCUI_CALLBACK_RELEASE, ProcCallbackReleased, NULL, 100);
    DEBUG_FUNCTION_LINE_INFO("Finished initScreens");
}

void deinitScreens() {
    DEBUG_FUNCTION_LINE_INFO("Entered deinitScreens");
    if (sConsoleHasForeground) {
        OSScreenShutdown();
        DEBUG_FUNCTION_LINE_INFO("Done wiht OSScreenShutdown");
        ProcCallbackReleased(NULL);
        DEBUG_FUNCTION_LINE_INFO("Done wiht ProcCallbackReleased");
    }
    DEBUG_FUNCTION_LINE_INFO("Finished deinitScreens");
}

void writeToScreens() {
    /*  Clear each buffer - the 0x... is an RGBX colour */
    OSScreenClearBufferEx(SCREEN_TV, 0x00000000);
    OSScreenClearBufferEx(SCREEN_DRC, 0x00000000);

    /*  Print some text. Coordinates are (columns, rows). */
    OSScreenPutFontEx(SCREEN_TV, 0, 0, "Hello world! This is the TV.");
    OSScreenPutFontEx(SCREEN_TV, 0, 1, "Neat, right?");

    OSScreenPutFontEx(SCREEN_DRC, 0, 0, "Hello world! This is the DRC.");
    OSScreenPutFontEx(SCREEN_DRC, 0, 1, "Neat, right?");

    /*  Flush all caches - read the tutorial, please! */
    DCFlushRange(tvBuffer, tvBufferSize);
    DCFlushRange(drcBuffer, drcBufferSize);

    /*  Flip buffers - the text is now on screen! Flipping is kinda like
       committing your graphics changes. */
    OSScreenFlipBuffersEx(SCREEN_TV);
    OSScreenFlipBuffersEx(SCREEN_DRC);
}