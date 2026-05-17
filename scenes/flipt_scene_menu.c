#include "../flipt.h"
#include "../helpers/flipt_file.h"

// #define FLIPT_SUBMENU_TEXT "** FlipT wallet " FLIPT_VERSION " **"

void flipt_scene_menu_submenu_callback(void* context, uint32_t index) {
    furi_assert(context);
    FlipBip* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void flipt_scene_menu_on_enter(void* context) {
    FlipBip* app = context;

    // // FlipT header with version
    // submenu_add_item(
    //     app->submenu,
    //     FLIPT_SUBMENU_TEXT,
    //     SubmenuIndexNOP,
    //     flipt_scene_menu_submenu_callback,
    //     app);

    if(flipt_has_file(FlipBipFileKey, NULL, false) &&
       flipt_has_file(FlipBipFileDat, NULL, false)) {
        for(uint32_t coin_type = 0; coin_type < NUM_COINS; coin_type++) {
            char wallet_menu_item[17] = "View      wallet";
            strncpy(
                wallet_menu_item + 5,
                COIN_TEXT_ARRAY[coin_type][COIN_TEXT_LABEL],
                strlen(COIN_TEXT_ARRAY[coin_type][COIN_TEXT_LABEL]));
            submenu_add_item(
                app->submenu,
                wallet_menu_item,
                coin_type,
                flipt_scene_menu_submenu_callback,
                app);
        }

        submenu_add_item(
            app->submenu,
            "Regenerate wallet",
            SubmenuIndexScene1Renew,
            flipt_scene_menu_submenu_callback,
            app);
    } else {
        submenu_add_item(
            app->submenu,
            "Generate new wallet",
            SubmenuIndexScene1New,
            flipt_scene_menu_submenu_callback,
            app);
    }
    submenu_add_item(
        app->submenu,
        app->mnemonic_menu_text,
        SubmenuIndexScene1Import,
        flipt_scene_menu_submenu_callback,
        app);

    submenu_add_item(
        app->submenu, "Settings", SubmenuIndexSettings, flipt_scene_menu_submenu_callback, app);

        submenu_add_item(
        app->submenu,
        "USB Signer Mode",
        SubmenuIndexUsbSigner,
        flipt_scene_menu_submenu_callback,
        app);

submenu_set_selected_item(
        app->submenu, scene_manager_get_scene_state(app->scene_manager, FlipBipSceneMenu));

    view_dispatcher_switch_to_view(app->view_dispatcher, FlipBipViewIdMenu);
}

bool flipt_scene_menu_on_event(void* context, SceneManagerEvent event) {
    FlipBip* app = context;
    //UNUSED(app);
    if(event.type == SceneManagerEventTypeBack) {
        //exit app
        scene_manager_stop(app->scene_manager);
        view_dispatcher_stop(app->view_dispatcher);
        return true;
    } else if(event.type == SceneManagerEventTypeCustom) {
        if(event.event < SubmenuIndexScene1New) {
            app->overwrite_saved_seed = 0;
            app->import_from_mnemonic = 0;
            app->coin_type = event.event; // CoinType
            scene_manager_set_scene_state(
                app->scene_manager, FlipBipSceneMenu, event.event); // CoinType
            scene_manager_next_scene(app->scene_manager, FlipBipSceneScene_1);
            return true;
        } else if(event.event == SubmenuIndexScene1New) {
            app->overwrite_saved_seed = 1;
            app->import_from_mnemonic = 0;
            app->wallet_create(app);
            return true;
        } else if(event.event == SubmenuIndexScene1Renew) {
            app->overwrite_saved_seed = 1;
            app->import_from_mnemonic = 0;
            view_dispatcher_switch_to_view(app->view_dispatcher, FlipBipViewRenewConfirm);
            return true;
        } else if(event.event == SubmenuIndexScene1Import) {
            app->import_from_mnemonic = 1;
            scene_manager_set_scene_state(
                app->scene_manager, FlipBipSceneMenu, SubmenuIndexScene1Import);
            scene_manager_next_scene(app->scene_manager, FlipBipSceneScene_1);
            return true;
        } else if(event.event == SubmenuIndexSettings) {
            scene_manager_set_scene_state(
                app->scene_manager, FlipBipSceneMenu, SubmenuIndexSettings);
            scene_manager_next_scene(app->scene_manager, FlipBipSceneSettings);
            return true;
        } else if(event.event == SubmenuIndexUsbSigner) {
            scene_manager_set_scene_state(
                app->scene_manager, FlipBipSceneMenu, SubmenuIndexUsbSigner);
            scene_manager_next_scene(app->scene_manager, FlipBipSceneUsbSigner);
            return true;
        } else if(event.event == SubmenuIndexNOP) {
            return true;
        }
    }
    return false;
}

void flipt_scene_menu_on_exit(void* context) {
    FlipBip* app = context;
    submenu_reset(app->submenu);
}
