# Luồng thực thi morse.c

```mermaid
flowchart TD
    A(["main(argc, argv)"]) --> B{"argc == 3?"}
    B -->|Không| U["fprintf(stderr, Usage)"] --> F([EXIT_FAILURE])
    B -->|Có| C["vao = moTepVao(argv[1])<br/>fopen: rb"]
    C -->|NULL| V["Báo lỗi mở file"] --> F
    C -->|Thành công| D["nhanDangTep(vao)<br/>loai = MORSE"]
    D --> R["c = fgetc(vao)"]
    R -->|EOF| W["Kiểm tra ferror và fseek về đầu file"]
    R -->|Khác EOF| T{"c là . - / hoặc isspace(c)?"}
    T -->|Có| R
    T -->|Không| L["loai = VAN_BAN"] --> W
    W -->|Lỗi| H["fclose(vao)"] --> F
    W -->|Thành công| P["chuanBiTepRa(argv[2], &huy)<br/>huy = 0"]
    P --> Q{"stat trả về 0?"}
    Q -->|Có| Y{"In cảnh báo và đọc bằng fgets<br/>Câu trả lời là y?"}
    Y -->|Không| N["huy = 1<br/>fclose(vao)"] --> S([EXIT_SUCCESS])
    Y -->|Có| O["ra = fopen(argv[2], w)"]
    Q -->|Không| O
    O -->|NULL| E["Báo lỗi mở file"] --> H
    O -->|Thành công| K{"loai == MORSE?"}
    K -->|Không| M["maHoaVanBan(vao, ra)<br/>dong = 1, daGhi = sangTu = 0"]
    M --> M1["c = fgetc(vao)"]
    M1 -->|EOF| M2["Trả !ferror(vao)"]
    M1 -->|Xuống dòng| M3["Ghi xuống dòng, tăng dong<br/>daGhi = sangTu = 0"] --> M1
    M1 -->|Khoảng trắng khác| M4["sangTu = daGhi"] --> M1
    M1 -->|Còn lại| M5["ma = doiKyTuSangMorse(tolower(c))<br/>Tra bangMorse theo kyTu"]
    M5 -->|NULL| M6["Báo ký tự sai và dong"] --> M1
    M5 -->|Có mã| M7["Nếu daGhi, ghi dấu cách hoặc / theo sangTu<br/>Ghi ma, đặt daGhi = 1, sangTu = 0"] --> M1
    K -->|Có| G["giaiMaMorse(vao, ra)<br/>Khởi tạo cum rỗng, thanhCong = 0"]
    G --> G1["c = fgetc(vao)"]
    G1 -->|Lỗi đọc| G9["free(cum) và trả thanhCong"]
    G1 -->|Chấm hoặc gạch| G2["Tăng vùng nhớ nếu cần<br/>cum[dai++] = c"] --> G1
    G1 -->|Còn lại kể cả EOF| G3{"dai > 0?"}
    G3 -->|Có| G4["Kết thúc chuỗi cum<br/>kyTu = doiMorseSangKyTu(cum)<br/>Tám chấm trả #, còn lại tra bangMorse"]
    G4 -->|EOF| G5["Báo cụm sai và dong<br/>kyTu = *"] --> G6
    G4 -->|Tìm thấy| G6["Nếu sangTu, ghi dấu cách<br/>Ghi kyTu, đặt dai = sangTu = 0, daGhi = 1"]
    G6 --> G7{"Giá trị c"}
    G3 -->|Không| G7
    G7 -->|EOF| G8["thanhCong = 1"] --> G9
    G7 -->|Dấu /| G10["sangTu = daGhi"] --> G1
    G7 -->|Xuống dòng| G11["Ghi xuống dòng, tăng dong<br/>daGhi = sangTu = 0"] --> G1
    G7 -->|Khoảng trắng khác| G1
    M3 & M7 -->|Lỗi ghi| M0["Trả 0"]
    G2 & G6 & G11 -->|Lỗi cấp phát hoặc ghi| G9
    M0 & M2 & G9 --> Z["main nhận thanhCong<br/>Nếu fclose(ra) lỗi, đặt thanhCong = 0<br/>fclose(vao)"]
    Z -->|thanhCong khác 0| S
    Z -->|thanhCong bằng 0| F
```
