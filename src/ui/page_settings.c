#include "zvp_ui_internal.h"
#if ZVP_FEAT_WIFI_SHELL
#include "../hal/zvp_hal.h"
#define ZVP_WS_UI_AUTO_FLAG "/log/zvp_wifi_shell.auto"
#endif

typedef struct zvp_sys_ui_ctx {
    lv_obj_t *card_flip;
    lv_obj_t *badge_flip;
    lv_obj_t *lbl_flip_badge;
    lv_obj_t *lbl_flip_desc;

#if ZVP_FEAT_WIFI5G
    lv_obj_t *card_wifi;
    lv_obj_t *badge_wifi;
    lv_obj_t *lbl_wifi_badge;
    lv_obj_t *lbl_wifi_desc;
#endif

#if ZVP_FEAT_WIFI_SHELL
    lv_obj_t *card_wshell;
    lv_obj_t *badge_wshell;
    lv_obj_t *lbl_wshell_badge;
    lv_obj_t *lbl_wshell_desc;
#endif

    lv_obj_t *btn_recovery;
    lv_obj_t *lbl_rec_title;
    lv_obj_t *lbl_rec_status;
    lv_obj_t *lbl_gate;

    /* 下排：C1 按键唤醒 / Fn 键长按（由「操控」页迁入系统页） */
    lv_obj_t *card_c1;
    lv_obj_t *badge_c1;
    lv_obj_t *lbl_c1_badge;
    lv_obj_t *lbl_c1_desc;
    lv_obj_t *card_fn;
    lv_obj_t *badge_fn;
    lv_obj_t *lbl_fn_badge;
    lv_obj_t *lbl_fn_desc;
} zvp_sys_ui_ctx_t;

static zvp_sys_ui_ctx_t s_sys;

static void trigger_auto_flip_toggle(zvp_runtime_t *rt, const char *src)
{
    if (!rt) return;
    zvp_input_set_auto_flip(&rt->input, !rt->input.auto_flip);
    zvp_runtime_save_prefs();
    zvp_logf("ui auto_flip(%s) -> %d", src ? src : "?", rt->input.auto_flip ? 1 : 0);
    zvp_ui_refresh(&rt->ui);
}

#if ZVP_FEAT_WIFI5G
static void trigger_wifi5g_toggle(zvp_runtime_t *rt, const char *src)
{
    if (!rt) return;
    bool next = !rt->wifi.enabled;
    zvp_wifi5g_set_armed(&rt->wifi, next);
    zvp_runtime_save_prefs();
    zvp_logf("ui wifi5g(%s) -> next=%d armed=%d state=%d",
             src ? src : "?", next ? 1 : 0, rt->wifi.armed_only ? 1 : 0, (int)rt->wifi.state);
    zvp_ui_refresh(&rt->ui);
}
#endif

#if ZVP_FEAT_WIFI_SHELL
static void trigger_wshell_toggle(zvp_runtime_t *rt, const char *src)
{
    if (!rt) return;
    bool next = !rt->wifi_shell.enabled;
    int rc = zvp_wifi_shell_set_enabled(&rt->wifi_shell, next);
    if (next && rc == 0) {
        static const char k_auto[] = "1\n";
        (void)zvp_hal_atomic_write_file("/log", ZVP_WS_UI_AUTO_FLAG, k_auto, sizeof(k_auto) - 1u);
    } else if (!next) {
        (void)zvp_hal_remove_file(ZVP_WS_UI_AUTO_FLAG);
    }
    zvp_logf("ui wifi_shell(%s) -> next=%d rc=%d state=%u",
             src ? src : "?", next ? 1 : 0, rc, (unsigned)rt->wifi_shell.state);
    zvp_ui_refresh(&rt->ui);
}

static void on_wshell_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.card_wshell);
        trigger_wshell_toggle(rt, "touch");
    }
}
#endif

static void trigger_recovery(zvp_runtime_t *rt, const char *src)
{
    if (!rt) return;
#if ZVP_FEAT_WIFI5G
    zvp_wifi5g_ctx_t *wifi_ptr = &rt->wifi;
#else
    zvp_wifi5g_ctx_t *wifi_ptr = NULL;
#endif
    zvp_recovery_phase_t ph = zvp_recovery_trigger(&rt->rec, wifi_ptr, zvp_monotonic_ms());
    zvp_logf("ui recovery(%s) -> phase=%d", src ? src : "?", (int)ph);
    zvp_ui_refresh(&rt->ui);
}

static void on_flip_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.card_flip);
        trigger_auto_flip_toggle(rt, "touch");
    }
}

#if ZVP_FEAT_WIFI5G
static void on_wifi_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.card_wifi);
        trigger_wifi5g_toggle(rt, "touch");
    }
}
#endif

static void on_recovery_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.btn_recovery);
        trigger_recovery(rt, "touch");
    }
}

/* C1 按键唤醒 / Fn 键长按：由「操控」页迁入系统页 */
static void trigger_c1_mode_toggle(zvp_runtime_t *rt, const char *src)
{
    if (!rt) return;
    zvp_c1_mode_t next = (rt->input.c1_mode == ZVP_C1_MODE_LONG_PRESS)
                             ? ZVP_C1_MODE_SHORT_EXCLUSIVE
                             : ZVP_C1_MODE_LONG_PRESS;
    zvp_input_set_c1_mode(&rt->input, next);
    zvp_runtime_save_prefs();
    zvp_logf("ui c1_mode(%s) -> %d", src ? src : "?", (int)next);
    zvp_ui_refresh(&rt->ui);
}

#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
static void trigger_fn_long_cycle(zvp_runtime_t *rt, int delta, const char *src)
{
    if (!rt) return;
    static const zvp_fn_long_mode_t k_modes[] = {
        ZVP_FN_LONG_OFF,
#if ZVP_FEAT_LUT
        ZVP_FN_LONG_LUT,
#endif
#if ZVP_FEAT_PALETTE
        ZVP_FN_LONG_PALETTE,
#endif
    };
    const int cnt = (int)(sizeof(k_modes) / sizeof(k_modes[0]));
    int cur = 0;
    for (int i = 0; i < cnt; ++i) {
        if (k_modes[i] == rt->input.fn_long_mode) {
            cur = i;
            break;
        }
    }
    int nxt = (cur + delta) % cnt;
    if (nxt < 0) nxt += cnt;
    zvp_input_set_fn_long_mode(&rt->input, k_modes[nxt]);
    zvp_runtime_save_prefs();
    zvp_logf("ui fn_long(%s) -> mode=%d", src ? src : "?", (int)rt->input.fn_long_mode);
    zvp_ui_refresh(&rt->ui);
}
#endif

static void on_card_c1_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.card_c1);
        trigger_c1_mode_toggle(rt, "touch");
    }
}

#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
static void on_card_fn_clicked(lv_event_t *e)
{
    (void)e;
    zvp_runtime_t *rt = zvp_runtime_get();
    if (rt) {
        zvp_ui_set_focus_obj(&rt->ui, s_sys.card_fn);
        trigger_fn_long_cycle(rt, 1, "touch");
    }
}
#endif

static void system_build(zvp_ui_t *ui, lv_obj_t *page)
{
    (void)ui;
    memset(&s_sys, 0, sizeof(s_sys));

    lv_obj_t *root = page;

    /* 1. 上排左：屏幕翻转自适应（无 Wi-Fi 5G 模块时占满通栏 608px） */
    const int32_t flip_w = ZVP_FEAT_WIFI5G ? 299 : 608;
    s_sys.card_flip = lv_button_create(root);
    lv_obj_set_pos(s_sys.card_flip, 16, 8);
    lv_obj_set_size(s_sys.card_flip, flip_w, 96);
    zvp_ui_style_m1_card(s_sys.card_flip, false);
    lv_obj_add_event_cb(s_sys.card_flip, on_flip_clicked, LV_EVENT_CLICKED, NULL);

    lv_obj_t *lt_fl = zvp_ui_make_label(s_sys.card_flip,
                                        ZVP_TR("屏幕翻转自适应", "Auto Flip 180°", "Tự xoay 180°", "180°反転自動追従", "กลับจอ 180° อัตโนมัติ", "Putar Layar 180°", "螢幕翻轉自適應"),
                                        &zvp_font_zh20, ZVP_COLOR_WHITE);
    lv_obj_set_pos(lt_fl, 16, 10);
    s_sys.badge_flip = zvp_ui_make_m1_badge(s_sys.card_flip, &s_sys.lbl_flip_badge);
    lv_obj_set_pos(s_sys.badge_flip, 16, 40);

    s_sys.lbl_flip_desc = zvp_ui_make_label(s_sys.card_flip, "", &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
    lv_obj_set_pos(s_sys.lbl_flip_desc, 16, 68);
    lv_obj_set_width(s_sys.lbl_flip_desc, flip_w - 32);
    lv_label_set_long_mode(s_sys.lbl_flip_desc, LV_LABEL_LONG_CLIP);

#if ZVP_FEAT_WIFI5G
    /* 2. 上排右：5GHz Wi-Fi (中国区) */
    s_sys.card_wifi = lv_button_create(root);
    lv_obj_set_pos(s_sys.card_wifi, 325, 8);
    lv_obj_set_size(s_sys.card_wifi, 299, 96);
    zvp_ui_style_m1_card(s_sys.card_wifi, false);
    lv_obj_add_event_cb(s_sys.card_wifi, on_wifi_clicked, LV_EVENT_CLICKED, NULL);

    lv_obj_t *lt_wf = zvp_ui_make_label(s_sys.card_wifi,
                                        ZVP_TR("5GHz Wi-Fi (中国区)", "5GHz Wi-Fi (CN)", "Wi-Fi 5GHz (CN)", "5GHz Wi-Fi (中国)", "5GHz Wi-Fi (จีน)", "5GHz Wi-Fi (CN)", "5GHz Wi-Fi (中國區)"),
                                        &zvp_font_zh20, ZVP_COLOR_WHITE);
    lv_obj_set_pos(lt_wf, 16, 10);
    s_sys.badge_wifi = zvp_ui_make_m1_badge(s_sys.card_wifi, &s_sys.lbl_wifi_badge);
    lv_obj_set_pos(s_sys.badge_wifi, 16, 40);

    s_sys.lbl_wifi_desc = zvp_ui_make_label(s_sys.card_wifi, "", &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
    lv_obj_set_pos(s_sys.lbl_wifi_desc, 16, 68);
    lv_obj_set_width(s_sys.lbl_wifi_desc, 267);
    lv_label_set_long_mode(s_sys.lbl_wifi_desc, LV_LABEL_LONG_CLIP);
#endif

#if ZVP_FEAT_WIFI_SHELL
    /* 2.8 Wi-Fi Debug Shell 开关（紧凑通栏，不遮挡安全复位与底栏） */
    s_sys.card_wshell = lv_button_create(root);
    lv_obj_set_pos(s_sys.card_wshell, 16, 168);
    lv_obj_set_size(s_sys.card_wshell, 608, 42);
    zvp_ui_style_m1_card(s_sys.card_wshell, false);
    lv_obj_add_event_cb(s_sys.card_wshell, on_wshell_clicked, LV_EVENT_CLICKED, NULL);

    s_sys.lbl_wshell_desc = zvp_ui_make_label(s_sys.card_wshell, "", &zvp_font_zh18, ZVP_COLOR_WHITE);
    lv_obj_set_pos(s_sys.lbl_wshell_desc, 16, 10);
    lv_obj_set_width(s_sys.lbl_wshell_desc, 490);
    lv_label_set_long_mode(s_sys.lbl_wshell_desc, LV_LABEL_LONG_CLIP);
    s_sys.badge_wshell = zvp_ui_make_m1_badge(s_sys.card_wshell, &s_sys.lbl_wshell_badge);
    lv_obj_set_pos(s_sys.badge_wshell, 520, 10);
#endif

    /* 2.5 下排左：C1 按键唤醒（由「操控」页迁入系统页） */
    {
        s_sys.card_c1 = lv_button_create(root);
        lv_obj_set_pos(s_sys.card_c1, 16, 112);
        lv_obj_set_size(s_sys.card_c1, 299, 96);
        zvp_ui_style_m1_card(s_sys.card_c1, false);
        lv_obj_add_event_cb(s_sys.card_c1, on_card_c1_clicked, LV_EVENT_CLICKED, NULL);

        lv_obj_t *lt_c1 = zvp_ui_make_label(s_sys.card_c1,
                                            ZVP_TR("C1 按键唤醒", "C1 Hotkey", "Phím C1", "C1 キー起動", "ปุ่มลัด C1", "Tombol C1", "C1 按鍵喚醒"),
                                            &zvp_font_zh20, ZVP_COLOR_WHITE);
        lv_obj_set_pos(lt_c1, 16, 10);
        s_sys.badge_c1 = zvp_ui_make_m1_badge(s_sys.card_c1, &s_sys.lbl_c1_badge);
        lv_obj_set_pos(s_sys.badge_c1, 16, 40);

        s_sys.lbl_c1_desc = zvp_ui_make_label(s_sys.card_c1, "", &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
        lv_obj_set_pos(s_sys.lbl_c1_desc, 16, 68);
        lv_obj_set_width(s_sys.lbl_c1_desc, 267);
        lv_label_set_long_mode(s_sys.lbl_c1_desc, LV_LABEL_LONG_CLIP);
    }

#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
    /* 2.6 下排右：Fn 键长按（由「操控」页迁入系统页） */
    {
        s_sys.card_fn = lv_button_create(root);
        lv_obj_set_pos(s_sys.card_fn, 325, 112);
        lv_obj_set_size(s_sys.card_fn, 299, 96);
        zvp_ui_style_m1_card(s_sys.card_fn, false);
        lv_obj_add_event_cb(s_sys.card_fn, on_card_fn_clicked, LV_EVENT_CLICKED, NULL);

        lv_obj_t *lt_fn = zvp_ui_make_label(s_sys.card_fn,
                                            ZVP_TR("Fn 键长按", "Fn Long Press", "Giữ Fn", "Fn キー長押し", "กด Fn ค้าง", "Tahan Tombol Fn", "Fn 鍵長按"),
                                            &zvp_font_zh20, ZVP_COLOR_WHITE);
        lv_obj_set_pos(lt_fn, 16, 10);
        s_sys.badge_fn = zvp_ui_make_m1_badge(s_sys.card_fn, &s_sys.lbl_fn_badge);
        lv_obj_set_pos(s_sys.badge_fn, 16, 40);

        s_sys.lbl_fn_desc = zvp_ui_make_label(s_sys.card_fn, "", &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
        lv_obj_set_pos(s_sys.lbl_fn_desc, 16, 68);
        lv_obj_set_width(s_sys.lbl_fn_desc, 267);
        lv_label_set_long_mode(s_sys.lbl_fn_desc, LV_LABEL_LONG_CLIP);
    }
#endif

    /* 3. 中排通栏：安全复位（两步确认）
     * 下排新增 C1/Fn 两张卡后，安全复位下移到 232 位 */
    s_sys.btn_recovery = lv_button_create(root);
    lv_obj_set_pos(s_sys.btn_recovery, 16, ZVP_FEAT_WIFI_SHELL ? 312 : 216);
    lv_obj_set_size(s_sys.btn_recovery, 608, ZVP_FEAT_WIFI_SHELL ? 52 : 88);
    zvp_ui_style_m1_card(s_sys.btn_recovery, false);
    lv_obj_add_event_cb(s_sys.btn_recovery, on_recovery_clicked, LV_EVENT_CLICKED, NULL);

    s_sys.lbl_rec_title = zvp_ui_make_label(s_sys.btn_recovery,
                                            ZVP_TR("安全复位 (恢复全部默认设置)", "Safe Reset (Restore All Defaults)", "Đặt lại mặc định", "安全リセット (全設定を初期化)", "รีเซ็ตปลอดภัย (คืนค่าเดิมทั้งหมด)", "Reset Aman (Pulihkan Bawaan)", "安全復位 (恢復全部預設設定)"),
                                            &zvp_font_zh24, ZVP_COLOR_WHITE);
    lv_obj_set_pos(s_sys.lbl_rec_title, 18, 12);

    s_sys.lbl_rec_status = zvp_ui_make_label(s_sys.btn_recovery,
                                             ZVP_TR("待命 (需连续确认两次以防误触)", "Ready (Tap twice to confirm)", "Chờ (Chạm 2 lần)", "待機中 (誤操作防止のため2回タップ)", "พร้อม (แตะ 2 ครั้งเพื่อยืนยัน)", "Siap (Ketuk 2x untuk konfirmasi)", "待命 (需連續確認兩次以防誤觸)"),
                                             &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
    lv_obj_set_pos(s_sys.lbl_rec_status, 18, 50);
    lv_obj_set_width(s_sys.lbl_rec_status, 572);
    lv_label_set_long_mode(s_sys.lbl_rec_status, LV_LABEL_LONG_CLIP);

    /* 4. 底部不可聚焦卡控与开源门禁信息卡 */
    lv_obj_t *info_card = zvp_ui_make_panel(root, 16, ZVP_FEAT_WIFI_SHELL ? 372 : 312, 608, ZVP_FEAT_WIFI_SHELL ? 44 : 52, LV_OPA_COVER);
    lv_obj_set_style_bg_color(info_card, ZVP_COLOR_M1_CARD, 0);
    lv_obj_clear_flag(info_card, LV_OBJ_FLAG_CLICKABLE);

    s_sys.lbl_gate = zvp_ui_make_label(info_card,
                                       ZVP_TR("卡控门禁: 已插卡激活 · 放置 B:/ZVP_OFF 可临时禁用插件",
                                              "SD Gate: Active · Place B:/ZVP_OFF to disable plugin",
                                              "Thẻ đang bật · Tạo B:/ZVP_OFF để tắt plugin",
                                              "SDゲート: 有効 · B:/ZVP_OFF 配置で一時無効化",
                                              "SD Gate: ทำงาน · วาง B:/ZVP_OFF เพื่อปิดชั่วคราว", "SD Gate: Aktif · Taruh B:/ZVP_OFF untuk matikan plugin", "卡控門禁: 已插卡啟用 · 放置 B:/ZVP_OFF 可臨時禁用外掛"),
                                       &zvp_font_zh18, ZVP_COLOR_TEXT_SUB);
    lv_obj_set_pos(s_sys.lbl_gate, 14, 6);

    lv_obj_t *lbl_oss = zvp_ui_make_label(info_card,
                                          ZVP_TR("ZVE10-Plugin · 免费开源软件 · 严禁商业倒卖",
                                                 "ZVE10-Plugin · Free & Open Source · Not for Resale",
                                                 "ZVE10-Plugin · Mã nguồn mở miễn phí · Cấm bán lại",
                                                 "ZVE10-Plugin · 無料OSS · 商用転売禁止",
                                                 "ZVE10-Plugin · โอเพนซอร์สฟรี · ห้ามจำหน่ายต่อ", "ZVE10-Plugin · Sumber Terbuka Gratis · Dilarang Dijual", "ZVE10-Plugin · 免費開源軟體 · 嚴禁商業倒賣"),
                                          &zvp_font_zh18, ZVP_COLOR_WHITE);
    lv_obj_set_pos(lbl_oss, 14, 28);
}

static void system_refresh(zvp_ui_t *ui, const zvp_runtime_t *rt)
{
    (void)ui;
    if (!rt || !s_sys.card_flip) return;

    zvp_ui_set_m1_card_active(s_sys.card_flip, rt->input.auto_flip);
    zvp_ui_set_m1_badge(s_sys.badge_flip, s_sys.lbl_flip_badge,
                        rt->input.auto_flip ? ZVP_TR("已开启", "ON", "Bật", "有効", "เปิด", "ON", "已開啟")
                                            : ZVP_TR("已关闭", "OFF", "Tắt", "無効", "ปิด", "OFF", "已關閉"),
                        rt->input.auto_flip ? ZVP_UI_TONE_GREEN : ZVP_UI_TONE_NEUTRAL);
    zvp_ui_set_label_if_changed(s_sys.lbl_flip_desc,
                                rt->input.auto_flip
                                    ? (rt->input.hw_flipped
                                           ? ZVP_TR("自动跟随 · 当前 180°", "Auto · Now 180°", "Tự động · 180°", "自動追従 · 現在 180°", "อัตโนมัติ · ตอนนี้ 180°", "Oto · Kini 180°", "自動跟隨 · 當前 180°")
                                           : ZVP_TR("自动跟随 · 当前正向", "Auto · Now Normal", "Tự động · Thường", "自動追従 · 現在 正立", "อัตโนมัติ · ตอนนี้ปกติ", "Oto · Kini Normal", "自動跟隨 · 當前正向"))
                                    : ZVP_TR("锁定正向不翻转", "Keep Normal", "Giữ nguyên", "正立固定 (反転なし)", "ล็อกแนวปกติ", "Tetap Normal", "鎖定正向不翻轉"));

#if ZVP_FEAT_WIFI5G
    bool wifi_on = rt->wifi.enabled;
    bool wifi_active = wifi_on && (rt->wifi.state == ZVP_PATCH_ACTIVE);
    bool wifi_ready = wifi_on && rt->wifi.armed_only;
    zvp_ui_set_m1_card_active(s_sys.card_wifi, wifi_on);
    zvp_ui_set_m1_badge(s_sys.badge_wifi, s_sys.lbl_wifi_badge,
                        wifi_active ? ZVP_TR("已激活", "Active", "Đã kích", "有効", "ทำงาน", "Aktif", "已啟用")
                                    : (wifi_ready ? ZVP_TR("已就绪", "Ready", "Sẵn sàng", "待機", "พร้อม", "Siap", "已就緒")
                                                  : (wifi_on ? ZVP_TR("等待中", "Wait", "Đang chờ", "待機中", "รอ", "Tunggu", "等待中")
                                                             : ZVP_TR("已关闭", "OFF", "Tắt", "無効", "ปิด", "OFF", "已關閉"))),
                        wifi_active ? ZVP_UI_TONE_GREEN
                                    : (wifi_on ? ZVP_UI_TONE_AMBER : ZVP_UI_TONE_NEUTRAL));
    zvp_ui_set_label_if_changed(s_sys.lbl_wifi_desc,
                                wifi_active
                                    ? ZVP_TR("中国区 5GHz (XR76/143) 已激活", "CN 5GHz Active", "Đã bật 5GHz", "中国 5GHz (XR76/143) 有効", "เปิด 5GHz จีนแล้ว", "CN 5GHz Aktif", "中國區 5GHz (XR76/143) 已啟用")
                                    : (wifi_ready
                                           ? ZVP_TR("按需激活 · 启用 Wi-Fi 时生效", "Starts when Wi-Fi is used", "Bật khi dùng Wi-Fi", "Wi-Fi 起動時に自動有効化", "เปิดอัตโนมัติเมื่อใช้ Wi-Fi", "Aktif saat Wi-Fi dipakai", "按需啟用 · 啟用 Wi-Fi 時生效")
                                           : (wifi_on
                                                  ? ZVP_TR("等待网络服务加载后激活", "Waiting for NetService", "Đang chờ NetService", "NetService 読込待機中", "รอโหลด NetService", "Menunggu NetService", "等待網路服務載入後啟用")
                                                  : ZVP_TR("待机 (使用原厂 2.4GHz)", "Standby (Stock 2.4G)", "Chờ (2.4G gốc)", "待機 (純正 2.4GHz)", "รอใช้งาน (2.4G เดิม)", "Siaga (2.4G Bawaan)", "待機 (使用原廠 2.4GHz)"))));
#endif

    /* C1 按键唤醒（由操控页迁入） */
    {
        bool c1_excl = (rt->input.c1_mode == ZVP_C1_MODE_SHORT_EXCLUSIVE);
        zvp_ui_set_m1_card_active(s_sys.card_c1, c1_excl);
        zvp_ui_set_m1_badge(s_sys.badge_c1, s_sys.lbl_c1_badge,
                            c1_excl ? ZVP_TR("短按独占", "Short Tap", "Nhấn ngắn", "短押し専有", "กดสั้น", "Tekan Singkat", "短按獨佔")
                                    : ZVP_TR("长按 1s", "Hold 1s", "Giữ 1s", "1秒長押し", "กดค้าง 1 วิ", "Tahan 1d", "長按 1s"),
                            c1_excl ? ZVP_UI_TONE_GREEN : ZVP_UI_TONE_NEUTRAL);
        zvp_ui_set_label_if_changed(s_sys.lbl_c1_desc,
                                    c1_excl ? ZVP_TR("短按独占开关", "Short Tap Exclusive", "Nhấn ngắn độc quyền", "短押し専有スイッチ", "สวิตช์กดสั้น", "Sakelar Tekan Singkat", "短按獨佔開關")
                                            : ZVP_TR("长按 1s 呼出菜单", "Hold 1s to open menu", "Giữ 1s mở menu", "1秒長押しでメニュー", "กดค้าง 1 วิเปิดเมนู", "Tahan 1d buka menu", "長按 1s 撥出選單"));
    }

#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
    /* Fn 键长按（由操控页迁入） */
    {
        bool fn_on = (rt->input.fn_long_mode != ZVP_FN_LONG_OFF);
        const char *fn_desc;
        if (rt->input.fn_long_mode == ZVP_FN_LONG_LUT) {
            fn_desc = ZVP_TR("长按打开滤镜", "Hold -> Filters", "Giữ -> Bộ lọc", "長押しでフィルタ", "กดค้างเปิดฟิลเตอร์", "Tahan -> Filter", "長按開啟濾鏡");
        } else if (rt->input.fn_long_mode == ZVP_FN_LONG_PALETTE) {
            fn_desc = ZVP_TR("长按打开调色盘", "Hold -> Color Pad", "Giữ -> Bảng màu", "長押しでパレット", "กดค้างเปิดพาเลตต์", "Tahan -> Palet", "長按開啟調色盤");
        } else {
            fn_desc = ZVP_TR("关闭长按 (原厂 Fn)", "OFF (Stock Fn)", "Tắt giữ (Fn gốc)", "長押し切 (純正 Fn)", "ปิดกดค้าง (Fn เดิม)", "OFF (Fn Asli)", "關閉長按 (原廠 Fn)");
        }
        zvp_ui_set_m1_card_active(s_sys.card_fn, fn_on);
        zvp_ui_set_m1_badge(s_sys.badge_fn, s_sys.lbl_fn_badge,
                            fn_on ? ZVP_TR("已开启", "ON", "Bật", "有効", "เปิด", "ON", "已開啟")
                                  : ZVP_TR("已关闭", "OFF", "Tắt", "無効", "ปิด", "OFF", "已關閉"),
                            fn_on ? ZVP_UI_TONE_GREEN : ZVP_UI_TONE_NEUTRAL);
        zvp_ui_set_label_if_changed(s_sys.lbl_fn_desc, fn_desc);
    }
#endif

#if ZVP_FEAT_WIFI_SHELL
    if (s_sys.card_wshell) {
        char ws_buf[96];
        zvp_wifi_shell_format_status(&rt->wifi_shell, ws_buf, sizeof(ws_buf));
        zvp_ui_tone_t ws_tone = ZVP_UI_TONE_NEUTRAL;
        if (rt->wifi_shell.enabled) {
            ws_tone = (rt->wifi_shell.state == ZVP_WS_STATE_LISTENING)
                          ? ZVP_UI_TONE_GREEN
                          : ((rt->wifi_shell.state == ZVP_WS_STATE_ERROR) ? ZVP_UI_TONE_RED : ZVP_UI_TONE_AMBER);
        }
        zvp_ui_set_m1_card_active(s_sys.card_wshell, rt->wifi_shell.enabled);
        zvp_ui_set_m1_badge(s_sys.badge_wshell, s_sys.lbl_wshell_badge,
                            rt->wifi_shell.enabled ? ZVP_TR("已开启", "ON", "Bật", "有効", "เปิด", "ON", "已開啟")
                                                   : ZVP_TR("已关闭", "OFF", "Tắt", "無効", "ปิด", "OFF", "已關閉"),
                            ws_tone);
        zvp_ui_set_label_if_changed(s_sys.lbl_wshell_desc, ws_buf);
    }
#endif

    if (rt->rec.phase == ZVP_REC_ARMED) {
        lv_obj_set_style_bg_color(s_sys.btn_recovery, ZVP_COLOR_TONE_RED_BG, 0);
        lv_obj_set_style_border_color(s_sys.btn_recovery, ZVP_COLOR_DANGER_RED, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_title, ZVP_COLOR_DANGER_RED, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_status, ZVP_COLOR_WHITE, 0);
        zvp_ui_set_label_if_changed(s_sys.lbl_rec_status,
                                    ZVP_TR("再次点击 / 按 OK 立即重置全部插件设置！",
                                           "Tap / Press OK again to RESET all settings!",
                                           "Nhấn OK lần nữa để ĐẶT LẠI!",
                                           "再度タップ / OK で全設定を初期化！",
                                           "แตะหรือกด OK อีกครั้งเพื่อรีเซ็ตทั้งหมด!", "Ketuk / Tekan OK lagi untuk RESET semua!", "再次點選 / 按 OK 立即重置全部外掛設定！"));
    } else if (rt->rec.phase == ZVP_REC_DONE) {
        lv_obj_set_style_bg_color(s_sys.btn_recovery, ZVP_COLOR_TONE_GREEN_BG, 0);
        lv_obj_set_style_border_color(s_sys.btn_recovery, ZVP_COLOR_EDIT_GREEN, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_title, ZVP_COLOR_EDIT_GREEN, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_status, ZVP_COLOR_WHITE, 0);
        zvp_ui_set_label_if_changed(s_sys.lbl_rec_status,
                                    ZVP_TR("已复位至出厂默认，建议重启相机生效",
                                           "Reset complete. Reboot camera to apply.",
                                           "Đã đặt lại. Hãy khởi động lại.",
                                           "初期化完了。再起動して反映してください",
                                           "รีเซ็ตเสร็จสิ้น กรุณารีสตาร์ทกล้อง", "Reset selesai. Reboot kamera untuk menerapkan.", "已復位至出廠預設，建議重啟相機生效"));
    } else {
        lv_obj_set_style_bg_color(s_sys.btn_recovery, ZVP_COLOR_M1_CARD, 0);
        lv_obj_set_style_border_color(s_sys.btn_recovery, ZVP_COLOR_M1_BORDER, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_title, ZVP_COLOR_WHITE, 0);
        lv_obj_set_style_text_color(s_sys.lbl_rec_status, ZVP_COLOR_TEXT_SUB, 0);
        zvp_ui_set_label_if_changed(s_sys.lbl_rec_status,
                                    ZVP_TR("待命 (清除 prefs / Wi-Fi 5G / 拨杆映射，保留 SD 卡滤镜包)",
                                           "Ready (Clears prefs, Wi-Fi & keys; keeps SD LUTs)",
                                           "Chờ (Xóa cấu hình, giữ LUT trên thẻ)",
                                           "待機 (設定・Wi-Fi・キーを初期化、SD LUTは保持)",
                                           "พร้อม (ล้างตั้งค่า/Wi-Fi/ปุ่ม คง LUT บน SD)", "Siap (Hapus prefs, Wi-Fi & tombol; LUT SD aman)", "待命 (清除 prefs / Wi-Fi 5G / 撥杆對映，保留 SD 卡濾鏡包)"));
    }
}

static lv_obj_t *system_initial_focus(void)
{
    return s_sys.card_flip;
}

static bool system_on_key(zvp_ui_t *ui, zvp_runtime_t *rt, uint32_t act_mask)
{
    lv_obj_t *cur = ui->focused_obj;

    /* 焦点链：屏幕翻转 ↔ 5GHz Wi-Fi → C1 按键唤醒 ↔ Fn 键长按 → 安全复位 */
    if (cur == s_sys.card_flip) {
        if (act_mask & (ZVP_ACT_NAV_UP | ZVP_ACT_DIAL_PREV)) zvp_ui_shell_focus_active_tab(ui);
#if ZVP_FEAT_WIFI5G
        else if (act_mask & (ZVP_ACT_NAV_RIGHT | ZVP_ACT_DIAL_NEXT)) zvp_ui_set_focus_obj(ui, s_sys.card_wifi);
        else if (act_mask & ZVP_ACT_NAV_DOWN) zvp_ui_set_focus_obj(ui, s_sys.card_c1);
#else
        else if (act_mask & (ZVP_ACT_NAV_DOWN | ZVP_ACT_DIAL_NEXT)) zvp_ui_set_focus_obj(ui, s_sys.card_c1);
#endif
        else if (act_mask & ZVP_ACT_NAV_ENTER) trigger_auto_flip_toggle(rt, "key");
        return true;
    }
#if ZVP_FEAT_WIFI5G
    if (cur == s_sys.card_wifi) {
        if (act_mask & ZVP_ACT_NAV_UP) zvp_ui_shell_focus_active_tab(ui);
        else if (act_mask & (ZVP_ACT_NAV_LEFT | ZVP_ACT_DIAL_PREV)) zvp_ui_set_focus_obj(ui, s_sys.card_flip);
        else if (act_mask & (ZVP_ACT_NAV_DOWN | ZVP_ACT_DIAL_NEXT)) zvp_ui_set_focus_obj(ui, s_sys.card_c1);
        else if (act_mask & ZVP_ACT_NAV_ENTER) trigger_wifi5g_toggle(rt, "key");
        return true;
    }
#endif
    if (cur == s_sys.card_c1) {
        if (act_mask & (ZVP_ACT_NAV_UP | ZVP_ACT_DIAL_PREV)) {
#if ZVP_FEAT_WIFI5G
            zvp_ui_set_focus_obj(ui, s_sys.card_wifi);
#else
            zvp_ui_set_focus_obj(ui, s_sys.card_flip);
#endif
        }
#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
        else if (act_mask & (ZVP_ACT_NAV_RIGHT | ZVP_ACT_DIAL_NEXT)) zvp_ui_set_focus_obj(ui, s_sys.card_fn);
        else if (act_mask & ZVP_ACT_NAV_DOWN) zvp_ui_set_focus_obj(ui, s_sys.btn_recovery);
#else
        else if (act_mask & (ZVP_ACT_NAV_DOWN | ZVP_ACT_DIAL_NEXT)) zvp_ui_set_focus_obj(ui, s_sys.btn_recovery);
#endif
        else if (act_mask & ZVP_ACT_NAV_ENTER) trigger_c1_mode_toggle(rt, "key");
        return true;
    }
#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
    if (cur == s_sys.card_fn) {
        if (act_mask & (ZVP_ACT_NAV_UP | ZVP_ACT_DIAL_PREV)) zvp_ui_set_focus_obj(ui, s_sys.card_c1);
        else if (act_mask & (ZVP_ACT_NAV_LEFT | ZVP_ACT_NAV_DOWN | ZVP_ACT_DIAL_NEXT))
            zvp_ui_set_focus_obj(ui, s_sys.btn_recovery);
        else if (act_mask & ZVP_ACT_NAV_ENTER) trigger_fn_long_cycle(rt, 1, "key");
        return true;
    }
#endif
    if (cur == s_sys.btn_recovery) {
        if (act_mask & (ZVP_ACT_NAV_UP | ZVP_ACT_DIAL_PREV)) {
#if ZVP_FEAT_PALETTE || ZVP_FEAT_LUT
            zvp_ui_set_focus_obj(ui, s_sys.card_fn);
#else
            zvp_ui_set_focus_obj(ui, s_sys.card_c1);
#endif
        }
        else if (act_mask & ZVP_ACT_NAV_ENTER) trigger_recovery(rt, "key");
        return true;
    }
    return false;
}

const zvp_ui_page_ops_t g_zvp_ui_page_system = {
    .build             = system_build,
    .build_layers      = NULL,
    .refresh           = system_refresh,
    .sync_overlay      = NULL,
    .get_initial_focus = system_initial_focus,
    .on_key            = system_on_key,
    .handle_modal_key  = NULL,
    .on_leave          = NULL,
    .reset_state       = NULL,
};
