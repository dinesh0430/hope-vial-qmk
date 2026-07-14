// clang-format off

#include "keycodes.h"
#include QMK_KEYBOARD_H
#include "oled.c"

// 1. Setup Aliases (<7 chars)
#define DEL_WRD LCTL(KC_BSPC)
#define CT_LEFT LCTL(KC_LEFT)
#define CT_RGHT LCTL(KC_RIGHT)
#define CT_ENT  LCTL(KC_ENT)
#define CS_ENT  LCTL(LSFT(KC_ENT))
#define CT_SLSH LCTL(KC_SLSH)
#define SF_F9   LSFT(KC_F9)

// 2. Custom macros
#define DEL_LIN (QK_USER + 0)      // Starts at the safe zone
#define SP_L1   (QK_USER + 1)      // Custom Space / Layer 1 / Layer 2
#define VS_COMM (QK_USER + 2)      // VSCode Comment: Ctrl+K, Ctrl+C
#define VS_UNCO (QK_USER + 3)      // VSCode Uncomment: Ctrl+K, Ctrl+U
#define CT_LEAD (QK_USER + 4)      // Leader on Tap, LCtrl on Hold

// 3. Fallback for TAPPING_TERM
#ifndef TAPPING_TERM
#define TAPPING_TERM 200
#endif

// 4. Custom State Machine for SP_L1
enum spc_state {
    SP_IDLE,
    SP_FIRST_PRESS,
    SP_HOLD_L1,
    SP_WAITING_DOUBLE,
    SP_HOLD_L2
};

static enum spc_state current_spc_state = SP_IDLE;
static uint16_t spc_timer = 0;

// Custom State Machine for CT_LEAD
enum ct_lead_state {
    CT_LEAD_IDLE,
    CT_LEAD_FIRST_PRESS,
    CT_LEAD_HOLD
};

static enum ct_lead_state current_ct_lead_state = CT_LEAD_IDLE;
static uint16_t ct_lead_timer = 0;

void matrix_scan_user(void) {
    if (current_spc_state == SP_FIRST_PRESS && timer_elapsed(spc_timer) >= TAPPING_TERM) {
        current_spc_state = SP_HOLD_L1;
        layer_on(1);
    } else if (current_spc_state == SP_WAITING_DOUBLE && timer_elapsed(spc_timer) >= TAPPING_TERM) {
        current_spc_state = SP_IDLE;
        tap_code(KC_SPC);
    }

    if (current_ct_lead_state == CT_LEAD_FIRST_PRESS && timer_elapsed(ct_lead_timer) >= TAPPING_TERM) {
        current_ct_lead_state = CT_LEAD_HOLD;
        register_code(KC_LCTL);
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // If another key is pressed, handle any pending Space state first
    if (record->event.pressed && keycode != SP_L1) {
        if (current_spc_state == SP_FIRST_PRESS) {
            // User held Space and typed another key -> activate Layer 1 instantly
            current_spc_state = SP_HOLD_L1;
            layer_on(1);
        } else if (current_spc_state == SP_WAITING_DOUBLE) {
            // User tapped Space and then typed another key -> send Space first
            current_spc_state = SP_IDLE;
            tap_code(KC_SPC);
        }
    }

    // If another key is pressed, handle any pending CT_LEAD state first
    if (record->event.pressed && keycode != CT_LEAD) {
        if (current_ct_lead_state == CT_LEAD_FIRST_PRESS) {
            // User held CT_LEAD and typed another key -> activate LCTL instantly
            current_ct_lead_state = CT_LEAD_HOLD;
            register_code(KC_LCTL);
        }
    }

    switch (keycode) {
        case CT_LEAD:
            if (record->event.pressed) {
                current_ct_lead_state = CT_LEAD_FIRST_PRESS;
                ct_lead_timer = timer_read();
            } else { // Released
                if (current_ct_lead_state == CT_LEAD_FIRST_PRESS) {
                    // Released before TAPPING_TERM and without other keypresses -> it's a tap
                    current_ct_lead_state = CT_LEAD_IDLE;
                    leader_start();
                } else if (current_ct_lead_state == CT_LEAD_HOLD) {
                    unregister_code(KC_LCTL);
                    current_ct_lead_state = CT_LEAD_IDLE;
                }
            }
            return false; // Intercept completely from QMK core

        case SP_L1:
            if (record->event.pressed) {
                if (current_spc_state == SP_WAITING_DOUBLE) {
                    // Double-tap! Activate Layer 2
                    current_spc_state = SP_HOLD_L2;
                    layer_on(2);
                } else {
                    // First press
                    current_spc_state = SP_FIRST_PRESS;
                    spc_timer = timer_read();
                }
            } else { // Released
                if (current_spc_state == SP_FIRST_PRESS) {
                    // Released before TAPPING_TERM and without other keypresses -> wait for double-tap
                    current_spc_state = SP_WAITING_DOUBLE;
                    spc_timer = timer_read();
                } else if (current_spc_state == SP_HOLD_L1) {
                    layer_off(1);
                    current_spc_state = SP_IDLE;
                } else if (current_spc_state == SP_HOLD_L2) {
                    layer_off(2);
                    current_spc_state = SP_IDLE;
                }
            }
            return false; // Intercept completely from QMK core

        case DEL_LIN:
            if (record->event.pressed) {
                // Selects to the start of the line, then deletes it
                tap_code16(LSFT(KC_HOME)); 
                tap_code(KC_BSPC);         
            }
            return false;

        case VS_COMM:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                tap_code(KC_K);
                tap_code(KC_C);
                unregister_code(KC_LCTL);
            }
            return false;

        case VS_UNCO:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                tap_code(KC_K);
                tap_code(KC_U);
                unregister_code(KC_LCTL);
            }
            return false;
    }
    
    return true; // Pass all other keys through normally
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Layout Reference
.-----------------------------------------------------.                    .-----------------------------------------------------.
| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|                    | 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|
|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|                    | 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|
|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|                    | 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|
|--------+--------+--------+--------+--------+--------+--------.  .--------+--------+--------+--------+--------+--------+--------|
| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|  | 1234567| 1234567| 1234567| 1234567| 1234567| 1234567| 1234567|
'-----------------+--------+--------+--------+--------+--------+  +--------+--------+--------+--------+--------+-----------------'
* 		    	  | 1234567| 1234567| 1234567| 1234567| 1234567|  | 1234567| 1234567| 1234567| 1234567| 1234567| 					 
*                 +--------------------------------------------'  '--------------------------------------------'       
*/

[0] = LAYOUT(
  KC_GRV , KC_1   , KC_2   , QK_BOOT, KC_4   , KC_5   ,                      KC_6   , KC_7   , QK_BOOT, KC_9   , KC_0   , KC_GRV ,
  KC_TAB , KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   ,                      KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   , KC_BSPC,
  KC_ESC , KC_A   , KC_S   , KC_D   , KC_F   , KC_G   ,                      KC_H   , KC_J   , KC_K   , KC_L   , KC_SCLN, KC_QUOT,
  SC_LSPO, KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   , KC_MUTE,    XXXXXXX, KC_N   , KC_M   , KC_COMM, KC_DOT , KC_SLSH, SC_RSPC,
                    KC_LGUI, CT_LEAD, KC_LALT, SP_L1  , KC_ENT ,    SP_L1  , KC_SPC , KC_RCTL, KC_RALT, KC_RGUI
),

[1] = LAYOUT(
  KC_PGUP, KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  ,                      KC_F6  , KC_F7  , QK_BOOT, KC_F9  , KC_F10 , KC_GRV ,
  KC_PGDN, DEL_LIN, DEL_WRD, KC_HOME, KC_END , CT_ENT ,                      KC_Y   , KC_U   , KC_HOME, KC_END , KC_P   , KC_BSPC,
  KC_UNDS, CT_SLSH, KC_LEFT, KC_UP  , KC_DOWN, KC_RGHT,                      KC_LEFT, KC_DOWN, KC_UP  , KC_RGHT, KC_LBRC, KC_RBRC,
  SC_LSPO, VS_COMM, VS_UNCO, KC_COMM, KC_BSPC, KC_DEL , KC_MUTE,    XXXXXXX, KC_BSPC, KC_DEL , KC_COMM, KC_DOT , KC_BSLS, SC_RSPC,
                    KC_LGUI, KC_LCTL, KC_LALT, KC_NO  , KC_ENT ,    KC_NO  , KC_SPC , KC_RCTL, KC_RALT, KC_RGUI
),

[2] = LAYOUT(
  KC_GRV , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                      KC_6   , KC_7   , QK_BOOT, KC_9   , KC_0   , KC_GRV ,
  KC_TAB , KC_F7  , KC_F8  , KC_F9  , SF_F9  , CS_ENT ,                      KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   , KC_BSPC,
  KC_ESC , KC_UP  , CT_LEFT, KC_D   , KC_F   , CT_RGHT,                      KC_M   , KC_J   , KC_K   , KC_L   , KC_SCLN, KC_QUOT,
  SC_LSPO, KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   , KC_MUTE,    XXXXXXX, KC_N   , KC_M   , KC_COMM, KC_DOT , KC_SLSH, SC_RSPC,
                    KC_LGUI, KC_LCTL, KC_LALT, KC_NO  , KC_ENT ,    KC_NO  , MO(1)  , KC_RCTL, KC_RALT, KC_RGUI
),

[3] = LAYOUT(
  KC_GRV , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                      KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , KC_GRV ,
  KC_TAB , KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   ,                      KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   , KC_BSPC,
  KC_ESC , KC_A   , KC_S   , KC_D   , KC_F   , KC_G   ,                      KC_H   , KC_J   , KC_K   , KC_L   , KC_SCLN, KC_QUOT,
  SC_LSPO, KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   , KC_MUTE,    XXXXXXX, KC_N   , KC_M   , KC_COMM, KC_DOT , KC_SLSH, SC_RSPC,
                    KC_LGUI, KC_LCTL, KC_LALT, MO(1)  , KC_ENT ,    KC_SPC , MO(1)  , KC_RCTL, KC_RALT, KC_RGUI
)
};


const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] = { ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [1] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [2] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [3] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
};


#ifdef TAPPING_TERM_PER_KEY
// Declare the Vial fallback function
uint16_t vial_get_tapping_term(uint16_t keycode, keyrecord_t *record);

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
	switch (keycode) {
		case SP_L1:
			return 170; // Your custom tapping term logic
		default:
			// Fall back to Vial's dynamic settings and tap-dance configurations
			return vial_get_tapping_term(keycode, record);
	}
}
#endif

void leader_end_user(void) {
    if (leader_sequence_one_key(KC_A)) {
        SEND_STRING_DELAY("bravewater123@",50);
    }
}
