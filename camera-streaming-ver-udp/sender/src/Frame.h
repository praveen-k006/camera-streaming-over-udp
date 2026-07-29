#ifndef FRAME_H
#define FRAME_H

#include <stdint.h>
#include <stdlib.h>
#include <camera/camera_api.h>

typedef struct
{
    uint8_t *data;

    size_t size;

    camera_frametype_t frametype;

} Frame;

#endif
