# Important changes made in Antigravity

## Changes to vial.c for tapping term
In `quantum/vial.c`, the default tapping term logic was refactored to resolve a `multiple definition of 'get_tapping_term'` linking error that occurs when `TAPPING_TERM_PER_KEY` is enabled and a custom `get_tapping_term` function is defined in the keymap.

- **`vial_get_tapping_term`**: A new function created to encapsulate Vial's dynamic tapping term logic (which handles Vial GUI settings and Tap Dance timings).
- **`get_tapping_term`**: The existing function in `vial.c` was marked as `__attribute__((weak))` and updated to simply call `vial_get_tapping_term`.

Marking the function as `weak` allows keymaps to define their own `get_tapping_term` without throwing linker errors. By exposing `vial_get_tapping_term`, custom keymaps can safely fall back to Vial's default logic for unhandled keys, preserving all dynamic GUI features while allowing per-key C-code overrides.

## Custom C Tap Dance in Vial Keymap
We needed to hardcode a complex Tap Dance for Left Alt (Tap = Alt, Hold = Alt, Double Tap = Leader). However, since we are using Vial (`VIAL_ENABLE = yes`), it forcefully takes ownership of the `tap_dance_actions` array to manage it via the GUI.

**The Workaround Process**:
1. **Linker Errors**: Attempting to define `tap_dance_actions[]` in `keymap.c` directly threw a `multiple definition` error because `vial.c` unconditionally defines it.
2. **Array Bounds Errors**: Trying to disable Vial's array by setting `#define VIAL_TAP_DANCE_ENTRIES 0` in `config.h` caused a compiler `-Werror=array-bounds` error, because `vial.c` contains loops that still try to reference it.
3. **The Solution**: 
   - We kept `#define VIAL_TAP_DANCE_ENTRIES 12` so Vial could safely generate the array.
   - We declared `extern tap_dance_action_t tap_dance_actions[];` in `keymap.c` to access Vial's array.
   - We used the `keyboard_post_init_user()` hook to hijack the boot process. After Vial initializes the empty EEPROM data into the array, our code forcefully overwrites Index 0 in memory with our hardcoded tap dance.

**Why Advanced Tap Dance?**
We used `ACTION_TAP_DANCE_FN_ADVANCED` instead of `ACTION_TAP_DANCE_DOUBLE`. The basic `DOUBLE` macro creates a config struct behind the scenes. When we injected it dynamically inside the boot function, that struct was allocated on the stack and destroyed instantly after boot, leaving a dangling pointer that caused random ghost mouse movements when activated! The Advanced Tap Dance uses static function pointers (`alt_lead_finished`, `alt_lead_reset`) which perfectly avoid the memory bug while allowing precise control over tap vs. hold behaviors.

**Adding More Tap Dances**
Because we overwrite Index 0 (`tap_dance_actions[0]`) at boot, **Index 0 in the Vial GUI is hijacked and should not be edited**. However, we set `VIAL_TAP_DANCE_ENTRIES 12`, which leaves Indices 1 through 11 completely free. 
- For simple tap dances (e.g., Tap = A, Double = B), just configure them directly in the Vial GUI on Indices 1-11. It's safe and requires no C code.
- For complex tap dances (e.g., modifier on hold), you must write a new Advanced Tap Dance state machine in `keymap.c` and dynamically inject it into `tap_dance_actions[1]`, `[2]`, etc., inside `keyboard_post_init_user()`. Do not use the simple 1-line QMK macros in C, as they will cause the stack-allocation memory bug.