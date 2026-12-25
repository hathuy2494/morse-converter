# Morse Converter

Morse Converter tự động chuyển đổi giữa văn bản và mã Morse trong file.

```mermaid
flowchart TD
    A["Input · File cần đọc và tên file để lưu kết quả"] --> B{"Process · Nội dung file là gì?"}
    B -->|Văn bản| C["Mã hóa thành Morse"]
    B -->|Morse| D["Giải mã thành văn bản"]
    C --> E["Output · File chứa bản dịch"]
    D --> E
```

| File bạn cung cấp | File chương trình tạo |
|---|---|
| Văn bản chứa `SOS 01` | Mã Morse `... --- ... / ----- .----` |
| Mã Morse `... --- ... / ----- .----` | Văn bản `sos 01` |

## Quy tắc chuyển đổi

- Trong mã Morse, dấu cách ngăn các ký tự và dấu / ngăn các từ. Khi dịch về văn bản, chữ cái được viết thường.
- Dùng hai tên file khác nhau để tránh mất dữ liệu. Nếu file đích đã tồn tại, nhập `y` để ghi đè hoặc `n` để giữ file cũ.
- Nếu toàn bộ file chỉ chứa `.`, `-`, `/` và ký tự trắng, chương trình sẽ giải mã Morse. Ví dụ, file chỉ chứa `...` cho kết quả `s`.
- Với văn bản, chương trình hỗ trợ chữ cái tiếng Anh, chữ số và các dấu `.`, `,`, `?`, `:`, `-`. Hãy dùng văn bản ASCII. Chương trình báo số dòng và bỏ qua ký tự ngoài bảng mã.
- Khi giải mã, cụm tám dấu chấm `........` cho ra `#`. Cụm mã sai được thay bằng `*` và chương trình báo số dòng.
- Chương trình giữ các dòng riêng biệt và gộp khoảng trắng giữa các từ.

## Các bước chạy chương trình

Tải [morse.exe](https://github.com/hathuy2494/morse-converter/raw/main/morse.exe) về máy Windows rồi làm theo các bước dưới đây.

1. **Chuẩn bị file cần đọc.** Trong thư mục chứa `morse.exe`, dùng Notepad tạo file `input.txt` chứa dòng `SOS 01` rồi lưu lại. Nếu đã có file Morse, bạn cũng có thể dùng file đó.
2. **Mở cửa sổ nhập lệnh.** Trong File Explorer, mở thư mục chứa `morse.exe`, gõ `powershell` vào thanh địa chỉ rồi nhấn Enter.
3. **Chọn nơi lưu kết quả.** Gõ lệnh dưới đây rồi nhấn Enter. Tên thứ nhất là file cần đọc. Tên thứ hai là tên bạn chọn để lưu kết quả. Chương trình tự tạo `code.txt` nếu file này chưa có.

   ```powershell
   .\morse.exe input.txt code.txt
   ```

   Nếu chương trình hỏi có ghi đè không, nhập `n` để giữ file cũ hoặc `y` để thay nội dung, rồi nhấn Enter.

4. **Xem kết quả.** Mở `code.txt` bằng Notepad. Với ví dụ trên, bạn sẽ thấy `... --- ... / ----- .----`. Khi dịch thành công, chương trình ghi kết quả vào file và màn hình trở về dấu nhắc lệnh.

5. **Dịch ngược khi cần.** Dùng `code.txt` làm file cần đọc và chọn tên mới để lưu văn bản. Sau khi chạy lệnh sau, mở `output.txt` để xem chữ `sos 01`.

   ```powershell
   .\morse.exe code.txt output.txt
   ```

## Đọc mã nguồn

Trong [morse.c](morse.c), hàm `main` kiểm tra tham số, mở file và gọi `nhanDangTep` để chọn chiều chuyển đổi. Hai hàm `maHoaVanBan` và `giaiMaMorse` dùng chung bảng `bangMorse` để tra cứu từng ký tự.

Xem [lưu đồ xử lý](Flowchart_Morse.md) để theo dõi các bước từ lúc nhập lệnh đến khi ghi file.
