#ifndef JAUDIO_DEBUG_H
#define JAUDIO_DEBUG_H

#include <dolphin/os.h>

#ifndef BUILD_MATCHING
#define JAUDIO_PRINT OSReport
#else
#define JAUDIO_PRINT 
#endif

#endif
