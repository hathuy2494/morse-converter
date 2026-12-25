#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    char kyTu;
    const char *ma;
} CapMorse;

static const CapMorse bangMorse[] = {
    {'a', ".-"}, {'b', "-..."}, {'c', "-.-."}, {'d', "-.."}, {'e', "."},
    {'f', "..-."}, {'g', "--."}, {'h', "...."}, {'i', ".."}, {'j', ".---"},
    {'k', "-.-"}, {'l', ".-.."}, {'m', "--"}, {'n', "-."}, {'o', "---"},
    {'p', ".--."}, {'q', "--.-"}, {'r', ".-."}, {'s', "..."}, {'t', "-"},
    {'u', "..-"}, {'v', "...-"}, {'w', ".--"}, {'x', "-..-"}, {'y', "-.--"},
    {'z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'.', ".-.-.-"},
    {',', "--..--"}, {'?', "..--.."}, {':', "---..."}, {'-', "-....-"}
};
static const size_t soCap = sizeof bangMorse / sizeof bangMorse[0];
typedef enum { VAN_BAN, MORSE, LOI_DOC } LoaiTep;

/* Mở tên file cần đọc. Trả file đã mở hoặc NULL và báo tên file lỗi. */
static FILE *moTepVao(const char *ten) {
    FILE *tep = fopen(ten, "rb");
    if (!tep) fprintf(stderr, "Error: %s could not be opened.\n", ten);
    return tep;
}

/* Nhận file nguồn, trả loại nội dung và đưa vị trí đọc về đầu file. */
static LoaiTep nhanDangTep(FILE *vao) {
    LoaiTep loai = MORSE;
    int c;
    while ((c = fgetc(vao)) != EOF) {
        if (c != '.' && c != '-' && c != '/' && !isspace(c)) {
            loai = VAN_BAN;
            break;
        }
    }
    if (ferror(vao) || fseek(vao, 0, SEEK_SET) != 0) return LOI_DOC;
    return loai;
}

/* Nhận tên file kết quả. Trả file ghi hoặc NULL; huy cho biết người dùng từ chối. */
static FILE *chuanBiTepRa(const char *ten, int *huy) {
    struct stat thongTin;
    *huy = 0;
    if (stat(ten, &thongTin) == 0) {
        char traLoi[8];
        printf("Warning: %s already exists. Do you wish to overwrite (y,n)?", ten);
        fflush(stdout);
        if (!fgets(traLoi, sizeof traLoi, stdin) ||
            (strcmp(traLoi, "y\n") != 0 && strcmp(traLoi, "y") != 0)) {
            *huy = 1;
            return NULL;
        }
    }
    FILE *tep = fopen(ten, "w");
    if (!tep) fprintf(stderr, "Error: %s could not be opened.\n", ten);
    return tep;
}

/* Nhận ký tự đã đổi về chữ thường. Trả mã trong bảng hoặc NULL. */
static const char *doiKyTuSangMorse(int c) {
    for (size_t i = 0; i < soCap; ++i) {
        if (bangMorse[i].kyTu == c) return bangMorse[i].ma;
    }
    return NULL;
}

/* Nhận một cụm trọn vẹn. Trả ký tự, kể cả # cho tám chấm, hoặc EOF nếu sai. */
static int doiMorseSangKyTu(const char *ma) {
    if (strcmp(ma, "........") == 0) return '#';
    for (size_t i = 0; i < soCap; ++i) {
        if (strcmp(bangMorse[i].ma, ma) == 0) return bangMorse[i].kyTu;
    }
    return EOF;
}

/* Đọc văn bản, ghi Morse và báo ký tự sai theo dòng. Trả 1 nếu đọc/ghi thành công. */
static int maHoaVanBan(FILE *vao, FILE *ra) {
    size_t dong = 1;
    int daGhi = 0, sangTu = 0, c;
    while ((c = fgetc(vao)) != EOF) {
        if (c == '\n') {
            if (fputc('\n', ra) == EOF) return 0;
            ++dong;
            daGhi = sangTu = 0;
        } else if (isspace(c)) {
            sangTu = daGhi;
        } else {
            const char *ma = doiKyTuSangMorse(tolower(c));
            if (!ma) {
                fprintf(stderr, "Error: Unrecognised character %c on line %zu.\n", c, dong);
                continue;
            }
            if (daGhi && fputs(sangTu ? " / " : " ", ra) == EOF) return 0;
            if (fputs(ma, ra) == EOF) return 0;
            daGhi = 1;
            sangTu = 0;
        }
    }
    return !ferror(vao);
}

/* Đọc từng cụm Morse và ghi văn bản. Trả 0 khi hết bộ nhớ hoặc đọc/ghi thất bại. */
static int giaiMaMorse(FILE *vao, FILE *ra) {
    size_t dong = 1, dai = 0, sucChua = 0;
    char *cum = NULL;
    int daGhi = 0, sangTu = 0, thanhCong = 0;
    for (;;) {
        int c = fgetc(vao);
        if (c == EOF && ferror(vao)) break;
        if (c == '.' || c == '-') {
            /* Chừa một vị trí cuối cho dấu kết thúc chuỗi. */
            if (dai + 1 >= sucChua) {
                if (sucChua > SIZE_MAX / 2) break;
                size_t moi = sucChua ? sucChua * 2 : 16;
                char *vungMoi = realloc(cum, moi);
                if (!vungMoi) break;
                cum = vungMoi;
                sucChua = moi;
            }
            cum[dai++] = (char)c;
            continue;
        }
        if (dai) {
            cum[dai] = '\0';
            int kyTu = doiMorseSangKyTu(cum);
            if (kyTu == EOF) {
                fprintf(stderr, "Error: Invalid Morse code %s on line %zu.\n", cum, dong);
                kyTu = '*';
            }
            if (sangTu && fputc(' ', ra) == EOF) break;
            if (fputc(kyTu, ra) == EOF) break;
            dai = 0;
            daGhi = 1;
            sangTu = 0;
        }
        if (c == EOF) {
            thanhCong = 1;
            break;
        }
        if (c == '/') sangTu = daGhi;
        if (c == '\n') {
            if (fputc('\n', ra) == EOF) break;
            ++dong;
            daGhi = sangTu = 0;
        }
    }
    free(cum);
    return thanhCong;
}

/* Nhận tên file đọc và tên file lưu. Điều phối và trả trạng thái cho hệ điều hành. */
int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: morse <input file> <output file>\n");
        return EXIT_FAILURE;
    }
    FILE *vao = moTepVao(argv[1]);
    if (!vao) return EXIT_FAILURE;
    LoaiTep loai = nhanDangTep(vao);
    if (loai == LOI_DOC) {
        fclose(vao);
        return EXIT_FAILURE;
    }
    int huy;
    FILE *ra = chuanBiTepRa(argv[2], &huy);
    if (!ra) {
        fclose(vao);
        return huy ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    int thanhCong = loai == MORSE ? giaiMaMorse(vao, ra) : maHoaVanBan(vao, ra);
    if (fclose(ra) != 0) thanhCong = 0;
    fclose(vao);
    return thanhCong ? EXIT_SUCCESS : EXIT_FAILURE;
}
