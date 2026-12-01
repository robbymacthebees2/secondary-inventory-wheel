# Robin's Wheel and Tweaks 3.7.0

A Dusklight mod for *The Legend of Zelda: Twilight Princess* with a secondary item wheel, optional movement and combat features, and integration with Twilit Essentials' Modded item page.

## Twilit Essentials item page

This mod registers 14 items through the Twilit Essentials Items service (service major 1, minor 2): Hawk Grass, Hover Boots, Dark Link Form, Ice Arrow, Lens of Truth, Stone Mask, Din's Fire, Nayru's Love, Giant's Mask, Bunny Hood, Ocarina, Shield Surf, Sit, and Goron Tunic. Assign items to X, Y, or Z from the Modded page in the vanilla item wheel or Advanced UI.

This requires a Twilit Essentials release that exports `com.dusklight.twilit_essentials.items` with the compatible v1.2 API. Twilit Essentials 3.1.3 does not include that service, so the Modded page will not appear until the provider update is installed and Dusklight is restarted. The legacy secondary wheel remains available as a fallback when enabled in the mod settings. Existing legacy-wheel assignments are not transferred to the Modded page.

When the Twilit Essentials Quick Access service v1.2 is available, all 14 mod items are also registered on its shared Mods page. Quick Access supports 16 registered items total across mods; if it rejects a registration, this mod removes its partial set while leaving the Modded page and legacy wheel available.

The game's Letter menu contains one **Ocarina Song Guide** with all 12 song inputs in this order. Inputs use `L`, `R`, `U`, and `D` for Left, Right, Up, and Down, and `A` for the A note:

1. Song of Healing: Left, Right, Down, Left, Right, Down
2. Minuet of Forest: A, Up, Left, Right, Left, Right
3. Epona's Song: Up, Left, Right, Up, Left, Right
4. Saria's Song: Down, Right, Left, Down, Right, Left
5. Song of Soaring: Down, Left, Up, Down, Left, Up
6. Elegy of Emptiness: Right, Left, Right, Down, Right, Up, Left
7. Goron Lullaby: A, Right, Left, A, Right, Left, Right, A
8. Sonata of Awakening: Up, Left, Up, Left, A, Right, A
9. Song of Storms: Down, Right, Up, Down, Right, Up
10. Oath to Order: Right, Down, A, Down, Right, Up
11. Zelda's Lullaby: Left, Up, Right, Left, Up, Right
12. New Wave Bossa Nova: Left, Up, Left, Right, Down, Left, Right

## Legacy secondary wheel

- 24 secondary item slots, plus dedicated entries for Shield Surf, Sit, Goron Tunic, and Ocarina.
- Open the wheel with a configurable D-pad direction (Left or Down) and assign items to X or Y without overwriting vanilla assignments.
- If the Twilit Essentials Items service is missing, registration fails, or the integration is disabled, use the legacy wheel when its binding is enabled.

## Items and gameplay features

- Ocarina: use the item to enter a stationary, damage-protected instrument mode with the game's horse-call model and animations. The confirmed notes are D4 (A), F4 (Down), A4 (Right), B4 (Left), and D5 (Up); holding a note sustains its tone without repeating it. Song of Storms (Down, Right, Up, Down, Right, Up) toggles heavy thunder weather on outdoors and restores the weather that was active before the first play on the next play; Zelda's Lullaby (Left, Up, Right, Left, Up, Right) warps Link to R_SP301; Minuet of Forest (A, Up, Left, Right, Left, Right) refills lantern oil; New Wave Bossa Nova (Left, Up, Left, Right, Down, Left, Right) warps Link to R_SP300, where the mod lets Link walk on water; Elegy of Emptiness (Right, Left, Right, Down, Right, Up, Left) toggles a Dominion Rod-compatible Owl Statue. Playing Left, Right, Down, Left, Right, Down plays the bow-and-arrow combo sound; Song of Healing restores Link to maximum health after the one-second cue delay, then exits Ocarina mode. Press B to exit. Other game music sequences and streamed music are paused while Ocarina mode is active and resumed afterward. Note inputs are captured before other mod/menu bindings, including Twilit Essentials Quick Access; Start remains available to open the pause menu. Notes use an original JASTrack triangle-wave tone.
- Ocarina mode can be started while airborne, including from the Twilit Essentials X/Y/Z item slots and Quick Access; this includes the Hover Boots plane.
- Hawk Grass uses the native whistle flow to call a Hawk; an option makes the Hawk's attacks deal one-hit damage.
- Bunny Hood can be activated from either item wheel to double Link's movement speed and walk/run animations while displaying the supplied hood model with pronounced spring motion in its ears. Other animations keep their normal timing so climbing, low-step traversal, backflips, and pickup/carry/throw actions remain synchronized.
- Equipped custom masks, including the Stone Mask, Giant's Mask, and Bunny Hood, stay active across area transitions. Masks hidden while Link is a wolf reappear when he returns to human form.
- Hover Boots let Link airwalk, optionally walk on water instead, and use configurable buttons to raise or lower the hover plane. Raising the plane starts a jump from solid ground or the hover plane and automatically follows the jump's peak; the raise input is ignored while the Dusklight select menu, a game menu, or dialogue is open. Explicit detection of the Dusklight select menu requires UI service v2.4.
- Ice Arrow selects or deselects the bow combo. Hits on water create a native Twilight Princess ice-platform actor using the Snowpeak model and collision; platforms last about 15 seconds and are removed on scene changes or mod shutdown.
- The map is disabled in R_SP301, the Hyrule Castle throne-room cutscene room, to avoid its invalid map screen.
- Hawk Grass, Shield Surf, Goron Tunic, Din's Fire, Nayru's Love, and Giant's Mask have custom icons.
- Dark Link Form's outgoing sword damage and Giant's Mask's outgoing sword damage can each be adjusted from 100% to 1000% in Robin's W&T settings, including sword skills, quickspin, and charged spin attacks. If both forms are active, their modifiers multiply. Lens of Truth and Stone Mask retain their existing gameplay behavior.
- Dark Link Form uses Dawnlight v5.4.2's normal Dark appearance—not its separate DarkMagic/Magic Armor option—with the native warp-texture transition and cues, flowing aura, and red-eye bloom ([CC0-1.0](https://github.com/BeZide93/dawnlight)). Dawnlight's TE gear-observation hooks track the exact custom equipment models submitted during Link's draw so they can be included in the appearance pass. This mod exports its Dark Link state service as `dev.twilitrealm.secondary_inventory_wheel.dark_link_state` v1.0, using its own namespace rather than Dawnlight's service key. Consumers such as TE Online must query this new ID; remote-player visibility still needs compatible consumer support and in-game verification.
- Shield Surf uses Link's equipped shield, including the Twili Mirror Shield from the
  Twilit Mirror Shield mod, and has an optional R-button speed boost.
- Sit supports optional healing and eleven music options while seated: New Wave Bossa Nova, Goron Lullaby, Minuet of Forest, Nocturne of Shadow, Forest Temple, Dragon Roost, OoT, Outset Island, Ganondorf, Astral Observatory, and Final Hours. Goron Tunic enables lava walking.
- The Ball and Chain swing-speed option doubles its swing animation speed. Nayru's Love has a configurable 1–60 second cooldown, defaulting to 5 seconds.
- Twilight Ward lets Magic Armor hits deal damage without interrupting, stunning, or knocking Link back.
- Rupee Magnet has an adjustable collection radius and can optionally collect clawshot minigame orbs.
- Spinner options can disable surface bouncing and keep the powered-up attack hitbox active while riding.
- Manual Jump can be enabled for grounded human or wolf Link, with configurable R/L1 (LB)/R3/L3 input and a 100–500% jump-height setting. Manual jumps from the Hover Boots plane raise it to the jump peak; the existing dedicated raise-plane binding uses the same jump initializer. Disable Auto Jump prevents automatic ledge jumps while preserving normal falling, ledge grabs, scripted jumps, and the Sacred Grove wolf puzzle.

## Extra item sets

The R+Z extra-item-set swap is integrated into this mod and swaps all four native item and mix-item assignments together with the legacy secondary-wheel X/Y assignments. Native and secondary-wheel assignments are stored independently, so assigning a native X/Y item does not erase the corresponding secondary-wheel assignment. If both are assigned to the same active button, the secondary-wheel item takes precedence and consumes only that button's input. The setting is enabled by default; disable the standalone [Extra Item Sets](https://github.com/Abzol/extra-item-sets) mod to avoid duplicate swap hooks. The alternate assignments are stored with this mod's save data, and existing secondary-wheel assignment data remains compatible. The standalone mod's alternate-set save data is scoped to that mod and is not imported; configure the alternate set again after switching.

Twilit Essentials' Items API v1.2 exposes the current button for a registered item, but not alternate assignment sets. Modded-page assignments therefore remain on their assigned X/Y/Z buttons when switching sets; all registered items continue to work, but the service does not currently allow this mod to swap those assignments. With the integrated swap enabled, R+Z is reserved and will not activate an item assigned to Twilit Essentials' Z button.

The Items service v1.2 has no selection/hover callback or non-assignable-item option. Ice Arrow therefore remains assignable on the Modded page, and its bow-and-arrow combo prompt is available only in the legacy wheel.

## Credits and thanks

Thanks to F1mmel for the Twilit Essentials Items service, Bez for the Dark Link visual effects and Manual Jump, Robin for the custom Giant's Mask and Bunny Hood models and textures, and Olivia Mossberg for the Extra Item Sets implementation adapted here under the MIT License (see `res/THIRD_PARTY_NOTICES.txt`).

## Bundled icon credits

The `.dusk` includes fourteen standalone `.bti` icons. The maintainer confirms that the nine existing icons are cleared for redistribution with this release. Repository history credits `hover_boots_wings.bti` as contributed by [@eigalum-oss](https://github.com/eigalum-oss), but does not identify its original source or artist; provenance for the other existing icons is not recorded here. The Hawk Grass, Shield Surf, Goron Tunic, Bunny Hood, and music-note icons are original artwork generated by `tools/generate_secondary_item_icons.py`.

The Bunny Hood model and textures are bundled from user-supplied assets with maintainer-confirmed permission to redistribute them. Other Twilight Princess game models, textures, audio, and original game assets used at runtime are loaded from the player's game installation and are not bundled in this repository.

## Multi-platform builds

The release workflow builds Windows (AMD64 and ARM64), macOS (Apple Silicon and Intel), iOS (Apple Silicon), Linux (x86_64 and aarch64), and Android (aarch64), then verifies and merges the platform libraries into one `.dusk` bundle. The Items API v1.2 integration does not synchronize custom item state to TE Online players; the TE gear-observation hooks are a separate rendering integration.

Local builds are platform-specific and should not be distributed as universal bundles. The GitHub Actions workflow produces the combined release package.
