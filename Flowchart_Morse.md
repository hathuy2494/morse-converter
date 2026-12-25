# Lưu đồ chuyển đổi giữa văn bản và mã Morse

## 1. Người dùng nhập gì và nhận lại gì?

Giả sử bạn có file **myinput.dat** chứa chữ `SOS`. Bạn muốn kết quả được lưu trong file có tên **conver.txt**. Hãy gõ một lệnh như ví dụ của thầy:

```text
morse myinput.dat conver.txt
```

| Phần của lệnh | Ý nghĩa |
|---|---|
| `morse` | Tên chương trình cần chạy. |
| `myinput.dat` | Tên file đã có dữ liệu. Chương trình mở file này để đọc. |
| `conver.txt` | Tên bạn chọn để lưu kết quả. Chương trình tự tạo file này nếu chưa có. |

Sau khi chạy thành công, mở **conver.txt** sẽ thấy `... --- ...`. Muốn dịch ngược, chạy `morse conver.txt doclai.txt`. Lúc đó chương trình đọc **conver.txt** và ghi chữ `sos` vào **doclai.txt**.

## 2. Từ lúc gõ lệnh đến lúc có file kết quả

```mermaid
flowchart TD
    begin([Người dùng gõ lệnh chạy morse]) --> names{"Sau tên chương trình có đúng hai tên file theo thứ tự:<br/>tên file cần đọc, rồi tên file để lưu kết quả?"}
    names -->|Không| usage[Hiện cách gõ lệnh] --> finish([Kết thúc])
    names -->|Có| src{Mở được file cần đọc?}
    src -->|Không| error[Báo tên file không mở được] --> finish
    src -->|Có| detect{"Toàn bộ file chỉ gồm dấu chấm, gạch ngang,<br/>gạch chéo và khoảng trắng?"}
    detect -->|Có| decode[Chọn dịch Morse thành văn bản]
    detect -->|Không| encode[Chọn dịch văn bản thành Morse]
    decode --> exists{Tên file để lưu kết quả đã tồn tại?}
    encode --> exists
    exists -->|Chưa| create[Tạo file kết quả theo tên người dùng đã nhập]
    exists -->|Rồi| ask{"Hỏi có thay nội dung cũ không.<br/>Người dùng trả lời y?"}
    ask -->|Không| keep[Giữ nguyên file cũ] --> finish
    ask -->|Có| replace[Mở file kết quả để ghi đè]
    create --> ok{Mở được file để ghi?}
    replace --> ok
    ok -->|Không| error
    ok -->|Có| convert[Đọc lại file từ đầu và dịch theo chiều đã chọn]
    convert --> save[Ghi từng dòng vào file kết quả và đóng file] --> finish
```

Chương trình chọn một chiều dịch cho **cả file**. Ví dụ, nếu dòng đầu là `...` nhưng dòng sau có chữ `A`, toàn bộ file được xem là văn bản. Ba dấu chấm ở dòng đầu sẽ được dịch như ba dấu câu.

## 3. Khi file cần đọc là văn bản

```mermaid
flowchart TD
    read([Đọc tiếp trong file văn bản]) --> what{Đọc được gì?}
    what -->|Hết file| done([Hoàn tất])
    what -->|Xuống dòng| nl[Xuống dòng trong file kết quả và tăng số dòng] --> read
    what -->|Khoảng trắng giữa các từ| gap[Ghi nhớ rằng từ vừa kết thúc] --> read
    what -->|Chữ số hoặc dấu câu hay ký tự khác| find{"doiKyTuSangMorse<br/>Tìm được mã cho ký tự này?<br/>Chữ hoa và chữ thường tra như nhau."}
    find -->|Không| warn[Báo ký tự và số dòng trên màn hình rồi bỏ qua ký tự] --> read
    find -->|Có| write["Ghi mã tìm được. Giữa hai mã cùng từ dùng dấu cách.<br/>Giữa hai từ dùng dấu / . Đầu dòng ghi ngay mã đầu tiên."] --> read
```

Ví dụ, file chứa `a#b` sẽ cho kết quả `.- -...`. Màn hình báo ký tự `#` ở dòng 1. Chương trình vẫn dịch tiếp chữ `b`.

## 4. Khi file cần đọc là Morse

Một **cụm Morse** là dãy chấm và gạch biểu diễn một ký tự, ví dụ `.-` là chữ `a`. Dấu cách, dấu `/`, chỗ xuống dòng hoặc cuối file đều có thể kết thúc cụm.

```mermaid
flowchart TD
    read([Đọc tiếp trong file Morse]) --> mark{Gặp chấm hoặc gạch ngang?}
    mark -->|Có| collect[Gom dấu vừa đọc vào cụm đang dịch] --> read
    mark -->|Không| pending{Có cụm vừa gom cần dịch?}
    pending -->|Không| sep{Vừa gặp gì?}
    pending -->|Có| decodeOne["doiMorseSangKyTu: đổi một cụm thành một ký tự"]
    decodeOne --> eight{Cụm có đúng tám dấu chấm?}
    eight -->|Có| hash["Ghi ký tự #"]
    eight -->|Không| lookup{Có cụm này trong bảng Morse?}
    lookup -->|Có| letter[Ghi ký tự tương ứng, dùng chữ thường]
    lookup -->|Không| err["Ghi một dấu * vào file và báo cụm sai cùng số dòng trên màn hình"]
    hash --> reset[Đã dịch xong cụm]
    letter --> reset
    err --> reset
    reset --> sep
    sep -->|Dấu cách| read
    sep -->|Dấu gạch chéo| gap[Ghi nhớ ngăn hai từ bằng một dấu cách khi ghi từ kế tiếp] --> read
    sep -->|Xuống dòng| nl[Xuống dòng trong file kết quả và tăng số dòng] --> read
    sep -->|Hết file| finish([Hoàn tất])
```

Ví dụ, `......../..-...` cho kết quả `# *`. Tám dấu chấm có nghĩa riêng trong bài này. Cụm sau dấu `/` không có trong bảng nên chương trình báo lỗi cho cụm đó. Mỗi dòng vào tương ứng một dòng ra, kể cả dòng trống. Dòng dài vẫn được dịch trọn vẹn.
