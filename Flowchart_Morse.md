# Lưu đồ chuyển đổi giữa văn bản và mã Morse

## 1. Input – Process – Output

Ví dụ chạy chương trình với lệnh `morse myinput.dat conver.txt`.

| Giai đoạn | Chương trình xử lý thế nào? |
|---|---|
| **Input · Đầu vào** | File `myinput.dat` chứa `SOS`. Bạn chọn tên `conver.txt` để lưu kết quả. |
| **Process · Xử lý** | Chương trình kiểm tra cả file, nhận ra đây là văn bản và đổi từng chữ sang mã Morse. |
| **Output · Đầu ra** | File `conver.txt` chứa `... --- ...`. Nếu có lỗi, chương trình báo trên màn hình. |

## 2. Từ lúc gõ lệnh đến lúc có file kết quả

```mermaid
flowchart TD
    start([Chạy morse]) --> args{"Có đủ tên file cần đọc và tên file để lưu?"}
    args -->|Không| usage[Hiện cách dùng] --> stop([Kết thúc])
    args -->|Có| openFile{Mở được file cần đọc?}
    openFile -->|Không| error[Báo tên file không mở được] --> stop
    openFile -->|Có| scan[Kiểm tra nội dung cả file]
    scan --> exists{File kết quả đã tồn tại?}
    exists -->|Có| ask{Người dùng đồng ý ghi đè bằng y?}
    ask -->|Không| stop
    ask -->|Có| outputFile{Mở được file để ghi?}
    exists -->|Không| outputFile
    outputFile -->|Không| error
    outputFile -->|Có| typeFile{"File chỉ chứa chấm, gạch ngang,<br/>gạch chéo và khoảng trắng?"}
    typeFile -->|Không| encode["Văn bản → Morse<br/>Đổi từng ký tự thành mã"]
    typeFile -->|Có| decode["Morse → Văn bản<br/>Đổi từng cụm mã thành ký tự"]
    encode --> save[Ghi từng dòng vào file kết quả] --> stop
    decode --> save
```

| Chiều dịch | Cách xử lý |
|---|---|
| Văn bản → Morse | Dùng dấu cách giữa các mã và dấu / giữa các từ. Bỏ qua ký tự ngoài bảng và báo số dòng. |
| Morse → Văn bản | Dùng chữ thường và dấu cách giữa các từ. Đổi `........` thành `#`. Với cụm sai, ghi `*` và báo số dòng. |

Cả hai chiều đều giữ dòng trống và vị trí xuống dòng. Nếu dòng đầu là `...` nhưng dòng sau có chữ `A`, chương trình mã hóa cả file như văn bản.
