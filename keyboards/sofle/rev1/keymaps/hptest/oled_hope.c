/* Quantum Painter OLED Display Logic - TEST 6 (Leader Key Invert) */
#include QMK_KEYBOARD_H
#include <stdio.h>
#include <stdbool.h>

#ifdef QUANTUM_PAINTER_ENABLE
#include <qp.h>
#include "fonts/rubik_24.qff.h"
#include "fonts/rubik_48.qff.h"
#include "fonts/nerd_32.qff.h"

painter_device_t display;
painter_font_handle_t rubik_24_font;
painter_font_handle_t rubik_48_font;
painter_font_handle_t nerd_32_font;

static const char *nerd_icon_list[] = {
    "\U000F0973", // 󰥳
    "\U0000EED4", // 
    "\U0000F1D1", // 
    "\U0000F1FA", // 
    "\U000F05C0", // 󰗀
    "\U000F0582", // 󰖂
    "\U000F0721", // 󰜡
    "\U000F0519", // 󰔙
    "\U000F03D2", // 󰏒
    "\U000F1105", // 󱄅
    "\U000F02A2", // 󰊢
    "\U000F0684", // 󰚄
    "\U000F0B5F", // 󰭟
    "\U0000EE82", // 
    "\U0000EE7A", // 
    "\U0000ED43", // 
    "\U0000EFA7", // 
    "\U000026A1", // ⚡
    "\U0000F4BC", // 
    "\U0000F428", // 
    "\U000F0346", // 󰍆
    "\U000F0303", // 󰌃
    "\U000F02DF", // 󰋟
    "\U000F124F", // 󱉏
    "\U000F15C6", // 󱗆
    "\U000F1183", // 󱆃
    "\U000F08C7", // 󰣇
    "\U0000F1E9", // 
    "\U0000EF6D", // 
    "\U0000F285", // 
    "\U0000F06C", // 
    "\U0000EF56", // 
    "\U0000F2D6", // 
    "\U0000F282", // 
    "\U0000F0E7", // 
    "\U0000EE99", // 
    "\U0000E782", // 
    "\U0000E7C5", // 
    "\U0000E893", // 
    "\U0000E811", // 
    "\U0000E6A4", // 
    "\U0000E620", // 
    "\U0000E007", // 
    "\U000F0451", // 󰑑
    "\U000F0D7C", // 󰵼
    "\U000F1510", // 󱔐
    "\U000F0D72", // 󰵲
    "\U0000E823", // 
    "\U0000E806", // 
    "\U0000E7FA", // 
    "\U0000E760", // 
    "\U0000E66C", // 
    "\U0000E666", // 
    "\U0000F490", // 
    "\U000F060F", // 󰘏
    "\U000F0CD7", // 󰳗
    "\U000F111B", // 󱄛
    "\U000F0A08", // 󰨈
    "\U000F0BAA", // 󰮪
    "\U000F01E4", // 󰇤
    "\U000F0816", // 󰠖
    "\U000F111A", // 󱄚
    "\U0000E214", // 
    "\U0000E26E", // 
    "\U0000EF10", // 
    "\U0000EF64", // 
    "\U0000EEB0", // 
    "\U0000F135", // 
    "\U0000ED1B", // 
    "\U0000F1AA", // 
    "\U0000F296", // 
    "\U0000F299", // 
    "\U0000F1A9", // 
    "\U0000EEF8", // 
    "\U0000E894", // 
    "\U0000E80D", // 
    "\U0000E794", // 
    "\U000F1A82", // 󱪂
    "\U000F1545", // 󱕅
    "\U000F0421", // 󰐡
    "\U000F117E", // 󱅾
    "\U000F08E0", // 󰣠
    "\U0000EE83", // 
    "\U0000F1DF", // 
    "\U0000EEC9", // 
    "\U0000EDD5", // 
    "\U0000F17B", // 
    "\U0000E8DA", // 
    "\U0000E8D9", // 
    "\U0000E89F", // 
    "\U0000E87F", // 
    "\U0000E873", // 
    "\U0000E86E", // 
    "\U0000E7A1", // 
    "\U0000E872", // 
    "\U0000E867", // 
    "\U0000E7A5", // 
    "\U0000E82A", // 
    "\U0000E7D2", // 
    "\U0000E7CD", // 
    "\U0000E796", // 
    "\U0000E6B5", // 
    "\U0000EB73", // 
    "\U0000EB44", // 
    "\U0000EA69", // 
    "\U0000E661", // 
    "\U000F0BD9", // 󰯙
    "\U000F13FF", // 󱏿
    "\U000F137F", // 󱍿
    "\U000F0967", // 󰥧
    "\U000F0204", // 󰈄
    "\U000F086A", // 󰡪
    "\U000F0674", // 󰙴
    "\U0000E284", // 
    "\U0000EDA7", // 
    "\U0000EF3E", // 
    "\U0000EE28", // 
    "\U0000F2D5", // 
    "\U0000F069", // 
    "\U0000E87E", // 
    "\U0000E860", // 
    "\U0000E85F", // 
    "\U0000E830", // 
    "\U0000E805", // 
    "\U0000E7F4", // 
    "\U0000E7D7", // 
    "\U0000E716", // 
    "\U0000E797", // 
    "\U0000EC10", // 
    "\U0000F4A1", // 
    "\U000F0064", // 󰁤
    "\U0000F337", // 
    "\U0000EF35", // 
    "\U0000F209", // 
    "\U0000E8A5", // 
    "\U0000E825", // 
    "\U0000E801", // 
    "\U0000E79F", // 
    "\U0000E752", // 
    "\U0000E701", // 
    "\U0000E370", // 
    "\U0000F366", // 
    "\U0000E28E", // 
    "\U0000ED28", // 
    "\U0000F230", // 
    "\U0000E72A", // 
    "\U0000F344", // 
    "\U0000F0A3", // 
    "\U0000F31D", // 
    "\U0000ED24", // 
    "\U000F0CD1", // 󰳑
    "\U000F047A", // 󰑺
    "\U000F04C8", // 󰓈
    "\U0000F2DC", // 
    "\U000F1950", // 󱥐
    "\U000F0907", // 󰤇
    "\U0000EEE6", // 
    "\U0000F197", // 
    "\U0000EF50", // 
    "\U0000F4F5", // 
    "\U000F0EA4", // 󰺤
    "\U000F156B", // 󱕫
    "\U0000F51B", // 
    "\U000F0787", // 󰞇
    "\U000F0BC9", // 󰯉
    "\U0000E721", // 
    "\U000F15C3", // 󱗃
    "\U000F0717", // 󰜗
    "\U000F0DF1", // 󰷱
    "\U000F0B62", // 󰭢
    "\U0000EDEC", // 
    "\U0000EFA0", // 
    "\U000F0383", // 󰎃
    "\U000F1303", // 󱌃
    "\U0000EED5", // 
    "\U000F0CED", // 󰳭
    "\U000F02C4", // 󰋄
    "\U000F0771", // 󰝱
    "\U000F07E1", // 󰟡
    "\U0000EDA0", // 
    "\U0000F27F", // 
    "\U000F0C93", // 󰲓
    "\U000F0B90", // 󰮐
    "\U000F0857", // 󰡗
    "\U000F0433", // 󰐳
    "\U000F0A11", // 󰨑
    "\U000F08B5", // 󰢵
    "\U000F0B84", // 󰮄
    "\U000F19A5", // 󱦥
    "\U0000EEF5", // 
    "\U000F0820", // 󰠠
    "\U000F15FC", // 󱗼
    "\U000F15FF", // 󱗿
    "\U000F15FE", // 󱗾
    "\U000F1617", // 󱘗
    "\U000F18A1", // 󱢡
    "\U000F08D1", // 󰣑
    "\U0000F25B", // 
    "\U000F0A50", // 󰩐
    "\U000F0A51", // 󰩑
};

#define NUM_ICONS (sizeof(nerd_icon_list) / sizeof(nerd_icon_list[0]))

static uint8_t current_icon_idx = 0;
bool is_leader_active = false;

static uint8_t shuffled_indices[NUM_ICONS];
static bool is_shuffled = false;

static void print_status_wpm(void); // Forward declaration to fix compiler error

void shuffle_icons(void) {
    if (is_shuffled) return;
    
    // Seed with current chaotic millisecond timer from the user's first keypress
    srand(timer_read32());
    
    for (uint16_t i = 0; i < NUM_ICONS; i++) {
        shuffled_indices[i] = i;
    }
    
    // Fisher-Yates Shuffle
    for (uint16_t i = NUM_ICONS - 1; i > 0; i--) {
        uint16_t j = rand() % (i + 1);
        uint8_t temp = shuffled_indices[i];
        shuffled_indices[i] = shuffled_indices[j];
        shuffled_indices[j] = temp;
    }
    
    is_shuffled = true;
    print_status_wpm(); // Force redraw to show the newly assigned random starting icon
}

void reshuffle_icons(void) {
    is_shuffled = false;
    shuffle_icons();
}

static void print_status_wpm(void) {
    if (is_leader_active) {
        // Draw a solid white rectangle over the entire screen (val=255 means white)
        qp_rect(display, 0, 0, 31, 127, 0, 0, 255, true);
        
        // Draw "LDR" vertically using black text (fg=0) on white background (bg=255)
        const char* text_l = "L";
        const char* text_d = "D";
        const char* text_r = "R";
        
        int16_t lw = qp_textwidth(rubik_24_font, text_l);
        int16_t dw = qp_textwidth(rubik_24_font, text_d);
        int16_t rw = qp_textwidth(rubik_24_font, text_r);
        
        int16_t lx = (32 - lw) / 2; if (lx < 0) lx = 0;
        int16_t dx = (32 - dw) / 2; if (dx < 0) dx = 0;
        int16_t rx = (32 - rw) / 2; if (rx < 0) rx = 0;
        
        qp_drawtext_recolor(display, lx, 14, rubik_24_font, text_l, 0,0,0, 0,0,255);
        qp_drawtext_recolor(display, dx, 52, rubik_24_font, text_d, 0,0,0, 0,0,255);
        qp_drawtext_recolor(display, rx, 90, rubik_24_font, text_r, 0,0,0, 0,0,255);
        
        qp_flush(display);
        return;
    }

    // NORMAL SCREEN
    qp_clear(display);
    
    uint8_t layer = get_highest_layer(layer_state);
    uint8_t current_wpm = get_current_wpm();
    
    // Top: Layer (Rubik 48)
    const char* layer_str;
    if (layer == 0) layer_str = "0";
    else if (layer == 1) layer_str = "1";
    else if (layer == 2) layer_str = "2";
    else layer_str = "+";
    
    int16_t lw = qp_textwidth(rubik_48_font, layer_str);
    int16_t lx = (32 - lw) / 2;
    if (lx < 0) lx = 0;
    qp_drawtext(display, lx, 0, rubik_48_font, layer_str);
    
    // Middle: WPM (Rubik 24)
    char wpm_str[16];
    snprintf(wpm_str, sizeof(wpm_str), "%02d", current_wpm);
    int16_t ww = qp_textwidth(rubik_24_font, wpm_str);
    int16_t wx = (32 - ww) / 2;
    if (wx < 0) wx = 0;
    qp_drawtext(display, wx, 55, rubik_24_font, wpm_str);
    
    // Bottom: Nerd Font Cyclable Icon (Y = 90)
    uint8_t actual_idx = is_shuffled ? shuffled_indices[current_icon_idx] : 0;
    const char* icon_str = nerd_icon_list[actual_idx];
    int16_t iw = qp_textwidth(nerd_32_font, icon_str);
    int16_t ix = (32 - iw) / 2;
    if (ix < 0) ix = 0;
    qp_drawtext(display, ix, 90, nerd_32_font, icon_str);
    
    qp_flush(display);
}

// OLED Leader state updater
void oled_set_leader_state(bool active) {
    is_leader_active = active;
    print_status_wpm();
}

void cycle_nerd_icon(bool forward) {
    if (forward) {
        current_icon_idx = (current_icon_idx + 1) % NUM_ICONS;
    } else {
        if (current_icon_idx == 0) current_icon_idx = NUM_ICONS - 1;
        else current_icon_idx--;
    }
    // Force a redraw instantly when the encoder is turned
    print_status_wpm();
}

void qp_setup_oled(void) {
    display = qp_sh1106_make_i2c_device(128, 32, 0x3C);
    qp_init(display, QP_ROTATION_90);
    rubik_24_font = qp_load_font_mem(font_rubik_24);
    rubik_48_font = qp_load_font_mem(font_rubik_48);
    nerd_32_font = qp_load_font_mem(font_nerd_32);
}

void housekeeping_task_user(void) {
    static uint32_t last_draw = 0;
    static uint8_t last_wpm = 255;
    static uint8_t last_layer = 255;
    
    // Do not auto-update normal UI if leader screen is active
    if (is_leader_active) return;
    
    uint8_t current_wpm = get_current_wpm();
    uint8_t current_layer = get_highest_layer(layer_state);
    
    if (current_wpm != last_wpm || current_layer != last_layer) {
        if (timer_elapsed32(last_draw) > 100) {
            print_status_wpm();
            last_wpm = current_wpm;
            last_layer = current_layer;
            last_draw = timer_read32();
        }
    }
}
#endif
