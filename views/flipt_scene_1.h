#pragma once

#include <gui/view.h>
#include "../helpers/flipt_custom_event.h"

typedef struct FlipBipScene1 FlipBipScene1;

typedef void (*FlipBipScene1Callback)(FlipBipCustomEvent event, void* context);

void flipt_scene_1_set_callback(
    FlipBipScene1* flipt_scene_1,
    FlipBipScene1Callback callback,
    void* context);

View* flipt_scene_1_get_view(FlipBipScene1* flipt_static);

FlipBipScene1* flipt_scene_1_alloc();

void flipt_scene_1_free(FlipBipScene1* flipt_static);
