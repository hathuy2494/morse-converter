# Lưu đồ chương trình Morse

```mermaid
flowchart TD
    start([Bắt đầu chương trình]) --> names{"Có đúng hai tên file?<br/>File cần đọc và file lưu kết quả"}
    names -->|Đúng| open[ Mở file đầu vào ]
    names -->|Sai| usage["Hiện cú pháp lệnh<br/>Kết thúc do lỗi"]
    open --> ready{Mở được file đầu vào?}
    ready -->|Đúng| scan["Kiểm tra ký tự trong cả file<br/>Quay về đầu file để dịch"]
    ready -->|Sai| fail["Báo lỗi mở file<br/>Kết thúc"]
    scan --> read{Đọc file thành công?}
    read -->|Đúng| output["Chuẩn bị file kết quả<br/>Nếu đã có, hỏi trước khi ghi đè"]
    read -->|Sai| closeIn["Đóng file đầu vào<br/>Kết thúc do lỗi"]
    output --> writable{Mở được file để ghi?}
    writable -->|Đúng| kind{"Chỉ có . - / và khoảng trắng?"}
    writable -->|Sai| cancel["Đóng file đầu vào và dừng<br/>Báo lỗi nếu mở file thất bại"]
    kind -->|Đúng| decode["Morse → Văn bản<br/>Đọc từng cụm, kể cả cụm cuối"]
    kind -->|Sai| encode["Văn bản → Morse<br/>Đọc từng ký tự"]
    decode --> lookup["Tra mã, tám dấu chấm cho #<br/>Cụm sai → ghi * và báo lỗi"]
    encode --> find["Tìm mã cho từng ký tự<br/>Bỏ qua ký tự sai và báo lỗi"]
    lookup --> letters["Ghi ký tự vào file kết quả<br/>Đọc tiếp đến hết file hoặc khi lỗi"]
    find --> codes["Ghi mã hợp lệ vào file kết quả<br/>Đọc tiếp đến hết file hoặc khi lỗi"]
    letters --> finish(["Đóng cả hai file và kết thúc"])
    codes --> finish
    classDef process fill:#e1f2ef,stroke:#38516a,color:#132e44
    classDef choice fill:#fff3d5,stroke:#38516a,color:#132e44
    class open,scan,output,decode,encode,lookup,find,letters,codes,start,finish process
    class names,ready,read,writable,kind choice
```

## Đối chiếu với mã nguồn

| Hàm | Quy tắc xử lý |
|---|---|
| [nhanDangTep](morse.c#L35) | Mặc định là MORSE. Gặp ký tự ngoài nhóm `.`, `-`, `/` và khoảng trắng thì chọn VAN_BAN cho cả file. |
| [chuanBiTepRa](morse.c#L49) | Nếu file đã tồn tại, chỉ mở để ghi khi nhận `y`. |
| [maHoaVanBan](morse.c#L85) | Đổi chữ hoa thành chữ thường trước khi tra mã. Dùng dấu cách giữa các mã và ` / ` giữa các từ. |
| [giaiMaMorse](morse.c#L111) | Dịch cụm đang đọc trước khi xử lý dấu phân cách hoặc cuối file. Dấu `/` ngăn hai từ. Tám dấu chấm cho ra `#`. |

Cả hai nhánh giữ nguyên vị trí xuống dòng. Khi gặp ký tự hoặc cụm mã sai, chương trình báo lỗi rồi tiếp tục đọc.
