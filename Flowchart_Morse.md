# Lưu đồ chương trình Morse

![Luồng thực thi của morse.c](Flowchart_Morse.svg)

## Đối chiếu với mã nguồn

| Hàm | Quy tắc xử lý |
|---|---|
| [nhanDangTep](morse.c#L35) | Mặc định là MORSE. Gặp ký tự ngoài nhóm `.`, `-`, `/` và khoảng trắng thì chọn VAN_BAN cho cả file. |
| [chuanBiTepRa](morse.c#L49) | Nếu file đã tồn tại, chỉ mở để ghi khi nhận `y`. |
| [maHoaVanBan](morse.c#L85) | Đổi chữ hoa thành chữ thường trước khi tra mã. Dùng dấu cách giữa các mã và ` / ` giữa các từ. |
| [giaiMaMorse](morse.c#L111) | Dịch cụm đang đọc trước khi xử lý dấu phân cách hoặc cuối file. Dấu `/` ngăn hai từ. Tám dấu chấm cho ra `#`. |

Cả hai nhánh giữ nguyên vị trí xuống dòng. Khi gặp ký tự hoặc cụm mã sai, chương trình báo lỗi rồi tiếp tục đọc.
