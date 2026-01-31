#include "utils/logger.h"
#include "utils/screen.h"

#include <coreinit/thread.h>
#include <coreinit/time.h>
#include <whb/proc.h>

int main(int argc, char **argv)
{
   int last_tm_sec = -1;
   OSCalendarTime tm;

   WHBProcInit();
   initLogging();
   DEBUG_FUNCTION_LINE_INFO("Hello World!");

   initScreens();

   while (WHBProcIsRunning())
   {
      writeToScreens();

      OSTicksToCalendarTime(OSGetTime(), &tm);

      if (tm.tm_sec != last_tm_sec)
      {
         DEBUG_FUNCTION_LINE_INFO("%02d/%02d/%04d %02d:%02d:%02d I'm still here.",
                                  tm.tm_mday, tm.tm_mon, tm.tm_year,
                                  tm.tm_hour, tm.tm_min, tm.tm_sec);
         last_tm_sec = tm.tm_sec;
      }

      OSSleepTicks(OSMillisecondsToTicks(100));
   }

   DEBUG_FUNCTION_LINE_INFO("Exiting... good bye.");

   deinitScreens();

   DEBUG_FUNCTION_LINE_INFO("Shutting down");
   deinitLogging();
   WHBProcShutdown();
   return 0;
}