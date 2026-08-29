// クリッカー(送信機)3Dプリント用ケース
// OpenSCAD (https://openscad.org/) で開き、Render(F6) -> Export as STL でSTL書き出し可能
// 上下2分割のスナップフィット構造。ボタン穴・DIPスイッチ窓・LED窓・電池蓋を含む。

// ---- パラメータ(mm) ----
body_length   = 120;
body_width    = 48;
body_height   = 22;
wall          = 2.0;
corner_radius = 6;

button_hole_d   = 10;   // タクトスイッチ用穴径
button_spacing  = 22;
dip_window_w    = 14;   // 4bit DIPスイッチ窓
dip_window_h    = 8;
led_hole_d      = 3;

battery_box_l = 60;  // 単3電池2本ボックス収容スペース
battery_box_w = 30;
battery_box_h = 16;

snap_clip_w = 3;
snap_clip_h = 1.5;

$fn = 48;

module rounded_box(l, w, h, r) {
    hull() {
        for (x = [r, l - r])
            for (y = [r, w - r])
                translate([x, y, 0])
                    cylinder(h = h, r = r);
    }
}

module shell(l, w, h, wallThickness, r) {
    difference() {
        rounded_box(l, w, h, r);
        translate([wallThickness, wallThickness, wallThickness])
            rounded_box(l - 2 * wallThickness, w - 2 * wallThickness, h, max(r - wallThickness, 0.1));
    }
}

module button_holes() {
    // 上面に4つのボタン穴(NEXT/PREV/BLACK/GO)を等間隔配置
    for (i = [0 : 3])
        translate([body_length/2 - 1.5*button_spacing + i*button_spacing, body_width/2, body_height])
            cylinder(h = wall * 3, d = button_hole_d, center = true);
}

module dip_window() {
    translate([body_length - 22, body_width/2, body_height])
        cube([dip_window_w, dip_window_h, wall * 3], center = true);
}

module led_windows() {
    translate([16, body_width/2 - 6, body_height])
        cylinder(h = wall * 3, d = led_hole_d, center = true);
    translate([16, body_width/2 + 6, body_height])
        cylinder(h = wall * 3, d = led_hole_d, center = true);
}

module battery_hatch_cutout() {
    // 底面に電池交換用の開口(別途スライド蓋を用意する想定。ここでは開口のみモデル化)
    translate([body_length - battery_box_l/2 - 8, body_width/2, -wall])
        cube([battery_box_l, battery_box_w, wall * 3], center = true);
}

module top_shell() {
    difference() {
        shell(body_length, body_width, body_height * 0.55, wall, corner_radius);
        button_holes();
        dip_window();
        led_windows();
    }
}

module bottom_shell() {
    difference() {
        shell(body_length, body_width, body_height * 0.55, wall, corner_radius);
        battery_hatch_cutout();
    }
}

// ---- レイアウト(印刷時は上下を分離して並べる) ----
translate([0, 0, 0])
    bottom_shell();

translate([0, body_width + 15, 0])
    top_shell();
