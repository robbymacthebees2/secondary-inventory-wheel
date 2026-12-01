ModResult build_panel(ModContext*, UiElementHandle panel, void*, ModError*) {
    static const char* kWheelDirectionOptions[] = {"Left", "Down"};
    static const char* kHoverPlaneRaiseButtonOptions[] = {
        "A", "B", "L1", "R", "Z", "L3", "R3", "L2"};
    static const char* kManualJumpButtonOptions[] = {"R", "L1 (LB)", "R3", "L3"};
    static const char* kHoverPlaneLowerBindingOptions[] = {"L1", "L2", "L3", "R1", "R2", "R3"};
    initialize_sit_music_options();
    UiControlDesc control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_DROPDOWN;
    control.label = "D-pad direction that opens the legacy item wheel";
    control.help_rml =
        "This applies only while the Twilit Essentials item-page integration is disabled or "
        "unavailable. The other Left/Down direction opens the map.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_wheelOpenDirection;
    control.options = kWheelDirectionOptions;
    control.option_count = 2;
    ModResult result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Enable legacy D-pad item wheel binding";
    control.help_rml =
        "When disabled, Left and Down use the game's normal map and item-wheel behavior "
        "instead of opening the legacy secondary item wheel. Other mod features remain available.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_secondaryWheelBindingEnabled;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Use Twilit Essentials Modded item page";
    control.help_rml =
        "Register all 14 mod items through Twilit Essentials' local Items service (API v1.2); "
        "this does not connect to the internet. The Modded page appears after an item registers. "
        "Assign items there; existing legacy-wheel assignments are not transferred. If the "
        "service is unavailable or registration fails, the legacy wheel remains active. The mod "
        "retries if its optional service import resolves after startup. Changing this setting "
        "switches between the Modded page and legacy wheel immediately. Twilit Essentials "
        "assignments stay on their X/Y/Z buttons when the integrated native and legacy sets "
        "switch because the Items API has no alternate-set assignment controls.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_useTwilitEssentialsItems;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Enable R+Z extra item sets";
    control.help_rml =
        "Swap the four vanilla item and mix-item slots alongside the legacy secondary-wheel "
        "assignments. Twilit Essentials Modded-page assignments stay on their current buttons "
        "because the Items API does not expose alternate assignment sets. Disable the separate "
        "Extra Item Sets mod when using this integrated version.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_extraItemSetsEnabled;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_DROPDOWN;
    control.label = "Raise Hover Boots plane button";
    control.help_rml =
        "While Hover Boots are active, press this button while standing on solid ground or the "
        "hover plane to jump; the plane automatically rises to Link's jump peak. While Shield "
        "Surfing on the Hover Boots plane, the same button starts a board jump and raises the plane "
        "to its peak. Menus and dialogue block this action. L1 uses the gamepad's L1 input; L2 uses "
        "the game's vanilla L trigger. Outside these conditions, the button keeps its normal action.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_hoverPlaneRaiseBinding;
    control.options = kHoverPlaneRaiseButtonOptions;
    control.option_count =
        sizeof(kHoverPlaneRaiseButtonOptions) / sizeof(kHoverPlaneRaiseButtonOptions[0]);
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Manual Jump";
    control.help_rml =
        "Jump with the selected button while grounded, including on the Hover Boots plane. "
        "Holding the jump button and pressing B performs a sword jump attack when available.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_manualJumpEnabled;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_DROPDOWN;
    control.label = "Jump Button";
    control.help_rml =
        "Button for Manual Jump. R uses the game's R binding; L1 (LB), R3, and L3 use the "
        "left bumper and stick clicks.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_manualJumpButton;
    control.options = kManualJumpButtonOptions;
    control.option_count =
        sizeof(kManualJumpButtonOptions) / sizeof(kManualJumpButtonOptions[0]);
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Disable Auto Jump";
    control.help_rml =
        "Stops human and wolf Link from automatically jumping when running off a ledge. "
        "Manual Jump must be enabled. Falling and ledge grabbing still work; scripted jumps "
        "and the Sacred Grove wolf puzzle are preserved.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_disableVanillaAutoJump;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_NUMBER;
    control.label = "Jump Height";
    control.help_rml =
        "Height of a manual jump. 100% is the original height; maximum 500%.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_manualJumpHeightPercent;
    control.min = 100;
    control.max = 500;
    control.step = 10;
    control.suffix = "%";
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_DROPDOWN;
    control.label = "Music while sitting";
    control.help_rml =
        "Play the selected song while Link is seated. The area soundtrack resumes when Link "
        "stands or the Sit action ends.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_sitMusicTrack;
    control.options = g_sitMusicOptionLabels.data();
    control.option_count = g_sitMusicOptionLabels.size();
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Heal while sitting";
    control.help_rml =
        "When enabled, Link restores one quarter of a heart after sitting for four seconds, "
        "then once per second while seated. Healing uses the game's spring-healing sound and "
        "stops at the current maximum health.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_sitHealingEnabled;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Walk on lava indefinitely";
    control.help_rml =
        "When the Goron Tunic is equipped, stay at the lava surface without sinking or "
        "triggering the five-second lava return.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_infiniteLavaWalk;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Twilight Ward (Magic Armor)";
    control.help_rml =
        "When Magic Armor is worn, combat hits still deal damage but do not interrupt Link, "
        "stun him, or knock him back. When rupees are exhausted, normal hit and death handling "
        "takes priority. Environmental damage and void, quicksand, and lava-return handling "
        "remain under the game's normal behavior.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_twilightWard;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Hawk Grass one-hit attacks";
    control.help_rml =
        "The Hawk called by the secondary Hawk Grass deals one-hit damage with its attacks.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_hawkOneShotDamage;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Hover Boots water walking (replaces airwalking)";
    control.help_rml =
        "When enabled, Hover Boots walk on water and no longer airwalk. Disabled by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_hoverBootsWaterWalking;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_DROPDOWN;
    control.label = "Lower Hover Boots plane button";
    control.help_rml =
        "While airwalking with Hover Boots, including while Shield Surfing, press this button "
        "to lower the hover plane by Link's vanilla standing-jump height. L1 uses the gamepad's "
        "L1 bumper input; L2 uses the game's vanilla L trigger. R3 is selected by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_hoverPlaneLowerBinding;
    control.options = kHoverPlaneLowerBindingOptions;
    control.option_count =
        sizeof(kHoverPlaneLowerBindingOptions) / sizeof(kHoverPlaneLowerBindingOptions[0]);
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Shield Surf R-button speed boost";
    control.help_rml =
        "While Shield Surfing, hold R to gradually accelerate to the vanilla Ice Leaf "
        "maximum of 70 game units per frame and maintain that speed.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_shieldSurfRBoost;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Disable Spinner surface bouncing";
    control.help_rml =
        "When enabled, the Spinner slides along walls and steep surfaces instead of reflecting "
        "its direction. Disabled by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_disableSpinnerSurfaceBounce;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Spinner attack hitbox always active";
    control.help_rml =
        "Keep the Spinner's powered-up attack hitbox active while riding, without performing "
        "the attack. Disabled by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_spinnerAttackAlwaysActive;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Rupee Magnet";
    control.help_rml = "Collect nearby rupees automatically. The radius is configurable below.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_rupeeMagnetEnabled;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Rupee Magnet collects clawshot minigame orbs";
    control.help_rml =
        "When Rupee Magnet is enabled, automatically collect nearby clawshot minigame orbs "
        "within the configured radius during an active minigame. Disabled by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_rupeeMagnetClawshotOrbs;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_NUMBER;
    control.label = "Rupee Magnet radius";
    control.help_rml =
        "100% is 300 game units, matching the game's existing rupee-return distance. "
        "The configurable range is 50% (150 units) to 300% (900 units).";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_rupeeMagnetRadiusPercent;
    control.min = kRupeeMagnetMinRadiusPercent;
    control.max = kRupeeMagnetMaxRadiusPercent;
    control.step = 25;
    control.suffix = "%";
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_TOGGLE;
    control.label = "Double Ball and Chain swing speed";
    control.help_rml =
        "Double the animation speed while Link swings the Ball and Chain. Disabled by default.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_doubleBallAndChainSwingSpeed;
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_NUMBER;
    control.label = "Nayru's Love cooldown";
    control.help_rml =
        "Set the cooldown after Nayru's Love ends. The default is 5 seconds; range is 1–60 seconds.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_nayruLoveCooldownSeconds;
    control.min = 1;
    control.max = 60;
    control.step = 1;
    control.suffix = " s";
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_NUMBER;
    control.label = "Dark Link outgoing damage";
    control.help_rml =
        "Set Dark Link Form's outgoing sword damage from 100% (normal damage) "
        "to 1000% (10x damage).";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_darkLinkOutgoingDamagePercent;
    control.min = kOutgoingDamageMinPercent;
    control.max = kOutgoingDamageMaxPercent;
    control.step = 25;
    control.suffix = "%";
    result = svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
    if (result != MOD_OK) {
        return result;
    }

    control = UI_CONTROL_DESC_INIT;
    control.kind = UI_CONTROL_NUMBER;
    control.label = "Giant's Mask outgoing damage";
    control.help_rml =
        "Set Giant's Mask's outgoing sword damage from 100% (normal damage) "
        "to 1000% (10x damage). When Dark Link Form and Giant's Mask are both "
        "active, their damage modifiers multiply.";
    control.binding = UI_BINDING_CONFIG_VAR;
    control.config_var = g_giantMaskOutgoingDamagePercent;
    control.min = kOutgoingDamageMinPercent;
    control.max = kOutgoingDamageMaxPercent;
    control.step = 25;
    control.suffix = "%";
    return svc_ui->pane_add_control(mod_ctx, panel, &control, nullptr);
}

ModResult build_robin_settings_tab(
    ModContext* ctx, UiWindowHandle, UiElementHandle left_pane, UiElementHandle, void* user_data,
    ModError* error) {
    return build_panel(ctx, left_pane, user_data, error);
}

void on_robin_settings_window_closed(ModContext*, UiWindowHandle, void*) {
    g_robinSettingsWindow = 0;
}

void open_robin_settings_window(ModContext* ctx, void*) {
    if (g_robinSettingsWindow != 0) {
        return;
    }

    UiTabDesc tabs[] = {UI_TAB_DESC_INIT};
    tabs[0].title = "Settings";
    tabs[0].build = build_robin_settings_tab;
    UiWindowDesc desc = UI_WINDOW_DESC_INIT;
    desc.tabs = tabs;
    desc.tab_count = 1;
    desc.on_closed = on_robin_settings_window_closed;
    const ModResult result = svc_ui->window_push(ctx, &desc, &g_robinSettingsWindow);
    if (result != MOD_OK) {
        svc_log->error(ctx, "failed to open Robin's W&T settings");
    }
}
