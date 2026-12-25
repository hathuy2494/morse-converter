# Morse Converter

Chương trình dòng lệnh viết bằng C cho bài tập nhóm HW03 môn Kỹ thuật lập trình. Chương trình đọc một file, tự chọn chiều chuyển đổi giữa văn bản và mã Morse rồi ghi kết quả vào file bạn chỉ định.

## Chạy thử trên Windows

Bạn cần GCC hỗ trợ C11. Mở PowerShell trong thư mục chứa `morse.c` và biên dịch.

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic morse.c -o morse.exe
```

Tạo file văn bản, mã hóa rồi đọc kết quả.

```powershell
Set-Content input.txt 'SOS 01' -Encoding ascii
.\morse.exe input.txt code.txt
Get-Content code.txt
```

Kết quả trong `code.txt` là `... --- ... / ----- .----`. Dấu cách tách các ký tự, dấu `/` tách các từ.

Để giải mã, dùng file Morse làm đầu vào.

```powershell
.\morse.exe code.txt output.txt
Get-Content output.txt
```

Bạn sẽ thấy `sos 01` vì chương trình luôn giải mã chữ cái thành chữ thường.

## Quy tắc chuyển đổi

- Dùng hai tên file khác nhau để tránh mất dữ liệu. Nếu file đích đã tồn tại, nhập `y` để ghi đè hoặc `n` để giữ file cũ.
- Nếu toàn bộ file chỉ chứa `.`, `-`, `/` và ký tự trắng, chương trình sẽ giải mã Morse. Ví dụ, file chỉ chứa `...` cho kết quả `s`.
- Với văn bản, chương trình hỗ trợ chữ cái tiếng Anh, chữ số và các dấu `.`, `,`, `?`, `:`, `-`. Hãy dùng văn bản ASCII. Chương trình báo số dòng và bỏ qua ký tự ngoài bảng mã.
- Khi giải mã, cụm tám dấu chấm `........` cho ra `#`. Cụm mã sai được thay bằng `*` và chương trình báo số dòng.
- Chương trình giữ các dòng riêng biệt và gộp khoảng trắng giữa các từ.

## Đọc mã nguồn

Trong [morse.c](morse.c), hàm `main` kiểm tra tham số, mở file và gọi `nhanDangTep` để chọn chiều chuyển đổi. Hai hàm `maHoaVanBan` và `giaiMaMorse` dùng chung bảng `bangMorse` để tra cứu từng ký tự.

Xem [lưu đồ xử lý](Flowchart_Morse.md) để theo dõi các bước từ lúc nhập lệnh đến khi ghi file.
