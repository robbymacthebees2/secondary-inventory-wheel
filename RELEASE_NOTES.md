# Robin's Wheel and Tweaks v3.8.0

Extra buttons integrated into mod for compatability sake. Special thanks to Olivia!! for the Extra Buttons mod as well as allowing others to use their mod.

# Robin's Wheel and Tweaks v3.7.0

Bunny hood added + TE item sync update + various fixes

# Robin's Wheel and Tweaks v3.6.2

New sit songs and fixed new wave
- Changed the Dark Link state service to the mod's own key so it no longer claims Dawnlight's service identifier.

# Robin's Wheel and Tweaks v3.6.0

- New sit song system
- Replaced New Wave Bossa Nova audio with the supplied WAV and added Astral Observatory and Final Hours as sit music options.

# Robin's Wheel and Tweaks v3.5.6

- New models for Stone Mask, Elegy of Emptiness, and Giant's Mask.

# Robin's Wheel and Tweaks v3.5.2

- Made the Ocarina usable during safe jump and fall states through Twilit Essentials' normal X/Y/Z item slots and Quick Access, while keeping it unavailable during swimming and Shield Surfing.
- Added an option to double Ball and Chain swing speed.
- Added a configurable Nayru's Love cooldown from 1 to 60 seconds, defaulting to 5 seconds.

# Robin's Wheel and Tweaks v3.5.1

- Added items to TE Quick Access.

# Robin's Wheel and Tweaks v3.5.0

- Added all 12 Ocarina inputs to one native Letter-menu guide and removed the three Collection reference slots.
- Added Minuet of Forest to refill lantern oil, New Wave Bossa Nova to warp to R_SP300, and Elegy of Emptiness to toggle the Dominion Rod-compatible Owl Statue.
- Enabled walking on water in R_SP300, including recovery from deep-water swimming.
- Added Manual Jump controls and refined compatibility with Hover Boots.
- Fixed Shield Surf to draw the equipped Twili Mirror Shield model.

# Robin's Wheel and Tweaks v3.1.0

- Fixed Ocarina Songs Collection placement: Songs I is in the last shield position, while Songs II and III use the penultimate and last sword positions.
- Replaced the Dark Link visuals and transformation with Dawnlight v5.4.2's normal Dark appearance, aura, red eye bloom, and transition effects.
- Originally exported Dark Link state under Dawnlight's `dev.bezide.dawnlight.fierce_deity_hud` service ID; v3.6.2 now uses the mod-owned key documented above.

# Robin's Wheel and Tweaks v3.0.0

- Fixed the Twilight Ward/Magic Armor crash when Link dies without enough rupees, including lava and void-room resets.
- Added Epona's Song (Up, Left, Right, Up, Left, Right) to summon Epona using the native horse call.
- Added Saria's Song (Down, Right, Left, Down, Right, Left) to warp Link to Outside Link's House in F_SP103.
- Added Song of Soaring (Down, Left, Up, Down, Left, Up) to open the warp menu without entering wolf form.
- Added Goron Lullaby (A, Right, Left, A, Right, Left, Right, A) to advance daytime to night when time can pass; otherwise it displays the game's "Nothing happened" message.
- Added Sonata of Awakening (Up, Left, Up, Left, A, Right, A) to advance nighttime to day when time can pass; otherwise it displays the game's "Nothing happened" message.
- Added Oath to Order (Right, Down, A, Down, Right, Up) to warp Link to F_SP200; when played there, it exits to the front of Link's House in F_SP103.
- Added Song of Storms (Down, Right, Up, Down, Right, Up) to toggle heavy thunder weather in outdoor areas and restore the previous weather on the next play; otherwise it displays the game's "Nothing happened" message.
- Added Zelda's Lullaby (Left, Up, Right, Left, Up, Right) to warp Link to R_SP301.
- Disabled map display in R_SP301, the Hyrule Castle throne-room cutscene room, where the map is invalid.
- Organized the Collection's Ocarina Songs references: I lists Healing, Epona, and Soaring; II lists Saria, Zelda's Lullaby, and Oath to Order; III lists Sonata of Awakening, Goron Lullaby, and Song of Storms.
- Captured Ocarina controls before other mod/menu bindings so Twilit Essentials Quick Access cannot open or use items during Ocarina mode.
- Placed Ocarina Songs II in the final sword position and Ocarina Songs III in the final shield position.
- Enabled the Hover Boots raise-plane jump from regular ground as well as the existing hover plane, and blocked it while the Dusklight select menu, a game menu, or dialogue is open. Explicit select-menu detection requires UI service v2.4.
- Consumed the Down D-pad trigger from the low-level gamepad state while Ocarina mode is active, preventing other mods' Down bindings from responding to its note.
- Time-restricted Ocarina songs now show the native "Nothing happened" dialogue immediately when unavailable, keep the current whistle pose while it is open, and stop the whistle animation when pressing A closes it.

# Robin's Wheel and Tweaks v2.0.0

## Changes

- Successful Ocarina songs now play the bow-and-arrow combo sound. Ocarina mode exits after the one-second cue delay, when Song of Healing takes effect.
- Hawk Grass now verifies and reloads its model resource when needed and avoids starting the whistle from an invalid or stale player state.
- Added original Hawk Grass, Shield Surf, and Goron Tunic icons.

## Known limitations

- Twilit Essentials Items v1.1 has no hover/selection callback or non-assignable-item option. Ice Arrow remains assignable in the Modded page; its bow-and-arrow combo prompt is supported only in the legacy wheel.
- Custom item effects are not replicated to players who do not run this mod.
