#include "../flipt.h"
#include <gui/elements.h>
#include <input/input.h>
#include <stdint.h>
#include <stdio.h>

// From lib/crypto
#include <rand.h>

static uint32_t flipt_usb_signer_generate_pair_code(void) {
    uint8_t random_bytes[4] = {0};
    random_buffer(random_bytes, sizeof(random_bytes));

    uint32_t value = ((uint32_t)random_bytes[0] << 24) |
                     ((uint32_t)random_bytes[1] << 16) |
                     ((uint32_t)random_bytes[2] << 8) |
                     ((uint32_t)random_bytes[3]);

    return value % 1000000;
}

static void flipt_usb_signer_draw(Canvas* canvas, FlipTUsbSignerModel* model) {
    canvas_clear(canvas);
    canvas_set_color(canvas, ColorBlack);

    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 2, 10, "FlipT USB Signer");

    canvas_set_font(canvas, FontSecondary);

    if(model->state == FlipTUsbStateWaiting) {
        canvas_draw_str(canvas, 2, 24, "Encrypted USB only");
        canvas_draw_str(canvas, 2, 36, "Waiting for PC client");
        canvas_draw_str(canvas, 2, 48, "OK: demo pair code");
        elements_button_left(canvas, "Exit");
        elements_button_center(canvas, "Pair");
    } else if(model->state == FlipTUsbStatePairCode) {
        char code[16];
        snprintf(
            code,
            sizeof(code),
            "%03lu-%03lu",
            (unsigned long)(model->pair_code / 1000),
            (unsigned long)(model->pair_code % 1000));

        canvas_draw_str(canvas, 2, 24, "Compare with PC:");
        canvas_set_font(canvas, FontPrimary);
        canvas_draw_str(canvas, 28, 42, code);
        canvas_set_font(canvas, FontSecondary);
        canvas_draw_str(canvas, 2, 54, "Hold OK to approve");
        elements_button_left(canvas, "Reject");
    } else if(model->state == FlipTUsbStatePaired) {
        canvas_draw_str(canvas, 2, 24, "Pairing approved");
        canvas_draw_str(canvas, 2, 36, "Secure session ready");
        canvas_draw_str(canvas, 2, 48, "Next: GET_INFO");
        elements_button_left(canvas, "Exit");
    }
}

static bool flipt_usb_signer_input(InputEvent* event, void* context) {
    FlipBip* app = context;

    if(event->key == InputKeyBack && event->type == InputTypeShort) {
        bool exit_scene = false;

        with_view_model(
            app->usb_signer_view,
            FlipTUsbSignerModel * model,
            {
                if(model->state == FlipTUsbStatePairCode) {
                    model->state = FlipTUsbStateWaiting;
                    model->pair_code = 0;
                } else {
                    exit_scene = true;
                }
            },
            true);

        if(exit_scene) {
            scene_manager_previous_scene(app->scene_manager);
        }

        return true;
    }

    if(event->key == InputKeyOk && event->type == InputTypeShort) {
        with_view_model(
            app->usb_signer_view,
            FlipTUsbSignerModel * model,
            {
                if(model->state == FlipTUsbStateWaiting || model->state == FlipTUsbStatePaired) {
                    model->pair_code = flipt_usb_signer_generate_pair_code();
                    model->state = FlipTUsbStatePairCode;
                }
            },
            true);

        return true;
    }

    if(event->key == InputKeyOk && event->type == InputTypeLong) {
        with_view_model(
            app->usb_signer_view,
            FlipTUsbSignerModel * model,
            {
                if(model->state == FlipTUsbStatePairCode) {
                    model->state = FlipTUsbStatePaired;
                }
            },
            true);

        return true;
    }

    return false;
}

void flipt_scene_usb_signer_on_enter(void* context) {
    FlipBip* app = context;

    view_set_draw_callback(app->usb_signer_view, (ViewDrawCallback)flipt_usb_signer_draw);
    view_set_input_callback(app->usb_signer_view, flipt_usb_signer_input);
    view_set_context(app->usb_signer_view, app);

    with_view_model(
        app->usb_signer_view,
        FlipTUsbSignerModel * model,
        {
            model->state = FlipTUsbStateWaiting;
            model->pair_code = 0;
        },
        true);

    view_dispatcher_switch_to_view(app->view_dispatcher, FlipBipViewUsbSigner);
}

bool flipt_scene_usb_signer_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void flipt_scene_usb_signer_on_exit(void* context) {
    FlipBip* app = context;

    with_view_model(
        app->usb_signer_view,
        FlipTUsbSignerModel * model,
        {
            model->state = FlipTUsbStateWaiting;
            model->pair_code = 0;
        },
        true);
}
