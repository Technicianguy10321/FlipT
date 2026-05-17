#include "../flipt.h"
#include <gui/elements.h>
#include <furi_hal_random.h>

typedef enum {
    FlipTUsbStateWaiting,
    FlipTUsbStatePairCode,
    FlipTUsbStatePaired,
} FlipTUsbState;

static FlipTUsbState flipt_usb_state = FlipTUsbStateWaiting;
static uint32_t flipt_pair_code = 0;

static void flipt_usb_signer_render(FlipBip* app) {
    char text[256];

    widget_reset(app->usb_signer_widget);

    if(flipt_usb_state == FlipTUsbStateWaiting) {
        snprintf(
            text,
            sizeof(text),
            "FlipT USB Signer\n"
            "\n"
            "Encrypted USB only\n"
            "Waiting for PC client\n"
            "\n"
            "OK: demo pairing\n"
            "Back: exit");

        widget_add_text_box_element(
            app->usb_signer_widget,
            0,
            0,
            128,
            64,
            AlignLeft,
            AlignTop,
            text,
            false);
    } else if(flipt_usb_state == FlipTUsbStatePairCode) {
        snprintf(
            text,
            sizeof(text),
            "Pairing Code\n"
            "\n"
            "%03lu-%03lu\n"
            "\n"
            "Compare with PC\n"
            "Hold OK to approve\n"
            "Back to reject",
            (unsigned long)(flipt_pair_code / 1000),
            (unsigned long)(flipt_pair_code % 1000));

        widget_add_text_box_element(
            app->usb_signer_widget,
            0,
            0,
            128,
            64,
            AlignLeft,
            AlignTop,
            text,
            false);
    } else if(flipt_usb_state == FlipTUsbStatePaired) {
        snprintf(
            text,
            sizeof(text),
            "FlipT Paired\n"
            "\n"
            "Secure session ready\n"
            "\n"
            "Next:\n"
            "encrypted GET_INFO\n"
            "\n"
            "Back: exit");

        widget_add_text_box_element(
            app->usb_signer_widget,
            0,
            0,
            128,
            64,
            AlignLeft,
            AlignTop,
            text,
            false);
    }
}

void flipt_scene_usb_signer_on_enter(void* context) {
    FlipBip* app = context;
    flipt_usb_state = FlipTUsbStateWaiting;
    flipt_pair_code = 0;

    flipt_usb_signer_render(app);
    view_dispatcher_switch_to_view(app->view_dispatcher, FlipBipViewUsbSigner);
}

bool flipt_scene_usb_signer_on_event(void* context, SceneManagerEvent event) {
    FlipBip* app = context;

    if(event.type == SceneManagerEventTypeBack) {
        scene_manager_previous_scene(app->scene_manager);
        return true;
    }

    if(event.type == SceneManagerEventTypeTick) {
        return true;
    }

    return false;
}

void flipt_scene_usb_signer_on_exit(void* context) {
    FlipBip* app = context;
    widget_reset(app->usb_signer_widget);
}
