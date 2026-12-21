# Thư viện Media Đa hình & Hệ thống Quản lý Kho (C++ – trọng tâm OOP)

> Bản dịch tiếng Việt của **Dự án số 2** trong file `C_projects_20261.pdf`, kèm mã nguồn triển khai theo mô hình lập trình module (modular programming).

---

## 1. Yêu cầu chức năng

### Hệ thống lớp (Class Hierarchy)
- **Lớp cơ sở trừu tượng:** `MediaItem`, chứa các phương thức thuần ảo (pure virtual): `displayDetails()`, `calculateLateFee()`, `clone()`.
- **Các lớp dẫn xuất:** `Book`, `DVD`, `AudioTrack`, mỗi lớp có thuộc tính riêng (ví dụ: ISBN/tác giả cho sách; thời lượng/xếp hạng cho DVD).

### Container đa hình
- Kho lưu trữ được quản lý bằng container chuẩn chứa con trỏ thông minh: `std::vector<std::unique_ptr<MediaItem>>`.

### Nạp chồng toán tử
- Nạp chồng `operator<<` để xuất ra luồng với định dạng gọn gàng.
- Nạp chồng `operator==` để so sánh danh tính (identity).

### Giao diện dòng lệnh & File I/O
- Menu dòng lệnh để thêm, tìm kiếm, mượn/trả và liệt kê các mục một cách động.
- Lưu và nạp kho từ/vào file văn bản (CSV hoặc định dạng văn bản tự định nghĩa).

## 2. Công nghệ & Khái niệm được kiểm tra
- Nền tảng OOP: đóng gói (encapsulation), kế thừa (inheritance), đa hình lúc chạy (runtime polymorphism – bảng hàm ảo/vtable).
- Lớp trừu tượng và hàm thuần ảo.
- Quản lý tài nguyên bằng RAII và con trỏ thông minh (`std::unique_ptr`).
- Luồng chuẩn của C++ (`std::ifstream`, `std::ofstream`, `std::iostream`).

## 3. Tiêu chí chấm điểm (tổng 100 điểm)

| Tiêu chí | Trọng số | Mô tả |
|---|---|---|
| Kiến trúc OOP & Đa hình | 35% | Thiết kế đúng lớp cơ sở trừu tượng, các lớp dẫn xuất, hàm ảo và destructor ảo. |
| An toàn bộ nhớ & Con trỏ thông minh | 25% | Dùng hiệu quả `std::unique_ptr` hoặc `std::shared_ptr`, không rò rỉ do `new`/`delete` thô. |
| File I/O & Lưu trữ | 15% | Lưu/nạp trạng thái kho đáng tin cậy, không mất dữ liệu riêng của từng loại. |
| Nạp chồng toán tử & Tính dễ dùng | 15% | Nạp chồng toán tử luồng gọn gàng và CLI trực quan. |
| Tổ chức mã nguồn | 10% | Mỗi lớp một file, dùng `const` đúng, `#include` gọn gàng. |

---

## 4. Cấu trúc thư mục (modular)

```
MediaLibrary/
├── Makefile              # all | run | test | sanitize | valgrind | clean
├── README.md
├── include/              # Giao diện (header) – mỗi lớp một file
│   ├── MediaItem.h       # Lớp cơ sở trừu tượng
│   ├── Book.h
│   ├── DVD.h
│   ├── AudioTrack.h
│   ├── MediaFactory.h    # Dựng đối tượng đúng kiểu từ một dòng text
│   ├── Inventory.h       # Kho chứa vector<unique_ptr<MediaItem>> + lưu/nạp file
│   └── Menu.h            # Giao diện dòng lệnh
├── src/                  # Cài đặt (.cpp) tương ứng từng header
│   ├── MediaItem.cpp  Book.cpp  DVD.cpp  AudioTrack.cpp
│   ├── MediaFactory.cpp  Inventory.cpp  Menu.cpp
│   └── main.cpp          # Chỉ khởi tạo & chạy Menu
├── tests/
│   └── test_main.cpp     # Bộ kiểm thử (58 kiểm tra, không cần framework)
└── data/
    └── inventory.csv     # Dữ liệu mẫu
```

**Phân tách trách nhiệm:** mô hình dữ liệu (`MediaItem` và các lớp con) ↔ lưu trữ & truy vấn (`Inventory`, `MediaFactory`) ↔ giao diện (`Menu`) ↔ điểm vào (`main`). `Menu` nhận `istream`/`ostream` nên có thể kiểm thử bằng chuỗi giả lập.

## 5. Biên dịch & chạy

Yêu cầu: `g++` hỗ trợ C++17 và `make`.

```bash
make            # biên dịch -> build/media_library
make run        # chạy chương trình (mặc định dùng data/inventory.csv)
./build/media_library duong_dan_khac.csv   # dùng file dữ liệu khác
make test       # chạy bộ kiểm thử
make sanitize   # chạy test với AddressSanitizer + UBSan
make valgrind   # chạy test dưới Valgrind (nếu đã cài)
make clean
```

## 6. Định dạng file lưu

Mỗi dòng một mục, các trường cách nhau bởi `|` (ký tự `|` do người dùng nhập sẽ được thay bằng `/`). Dòng trống và dòng bắt đầu bằng `#` bị bỏ qua. Dòng sai định dạng được bỏ qua và báo số lượng khi nạp.

```
BOOK|id|tiêu đề|đã_mượn(0/1)|tác giả|ISBN
DVD|id|tiêu đề|đã_mượn|thời lượng (phút)|xếp hạng
AUDIO|id|tiêu đề|đã_mượn|nghệ sĩ|thời lượng (giây)
```

## 7. Phí trả muộn (đa hình)

| Loại | Phí / ngày |
|---|---|
| `Book` | 0,50 |
| `DVD` | 1,00 |
| `AudioTrack` | 0,25 |

## 8. Đối chiếu với tiêu chí chấm

- **OOP & Đa hình:** `MediaItem` có 3 hàm thuần ảo theo đề (+ `typeName()`, `extraFields()` phục vụ lưu file) và destructor ảo; copy constructor của lớp cơ sở để `protected` để tránh object slicing.
- **Bộ nhớ:** không có `new`/`delete` thô; `Inventory` sao chép sâu bằng `clone()`; đã kiểm tra sạch với ASan/UBSan.
- **File I/O:** lưu đủ thuộc tính riêng của từng loại; `MediaFactory` khôi phục đúng kiểu dẫn xuất; xử lý file không tồn tại / dòng hỏng.
- **Toán tử & CLI:** `operator<<` gọi `displayDetails()` (gọi động); `operator==` so sánh (loại, id); CLI kiểm tra đầu vào và xử lý EOF an toàn.
- **Tổ chức:** mỗi lớp một cặp `.h/.cpp`, include guard, `const` đúng chỗ, Makefile tự sinh phụ thuộc (`-MMD -MP`).
