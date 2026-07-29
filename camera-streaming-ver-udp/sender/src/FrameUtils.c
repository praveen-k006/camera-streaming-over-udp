#include "FrameUtils.h"

#include <stdlib.h>
#include <string.h>

Frame copyFrame(camera_buffer_t *buffer)
{
    Frame frame;

    frame.data = NULL;
    frame.size = 0;
    frame.frametype = CAMERA_FRAMETYPE_UNSPECIFIED;

    if (buffer == NULL || buffer->framebuf == NULL)
    {
        return frame;
    }

    frame.frametype = buffer->frametype;

    switch (buffer->frametype)
    {
        case CAMERA_FRAMETYPE_YCBYCR:
            frame.size =
                (size_t)buffer->framedesc.ycbycr.stride *
                (size_t)buffer->framedesc.ycbycr.height;
            break;

        case CAMERA_FRAMETYPE_CBYCRY:
            frame.size =
                (size_t)buffer->framedesc.cbycry.stride *
                (size_t)buffer->framedesc.cbycry.height;
            break;

        case CAMERA_FRAMETYPE_RGB8888:
            frame.size =
                (size_t)buffer->framedesc.rgb8888.stride *
                (size_t)buffer->framedesc.rgb8888.height;
            break;

        case CAMERA_FRAMETYPE_BGR8888:
            frame.size =
                (size_t)buffer->framedesc.bgr8888.stride *
                (size_t)buffer->framedesc.bgr8888.height;
            break;

        default:
            return frame;
    }

    frame.data = malloc(frame.size);

    if (frame.data == NULL)
    {
        frame.size = 0;
        return frame;
    }

    memcpy(frame.data, buffer->framebuf, frame.size);

    return frame;
}

void freeFrame(Frame *frame)
{
    if (frame == NULL)
        return;

    if (frame->data != NULL)
    {
        free(frame->data);
        frame->data = NULL;
    }

    frame->size = 0;
}
