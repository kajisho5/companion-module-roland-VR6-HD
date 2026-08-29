// 本体(受信機)3Dプリント用ケース
// OpenSCAD (https://openscad.org/) で開き、Render(F6) -> Export as STL でSTL書き出し可能
// 上下2分割。前面にUSB Type-A x4、背面にRJ45(RS-485) x2 + DC電源、
// 上面にDIPスイッチ窓 x2 を配置。

// ---- パラメータ(mm) ----
body_length = 140;
body_width  = 100;
body_height = 32;
wall        = 2.5;
corner_radius = 5;

usb_hole_w = 13;
usb_hole_h = 7;
usb_count  = 4;
usb_spacing = 30;

rj45_hole_w = 16;
rj45_hole_h = 14;

dc_hole_d = 8;

dip_window_w = 14;
dip_window_h = 8;

standoff_d = 6;
standoff_h = 6;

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

module usb_front_cutouts() {
    // 前面(y=0)に4ポート分の開口。PC1〜PC4に対応。
    for (i = [0 : usb_count - 1]) {
        x = body_length/2 - (usb_count - 1) * usb_spacing/2 + i * usb_spacing;
        translate([x, wall, body_height/2])
            cube([usb_hole_w, wall * 3, usb_hole_h], center = true);
    }
}

module rear_cutouts() {
    // 背面(y=body_width)にRJ45(RS-485 IN/OUT) x2 + DC電源ジャック
    translate([body_length/2 - 30, body_width - wall, body_height/2])
        cube([rj45_hole_w, wall * 3, rj45_hole_h], center = true);
    translate([body_length/2 + 10, body_width - wall, body_height/2])
        cube([rj45_hole_w, wall * 3, rj45_hole_h], center = true);
    translate([body_length/2 + 40, body_width - wall, body_height/2])
        rotate([90, 0, 0])
            cylinder(h = wall * 3, d = dc_hole_d, center = true);
}

module dip_windows_top() {
    // 上面にチャンネル用DIP・ポート有効/無効用DIPの2つの窓
    translate([body_length/2 - 20, body_width/2, body_height])
        cube([dip_window_w, dip_window_h, wall * 3], center = true);
    translate([body_length/2 + 20, body_width/2, body_height])
        cube([dip_window_w, dip_window_h, wall * 3], center = true);
}

module mounting_standoffs() {
    for (x = [10, body_length - 10])
        for (y = [10, body_width - 10])
            translate([x, y, 0])
                cylinder(h = standoff_h, d = standoff_d);
}

module top_shell() {
    difference() {
        shell(body_length, body_width, body_height * 0.5, wall, corner_radius);
        dip_windows_top();
    }
}

module bottom_shell() {
    union() {
        difference() {
            shell(body_length, body_width, body_height * 0.5, wall, corner_radius);
            usb_front_cutouts();
            rear_cutouts();
        }
        mounting_standoffs();
    }
}

// ---- レイアウト(印刷時は上下を分離して並べる) ----
translate([0, 0, 0])
    bottom_shell();

translate([0, body_width + 20, 0])
    top_shell();
