/*
 * KOS_INIT_ROMDISK サンプル
 *
 * romdisk/ ディレクトリの内容を romdisk.img にまとめ、ELF に埋め込みます。
 * KOS_INIT_ROMDISK(romdisk_data) を指定すると、起動時に /rd へ
 * 自動マウントされ、通常のファイル API で読み出せます。
 */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <dirent.h>

/* Makefile の bin2c が生成するシンボル (romdisk.img の中身) */
extern const unsigned char romdisk_data[];

KOS_INIT_FLAGS(INIT_DEFAULT);
KOS_INIT_ROMDISK(romdisk_data);

#define MARGIN_X 24
static int cur_y = 24;

/* 画面に 1 行描画し、dc-tool/シリアル向けにも出力する */
static void print_line(const char *s) {
    printf("%s\n", s);
    if(cur_y + BFONT_HEIGHT > 480)
        return;
    bfont_draw_str(vram_s + cur_y * 640 + MARGIN_X, 640, true, s);
    cur_y += BFONT_HEIGHT;
}

/* /rd 内のファイルを読んで行単位で表示する */
static void show_file(const char *path) {
    char line[128];
    FILE *fp = fopen(path, "r");

    snprintf(line, sizeof(line), "--- %s ---", path);
    print_line(line);

    if(!fp) {
        print_line("  (open failed)");
        return;
    }

    while(fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        print_line(line);
    }
    fclose(fp);
}

/* ディレクトリの一覧を表示する */
static void list_dir(const char *path) {
    char line[128];
    DIR *d = opendir(path);
    struct dirent *e;

    snprintf(line, sizeof(line), "--- ls %s ---", path);
    print_line(line);

    if(!d) {
        print_line("  (opendir failed)");
        return;
    }

    while((e = readdir(d)) != NULL) {
        snprintf(line, sizeof(line), "  %s%s", e->d_name,
                 e->d_type == DT_DIR ? "/" : "");
        print_line(line);
    }
    closedir(d);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;

    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 64);
    bfont_set_foreground_color(0xFFFFFFFF);
    bfont_set_background_color(0xFF000040);

    print_line("KOS_INIT_ROMDISK sample");
    print_line("");

    list_dir("/rd");
    show_file("/rd/hello.txt");
    show_file("/rd/data/info.txt");

    print_line("");
    print_line("Press START to exit.");

    /* START ボタンが押されるまで待つ */
    for(;;) {
        maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
        if(cont) {
            cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
            if(st && (st->buttons & CONT_START))
                break;
        }
        thd_sleep(16);
    }

    return 0;
}
